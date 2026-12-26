/* card_test.cpp: standalone check of the host memory card layer (dol-extra/card_dol.cpp,
 * docs/port/P6_CARD.md) without the game.
 *
 *   cmake -S port -B build/port-card -G Ninja && ninja -C build/port-card fe9_card_test
 *   build/port-card/fe9_card_test build/port-card/work [save.gci ...]
 *
 * WORK is a scratch folder (emptied). Part 1 runs the SDK calls on a synthetic file:
 * create / write / read / status / attributes / rename / delete, the async result-code and
 * callback order, the error codes, the .gci written to disk (big-endian header) and a
 * remount. Part 2 loads each given .gci (Dolphin export) as the only file of a fresh card:
 * header fields through CARDGetStatus against the file's own header, CARDRead of all blocks
 * against the file's bytes, and a write-back of the same blocks that must leave the data
 * byte-identical. Only header fields are printed. Part 3 saves the way the game does (mount,
 * delete, create, write, mount) while another "program" keeps taking the .gci for 0.5 s at a time.
 */
/* save_fmt.cpp */
extern "C" int fe9_save_is_game_file(const unsigned char* dir);
extern "C" void fe9_save_to_host(unsigned char* data, unsigned int offset, unsigned int length);
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#endif

#include <algorithm>
#include <atomic>
#include <chrono>
#include <filesystem>
#include <string>
#include <thread>
#include <utility>
#include <vector>

/* save_fmt.cpp's selftest (fe9_host only) needs the game window symbols; unused here */
extern "C" {
uintptr_t fe9_win = 0;
uint32_t fe9_img_lo32 = 0, fe9_img_len = 0;
uintptr_t fe9_img_hi = 0;
uintptr_t fe9_text_lo = 0, fe9_text_hi = 0;   /* Windows, Linux (FE9_LOWWIN) */
uint32_t fe9_c32_slow(const void*) { abort(); }
}

namespace fs = std::filesystem;

/* ---- the OS / DVD services card_dol.cpp uses ------------------------------------------- */
static std::vector<std::pair<void (*)(void*), void*>> gIrq;
static char gDiskID[0x20] = "GFEE01";
extern "C" {
void fe9_irq_post(void (*fn)(void*), void* arg) { gIrq.push_back({fn, arg}); }
void* fe9_wii2fn(uint32_t) { return nullptr; }
void* DVDGetCurrentDiskID(void) { return (void*)gDiskID; }

void CARDInit(void);
int CARDProbe(int32_t);
int32_t CARDProbeEx(int32_t, int32_t*, int32_t*);
int32_t CARDGetResultCode(int32_t);
int32_t CARDMountAsync(int32_t, void*, void*, void*);
int32_t CARDMount(int32_t, void*, void*);
int32_t CARDUnmount(int32_t);
int32_t CARDCheckAsync(int32_t, void*);
int32_t CARDCheck(int32_t);
int32_t CARDFreeBlocks(int32_t, int32_t*, int32_t*);
int32_t CARDGetSerialNo(int32_t, uint64_t*);
int32_t CARDCreateAsync(int32_t, const char*, uint32_t, void*, void*);
int32_t CARDCreate(int32_t, const char*, uint32_t, void*);
int32_t CARDDeleteAsync(int32_t, const char*, void*);
int32_t CARDDelete(int32_t, const char*);
int32_t CARDFastDelete(int32_t, int32_t);
int32_t CARDGetAttributes(int32_t, int32_t, uint8_t*);
int32_t CARDSetAttributesAsync(int32_t, int32_t, uint8_t, void*);
int32_t CARDFastOpen(int32_t, int32_t, void*);
int32_t CARDOpen(int32_t, const char*, void*);
int32_t CARDClose(void*);
int32_t CARDReadAsync(void*, void*, int32_t, int32_t, void*);
int32_t CARDRead(void*, void*, int32_t, int32_t);
int32_t CARDWriteAsync(void*, void*, int32_t, int32_t, void*);
int32_t CARDWrite(void*, void*, int32_t, int32_t);
int32_t CARDGetStatus(int32_t, int32_t, void*);
int32_t CARDSetStatusAsync(int32_t, int32_t, void*, void*);
int32_t CARDSetStatus(int32_t, int32_t, void*);
int32_t CARDRename(int32_t, const char*, const char*);
int32_t CARDFormat(int32_t);
}

struct FileInfo { int32_t chan, fileNo, offset, length; uint16_t iBlock; };
struct Stat {
    char fileName[32];
    uint32_t length, time;
    uint8_t gameName[4], company[2], bannerFormat, pad;
    uint32_t iconAddr;
    uint16_t iconFormat, iconSpeed;
    uint32_t commentAddr, offsetBanner, offsetBannerTlut, offsetIcon[8], offsetIconTlut, offsetData;
};

static int gFail, gPass;
#define CHECK(c) do { if (c) gPass++; else { gFail++; fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #c); } } while (0)
#define EQ(a, b) do { long long _a = (long long)(a), _b = (long long)(b); if (_a == _b) gPass++; else { gFail++; \
    fprintf(stderr, "FAIL %s:%d: %s == %lld, expected %lld\n", __FILE__, __LINE__, #a, _a, _b); } } while (0)

static int gCbCount;
static int32_t gCbChan, gCbResult, gCbSeenCode;
static void cb(int32_t chan, int32_t result) {
    gCbCount++;
    gCbChan = chan;
    gCbResult = result;
    gCbSeenCode = CARDGetResultCode(chan);   /* what the game's fn_800EB80C reads */
}
static void drain() {
    auto q = std::move(gIrq);
    gIrq.clear();
    for (auto& p : q) p.first(p.second);
}
/* an async call: READY, BUSY until the interrupt, then the callback with the result */
static int32_t async(int32_t accepted) {
    EQ(accepted, 0);
    EQ(CARDGetResultCode(0), -1);
    int before = gCbCount;
    drain();
    EQ(gCbCount, before + 1);
    EQ(gCbSeenCode, gCbResult);
    EQ(CARDGetResultCode(0), gCbResult);
    return gCbResult;
}

static uint16_t be16(const uint8_t* p) { return (uint16_t)(p[0] << 8 | p[1]); }
static uint32_t be32(const uint8_t* p) { return (uint32_t)p[0] << 24 | p[1] << 16 | p[2] << 8 | p[3]; }
static std::vector<uint8_t> readFile(const fs::path& p) {
    std::vector<uint8_t> v;
    FILE* f = fopen(p.string().c_str(), "rb");
    if (!f) return v;
    fseek(f, 0, SEEK_END);
    v.resize((size_t)ftell(f));
    fseek(f, 0, SEEK_SET);
    if (fread(v.data(), 1, v.size(), f) != v.size()) v.clear();
    fclose(f);
    return v;
}
static void freshCard(const fs::path& dir) {
    std::error_code ec;
    fs::remove_all(dir, ec);
    fs::create_directories(dir, ec);
#ifdef _WIN32
    _putenv_s("FE9_CARD_DIR", dir.string().c_str());
#else
    setenv("FE9_CARD_DIR", dir.c_str(), 1);
#endif
}
static int mountA() {
    static uint8_t work[0xA000];
    return async(CARDMountAsync(0, work, nullptr, (void*)cb));
}

static void synthetic(const fs::path& dir) {
    printf("-- part 1: synthetic file\n");
    int32_t mem = 0, sec = 0;
    CARDInit();
    CHECK(CARDProbe(0));
    CHECK(!CARDProbe(1));
    EQ(CARDProbeEx(0, &mem, &sec), 0);
    EQ(mem, 16);
    EQ(sec, 8192);
    EQ(CARDProbeEx(1, nullptr, nullptr), -3);
    EQ(CARDGetResultCode(0), -3);   /* not mounted */
    FileInfo fi;
    EQ(CARDOpen(0, "X", &fi), -3);
    EQ(mountA(), 0);
    EQ(gCbChan, 0);
    EQ(async(CARDCheckAsync(0, (void*)cb)), 0);
    int32_t freeBytes = 0, freeFiles = 0;
    EQ(CARDFreeBlocks(0, &freeBytes, &freeFiles), 0);
    EQ(freeBytes, 251 * 8192);
    EQ(freeFiles, 127);
    uint64_t serial = 0;
    EQ(CARDGetSerialNo(0, &serial), 0);
    CHECK(serial != 0);

    /* create (async, as the game's save path) */
    EQ(CARDOpen(0, "FE9TEST", &fi), -4);
    EQ(fi.chan, -1);
    EQ(CARDCreateAsync(0, "FE9TEST", 1000, &fi, (void*)cb), -128);   /* not a sector multiple */
    EQ(async(CARDCreateAsync(0, "FE9TEST", 3 * 8192, &fi, (void*)cb)), 0);
    EQ(fi.chan, 0);
    EQ(fi.fileNo, 0);
    EQ(fi.offset, 0);
    EQ(fi.iBlock, 5);
    EQ(CARDCreate(0, "FE9TEST", 8192, &fi), -7);                   /* EXIST */
    EQ(CARDCreate(0, "0123456789012345678901234567890123", 8192, &fi), -12);
    FileInfo big;
    EQ(CARDCreate(0, "BIG", 252 * 8192, &big), -9);                /* INSSPACE */
    EQ(CARDFreeBlocks(0, &freeBytes, &freeFiles), 0);
    EQ(freeBytes, 248 * 8192);
    EQ(freeFiles, 126);

    /* write all three blocks async, read back sync and async */
    static uint8_t buf[3 * 8192], back[3 * 8192];
    for (size_t i = 0; i < sizeof buf; i++) buf[i] = (uint8_t)(i * 7 + (i >> 13));
    EQ(CARDWrite(&fi, buf, 4096, 0), -128);                        /* writes: whole sectors */
    EQ(CARDWrite(&fi, buf, 8192, 3 * 8192), -11);                  /* LIMIT */
    EQ(async(CARDWriteAsync(&fi, buf, sizeof buf, 0, (void*)cb)), 0);
    EQ(fi.offset, 3 * 8192);
    EQ(CARDClose(&fi), 0);
    EQ(fi.chan, -1);
    EQ(CARDOpen(0, "FE9TEST", &fi), 0);
    EQ(CARDRead(&fi, back, 100, 0), -128);                         /* reads: 512-byte units */
    EQ(CARDRead(&fi, back, 512, 3 * 8192), -11);
    EQ(CARDRead(&fi, back, sizeof back, 0), 0);
    CHECK(!memcmp(buf, back, sizeof buf));
    memset(back, 0, sizeof back);
    EQ(async(CARDReadAsync(&fi, back + 8192, 1024, 8192 + 512, (void*)cb)), 0);
    CHECK(!memcmp(buf + 8192 + 512, back + 8192, 1024));
    EQ(fi.offset, 8192 + 512 + 1024);
    EQ(fi.iBlock, 6);

    /* status: icon / banner / comment */
    Stat st;
    EQ(CARDGetStatus(0, fi.fileNo, &st), 0);
    EQ(st.length, 3 * 8192);
    CHECK(!strcmp(st.fileName, "FE9TEST"));
    CHECK(!memcmp(st.gameName, "GFEE", 4) && !memcmp(st.company, "01", 2));
    EQ(st.iconAddr, 0xFFFFFFFFu);
    EQ(st.commentAddr, 0xFFFFFFFFu);
    EQ(st.offsetData, 0);
    st.bannerFormat = 1;          /* C8 banner */
    st.iconAddr = 0;
    st.iconFormat = 0x0005;       /* icons 0 and 1 C8 */
    st.iconSpeed = 0x000F;
    st.commentAddr = 0x6000;
    EQ(async(CARDSetStatusAsync(0, fi.fileNo, &st, (void*)cb)), 0);
    EQ(st.offsetBanner, 0);
    EQ(st.offsetBannerTlut, 96 * 32);
    EQ(st.offsetIcon[0], 96 * 32 + 512);
    EQ(st.offsetIcon[1], 96 * 32 + 512 + 1024);
    EQ(st.offsetIcon[2], 0xFFFFFFFFu);
    EQ(st.offsetIconTlut, 96 * 32 + 512 + 2048);
    EQ(st.offsetData, 96 * 32 + 512 + 2048 + 512);
    st.commentAddr = 8192 - 63;
    EQ(CARDSetStatus(0, fi.fileNo, &st), -128);                    /* comment crosses a block */
    uint8_t attr = 0;
    EQ(CARDGetAttributes(0, fi.fileNo, &attr), 0);
    EQ(attr, 4);
    EQ(async(CARDSetAttributesAsync(0, fi.fileNo, 0x0C, (void*)cb)), 0);
    EQ(CARDGetAttributes(0, fi.fileNo, &attr), 0);
    EQ(attr, 0x0C);
    EQ(CARDClose(&fi), 0);

    /* the .gci on disk: Dolphin GCI folder name, big-endian header, then the blocks */
    fs::path gci = dir / "01-GFEE-FE9TEST.gci";
    auto v = readFile(gci);
    EQ(v.size(), 64 + 3 * 8192);
    if (v.size() == 64 + 3 * 8192) {
        CHECK(!memcmp(v.data(), "GFEE01", 6));
        EQ(v[6], 0xFF);
        EQ(v[7], 1);
        CHECK(!strcmp((const char*)v.data() + 8, "FE9TEST"));
        EQ(be32(&v[44]), 0);
        EQ(be16(&v[48]), 5);
        EQ(be16(&v[50]), 0x0F);
        EQ(v[52], 0x0C);
        EQ(be16(&v[54]), 5);
        EQ(be16(&v[56]), 3);
        EQ(be16(&v[58]), 0xFFFF);
        EQ(be32(&v[60]), 0x6000);
        CHECK(be32(&v[40]) > 24u * 365 * 86400);   /* a 2024+ time stamp */
        CHECK(!memcmp(v.data() + 64, buf, sizeof buf));
    }

    /* remount: the folder is the card */
    EQ(CARDUnmount(0), 0);
    EQ(CARDGetResultCode(0), -3);
    EQ(CARDOpen(0, "FE9TEST", &fi), -3);
    EQ(mountA(), 0);
    EQ(CARDOpen(0, "FE9TEST", &fi), 0);
    EQ(CARDGetStatus(0, fi.fileNo, &st), 0);
    EQ(st.iconFormat, 5);
    EQ(st.commentAddr, 0x6000);
    memset(back, 0, sizeof back);
    EQ(CARDRead(&fi, back, sizeof back, 0), 0);
    CHECK(!memcmp(buf, back, sizeof buf));
    EQ(CARDClose(&fi), 0);

    /* rename, delete (async), fast delete */
    EQ(CARDRename(0, "FE9TEST", "FE9TEST2"), 0);
    CHECK(!fs::exists(gci));
    CHECK(fs::exists(dir / "01-GFEE-FE9TEST2.gci"));
    EQ(CARDOpen(0, "FE9TEST", &fi), -4);
    EQ(CARDCreate(0, "OTHER", 8192, &fi), 0);
    EQ(CARDRename(0, "OTHER", "FE9TEST2"), -7);
    EQ(CARDDeleteAsync(0, "NOPE", (void*)cb), -4);
    EQ(async(CARDDeleteAsync(0, "FE9TEST2", (void*)cb)), 0);
    CHECK(!fs::exists(dir / "01-GFEE-FE9TEST2.gci"));
    EQ(CARDFastDelete(0, fi.fileNo), 0);
    EQ(CARDFreeBlocks(0, &freeBytes, &freeFiles), 0);
    EQ(freeBytes, 251 * 8192);
    EQ(freeFiles, 127);
    CHECK(fs::exists(fs::path(dir.string() + "_backups")));   /* deleted files were kept */

    /* the disc ID is read live (the game rewrites 0x80000000 to move its file between IDs) */
    EQ(CARDCreate(0, "IDTEST", 8192, &fi), 0);
    EQ(CARDClose(&fi), 0);
    memcpy(gDiskID, "GFEJ01", 6);
    EQ(CARDOpen(0, "IDTEST", &fi), -4);                            /* another game's file */
    EQ(CARDCreate(0, "IDTEST", 8192, &fi), 0);
    EQ(CARDGetStatus(0, fi.fileNo, &st), 0);
    CHECK(!memcmp(st.gameName, "GFEJ", 4));
    EQ(CARDGetStatus(0, 0, &st), 0);                               /* public (attr 4): readable */
    EQ(CARDFastDelete(0, 0), -10);                                 /* but not writable: NOPERM */
    EQ(CARDDelete(0, "IDTEST"), 0);
    CHECK(fs::exists(dir / "01-GFEJ-IDTEST.gci") == false && fs::exists(dir / "01-GFEE-IDTEST.gci"));
    memcpy(gDiskID, "GFEE01", 6);
    EQ(CARDDelete(0, "IDTEST"), 0);

    /* busy: a second request while one is pending */
    EQ(CARDCreateAsync(0, "A", 8192, &fi, (void*)cb), 0);
    EQ(CARDCreate(0, "B", 8192, &fi), -1);
    drain();
    EQ(CARDDelete(0, "A"), 0);

    /* format: every file goes (to the backups) */
    EQ(CARDCreate(0, "C", 8192, &fi), 0);
    EQ(CARDFormat(0), 0);
    EQ(CARDOpen(0, "C", &fi), -4);
    EQ(CARDUnmount(0), 0);
}

/* Up to 0.4.0 the port wrote the system record (+0x70, 0x48 bytes) of a freed slot in host order. The
   card layer puts such a record right when the slot is written again; `f` = the file's bytes after that.
   Written out here on its own, not with save_fmt.cpp. Returns the number of slots repaired. */
static int repairOldRecords(std::vector<uint8_t>& f) {
    auto crc = [](const uint8_t* p, size_t n) {
        uint32_t c = 0xFFFFFFFFu;
        while (n--) {
            c ^= *p++;
            for (int k = 0; k < 8; k++) c = (c >> 1) ^ (0xEDB88320u & (0u - (c & 1)));
        }
        return ~c;
    };
    static const int field[][2] = {{0, 4}, {4, 4}, {8, 8}, {16, 2}, {0x30, 4}, {0x34, 4}, {0x38, 4}, {0x3C, 4}};
    int n = 0;
    for (size_t s = 64; s + 0xB8 <= f.size(); s += 0x2000) {
        uint8_t *b = &f[s], *r = b + 0x70;
        if (be32(b + 0x40) != 0x4645384A || be32(b + 0x44) != 0x20050201 || memcmp(r, "FSYS", 4)) continue;
        uint32_t size = be32(b + 0x4C);
        bool ok = size >= 0xB8 && s + size <= f.size() && crc(r, size - 0x70) == be32(b + 0x50);
        for (auto& x : field) std::reverse(r + x[0], r + x[0] + x[1]);
        if (ok) {
            uint32_t c = crc(r, size - 0x70);
            for (int k = 0; k < 4; k++) b[0x50 + k] = (uint8_t)(c >> (24 - 8 * k));
        }
        n++;
    }
    return n;
}
static void loadSave(const fs::path& work, const fs::path& save, int n) {
    printf("-- part 2: %s\n", save.filename().string().c_str());
    auto file = readFile(save);
    if (file.size() < 64) { fprintf(stderr, "FAIL: cannot read %s\n", save.string().c_str()); gFail++; return; }
    const uint8_t* h = file.data();
    uint16_t len = be16(h + 56);
    printf("   header: game %.4s maker %.2s name \"%.32s\" banner %u time 0x%08x icon @0x%x fmt 0x%04x speed 0x%04x"
           " perm 0x%02x copies %u start %u blocks %u comment @0x%x\n",
           (const char*)h, (const char*)h + 4, (const char*)h + 8, h[7], be32(h + 40), be32(h + 44), be16(h + 48),
           be16(h + 50), h[52], h[53], be16(h + 54), len, be32(h + 60));
    EQ(file.size(), 64 + (size_t)len * 8192);

    fs::path dir = work / ("save" + std::to_string(n));
    freshCard(dir);
    fs::copy_file(save, dir / save.filename());
    EQ(mountA(), 0);
    char name[33] = {};
    memcpy(name, h + 8, 32);
    FileInfo fi;
    EQ(CARDOpen(0, name, &fi), 0);
    Stat st;
    EQ(CARDGetStatus(0, fi.fileNo, &st), 0);
    CHECK(!memcmp(st.fileName, h + 8, 32));
    CHECK(!memcmp(st.gameName, h, 4) && !memcmp(st.company, h + 4, 2));
    EQ(st.length, (uint32_t)len * 8192);
    EQ(st.time, be32(h + 40));
    EQ(st.bannerFormat, h[7]);
    EQ(st.iconAddr, be32(h + 44));
    EQ(st.iconFormat, be16(h + 48));
    EQ(st.iconSpeed, be16(h + 50));
    EQ(st.commentAddr, be32(h + 60));
    uint8_t attr;
    EQ(CARDGetAttributes(0, fi.fileNo, &attr), 0);
    EQ(attr, h[52]);
    printf("   CARDGetStatus: length %u, offsets banner 0x%x tlut 0x%x icon0 0x%x icon tlut 0x%x data 0x%x\n", st.length,
           st.offsetBanner, st.offsetBannerTlut, st.offsetIcon[0], st.offsetIconTlut, st.offsetData);

    std::vector<uint8_t> data((size_t)len * 8192);
    EQ(CARDRead(&fi, data.data(), (int32_t)data.size(), 0), 0);
    /* PoR's own file: the save slot headers arrive in host order (save_fmt.cpp), the rest as is */
    std::vector<uint8_t> expect(h + 64, h + 64 + data.size());
    if (fe9_save_is_game_file(h)) fe9_save_to_host(expect.data(), 0, (uint32_t)expect.size());
    CHECK(!memcmp(data.data(), expect.data(), data.size()));
    if (fe9_save_is_game_file(h)) {
        /* what the game's slot check (fn_801E4268) does on the host: magic, version and size read
           natively, CRC-32 of [0x70, size) against the CRC word */
        int slots = 0, crcOk = 0;
        for (size_t s = 0; s + 0x70 <= data.size(); s += 0x2000) {
            const uint8_t* b = data.data() + s;
            uint32_t magic, ver, size, crc;
            memcpy(&magic, b + 0x40, 4); memcpy(&ver, b + 0x44, 4); memcpy(&size, b + 0x4C, 4); memcpy(&crc, b + 0x50, 4);
            if (magic != 0x4645384A || ver != 0x20050201) continue;
            slots++;
            CHECK(size > 0x70 && s + size <= data.size());
            if (!(size > 0x70 && s + size <= data.size())) continue;
            uint32_t c = 0xFFFFFFFFu;
            for (uint32_t i = 0x70; i < size; i++) {
                c ^= b[i];
                for (int k = 0; k < 8; k++) c = (c >> 1) ^ (0xEDB88320u & (0u - (c & 1)));
            }
            c = ~c;
            bool ok = crc == 0x12345678 || b[0x60] == 1 || crc == c;
            crcOk += ok;
            printf("   slot @0x%05zx: size 0x%x counter %u CRC %08x %s\n", s + 0x2000 * 0, size,
                   (unsigned)(b[0x48] | b[0x49] << 8 | b[0x4A] << 16 | b[0x4B] << 24), crc, ok ? "OK" : "mismatch");
        }
        CHECK(slots > 0);
        CHECK(crcOk >= slots - 1);   /* Dolphin saves carry one stale copy (see P6_CARD.md) */
    }
    /* the game's load path: async read of the whole file */
    std::vector<uint8_t> data2(data.size());
    EQ(async(CARDReadAsync(&fi, data2.data(), (int32_t)data2.size(), 0, (void*)cb)), 0);
    CHECK(data2 == data);
    /* write the same blocks back: data unchanged but for old records, header unchanged but for the time */
    auto want = file;
    if (int k = fe9_save_is_game_file(h) ? repairOldRecords(want) : 0)
        printf("   %d freed slot(s) of an older port version: system record put right on writing\n", k);
    EQ(async(CARDWriteAsync(&fi, data.data(), (int32_t)data.size(), 0, (void*)cb)), 0);
    EQ(CARDClose(&fi), 0);
    auto after = readFile(dir / save.filename());   /* imported files are updated in place */
    EQ(after.size(), file.size());
    if (after.size() == file.size()) {
        CHECK(!memcmp(after.data() + 64, want.data() + 64, data.size()));
        CHECK(!memcmp(after.data(), h, 40));                       /* game, maker, banner, name */
        CHECK(!memcmp(after.data() + 44, h + 44, 10));             /* icon, formats, perm, copies */
        CHECK(!memcmp(after.data() + 56, h + 56, 8));              /* length, pad, comment */
    }
    EQ(CARDUnmount(0), 0);
}

/* another program holds the file: Windows: open without sharing; elsewhere: no permission to open it,
   and with `folder` none to move or delete it */
struct Hold {
#ifdef _WIN32
    HANDLE h;
    Hold(const fs::path& p, bool) { h = CreateFileW(p.wstring().c_str(), GENERIC_READ, 0, NULL, OPEN_EXISTING, 0, NULL); }
    bool held() const { return h != INVALID_HANDLE_VALUE; }
    ~Hold() { if (held()) CloseHandle(h); }
#else
    fs::path p, d;
    bool ok;
    Hold(const fs::path& f, bool folder) : p(f), d(folder ? f.parent_path() : fs::path()) {
        std::error_code ec;
        fs::permissions(p, fs::perms::none, ec);
        ok = !ec;
        if (!d.empty()) fs::permissions(d, fs::perms::owner_read | fs::perms::owner_exec, ec);
    }
    bool held() const { return ok; }
    ~Hold() {
        std::error_code ec;
        if (!d.empty()) fs::permissions(d, fs::perms::owner_all, ec);
        fs::permissions(p, fs::perms::owner_read | fs::perms::owner_write, ec);
    }
#endif
};
static void lockedFile(const fs::path& dir) {
    using ms = std::chrono::milliseconds;
    printf("== a file another program holds\n");
    freshCard(dir);
    static uint8_t work[0xA000];
    FileInfo fi;
    std::vector<uint8_t> d(8192);
    auto save = [&](uint8_t v) {
        std::fill(d.begin(), d.end(), v);
        EQ(CARDCreate(0, "HELD", 8192, &fi), 0);
        EQ(CARDWrite(&fi, d.data(), 8192, 0), 0);
        EQ(CARDClose(&fi), 0);
    };
    auto check = [&](uint8_t v) {
        std::vector<uint8_t> r(8192);
        EQ(CARDMount(0, work, nullptr), 0);
        EQ(CARDOpen(0, "HELD", &fi), 0);
        EQ(CARDRead(&fi, r.data(), 8192, 0), 0);
        CHECK(r == std::vector<uint8_t>(8192, v));
        EQ(CARDClose(&fi), 0);
    };
    CARDInit();
    EQ(CARDMount(0, work, nullptr), 0);
    save(1);
    fs::path f;
    for (auto& it : fs::directory_iterator(dir)) f = it.path();
    {   /* held once: moving it to the backups waits */
        std::atomic<bool> on{false};
        std::thread t([&] { Hold h(f, true); on = true; std::this_thread::sleep_for(ms(400)); });
        while (!on) std::this_thread::sleep_for(ms(1));
        EQ(CARDDelete(0, "HELD"), 0);
        CHECK(!fs::exists(f));
        t.join();
    }
    save(2);
    std::atomic<bool> stop{false};
    std::atomic<int> holds{0};
    std::thread t([&] {
        while (!stop) {
            { Hold h(f, false); holds += h.held(); std::this_thread::sleep_for(ms(500)); }
            std::this_thread::sleep_for(ms(150));
        }
    });
    for (uint8_t v = 2; v < 5; v++) {
        std::this_thread::sleep_for(ms(100));
        check(v);
        EQ(CARDDelete(0, "HELD"), 0);
        save((uint8_t)(v + 1));
    }
    check(5);
    stop = true;
    t.join();
    CHECK(holds > 0);
    int n = 0;
    for (auto& it : fs::directory_iterator(dir)) { n++; CHECK(it.path() == f); }
    EQ(n, 1);
    EQ(CARDUnmount(0), 0);
}

int main(int argc, char** argv) {
    if (argc < 2) {
        fprintf(stderr, "usage: %s WORK_DIR [save.gci ...]\n", argv[0]);
        return 2;
    }
    fs::path work = fs::absolute(argv[1]);
    std::error_code ec;
    fs::remove_all(work, ec);
    freshCard(work / "card");
    synthetic(work / "card");
    for (int i = 2; i < argc; i++) loadSave(work, argv[i], i - 1);
    lockedFile(work / "held");
    printf("%s: %d checks passed, %d failed\n", gFail ? "FAIL" : "OK", gPass, gFail);
    return gFail ? 1 : 0;
}
