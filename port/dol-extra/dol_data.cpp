/* dol_data.cpp: the game's static data from the player's own main.dol (docs/port/RELEASE.md).
 *
 * The program holds no bytes of main.dol: tools/port/gen_data.py emits, for every data object
 * of the game, copy ops (window address, GameCube address, length, swap width) instead of its
 * contents. fe9_data_from_disc() runs them once at start, right after fe9_host_init() copied
 * the templates (which keep only what main.dol does not hold: window addresses in pointer
 * words). The DOL comes from the disc the player chose (fe9_app_setup): a disc image (DOL
 * offset at boot.bin 0x420; plain or compressed, disc_image.cpp) or an extracted disc (sys/main.dol next to files/). Its SHA-1 must
 * be the one of the US release the port is built from.
 *
 * A build with FE9_DATA_EMBED=1 (full templates) has no ops; then this does nothing.
 */
#if defined(__APPLE__)
#include <CommonCrypto/CommonDigest.h>
#else
#include "fe9/sha1.h"
#endif
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#include <string>
#include <vector>

#include "fe9/discimage.h"
#include "fe9/host.h"

struct fe9_dol_op { unsigned win, gc, len, width; };
/* generated (host_data.c); weak so that a build without them links */
__attribute__((weak)) extern const struct fe9_dol_op fe9_dol_ops[] = {{0, 0, 0, 0}};
__attribute__((weak)) extern const unsigned fe9_dol_nops = 0;

namespace {

const char kDolSha1[] = "9d00d7d407750b82cb1cfccc56f8aa8a89cc8851";   /* US main.dol (config/GFEE01) */

uint32_t be32(const uint8_t* p) { return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3]; }

bool readAt(DiscImage& d, uint64_t off, void* dst, size_t n) { return d.read(dst, n, off); }
bool readAt(FILE* f, uint64_t off, void* dst, size_t n) {
#ifdef _WIN32
    if (_fseeki64(f, (long long)off, SEEK_SET)) return false;
#else
    if (fseeko(f, (off_t)off, SEEK_SET)) return false;
#endif
    return fread(dst, 1, n, f) == n;
}

bool isFile(const std::string& p) {
    struct stat st;
    return stat(p.c_str(), &st) == 0 && S_ISREG(st.st_mode);
}

/* the DOL's size from its header (7 text + 11 data sections) */
uint64_t dolSize(const uint8_t* h) {
    uint64_t end = 0x100;
    for (int i = 0; i < 18; i++) {
        uint64_t o = be32(h + 4 * i), s = be32(h + 0x90 + 4 * i);
        if (o && s && o + s > end) end = o + s;
    }
    return end;
}

template <class Src>   /* FILE* or DiscImage& */
bool readDol(Src&& f, uint64_t off, std::vector<uint8_t>& dol) {
    uint8_t h[0x100];
    if (!readAt(f, off, h, sizeof h)) return false;
    uint64_t n = dolSize(h);
    if (n > (64u << 20)) return false;
    dol.resize((size_t)n);
    return readAt(f, off, dol.data(), dol.size());
}

/* main.dol of the disc at root: a disc image, or an extracted disc's files/ folder (or the
   folder above it) */
bool loadDol(const std::string& root, std::vector<uint8_t>& dol, std::string& from) {
    if (isFile(root)) {
        DiscImage d;
        uint8_t b[4];
        from = root;
        return d.open(root) == DiscImage::Ok && readAt(d, 0x420, b, 4) && readDol(d, be32(b), dol);
    }
    for (const char* rel : {"/../sys/main.dol", "/sys/main.dol", "/DATA/sys/main.dol"}) {
        std::string p = root + rel;
        if (!isFile(p)) continue;
        FILE* f = fopen(p.c_str(), "rb");
        if (!f) continue;
        bool ok = readDol(f, 0, dol);
        fclose(f);
        from = p;
        return ok;
    }
    return false;
}

std::string sha1Hex(const std::vector<uint8_t>& d) {
    uint8_t md[20];
#if defined(__APPLE__)
    CC_SHA1(d.data(), (CC_LONG)d.size(), md);
#else
    fe9_sha1 c;
    fe9_sha1_init(&c);
    fe9_sha1_update(&c, d.data(), d.size());
    fe9_sha1_final(&c, md);
#endif
    char hex[41];
    for (int i = 0; i < 20; i++) snprintf(hex + 2 * i, 3, "%02x", md[i]);
    return hex;
}

[[noreturn]] void fail(const char* what, const std::string& where) {
    fprintf(stderr, "fe9: %s%s%s\n"
                    "fe9: the game's data is read from your own disc of Fire Emblem: Path of Radiance "
                    "(GameCube, US release GFEE01) at every start\n",
            what, where.empty() ? "" : ": ", where.c_str());
    exit(1);
}

}  // namespace

/* FE9_DUMP_DATA=FILE: MEM1 and the widened region as they are after the static data is in
   place (compares an FE9_DATA_EMBED=1 build with a data-from-disc build) */
static void dumpData() {
    const char* p = getenv("FE9_DUMP_DATA");
    if (!p || !*p) return;
    FILE* f = fopen(p, "wb");
    if (!f) return;
    fwrite(FE9_WII(0x80000000u), 1, 0x01800000u, f);
    fwrite(FE9_WII(0x84000000u), 1, 0x04000000u, f);
    fclose(f);
    fprintf(stderr, "fe9: static data dumped to %s\n", p);
}

static std::string gDisc;
/* the disc (image or files root) the game runs from (modbuild.cpp) */
const char* fe9_disc_path(void) { return gDisc.c_str(); }

/* extern "C": host_main.cpp declares it so (a C++ name would leave host_link a stub to bind) */
extern "C" void fe9_data_from_disc(const char* files) {
    if (files) gDisc = files;
    if (!fe9_dol_nops) {
        dumpData();
        return;
    }
    std::vector<uint8_t> dol;
    std::string from;
    if (!files || !loadDol(files, dol, from)) fail("cannot read main.dol of the disc", files ? files : "");
    if (sha1Hex(dol) != kDolSha1) fail("main.dol is not the one of the US release (SHA-1 differs)", from);
    const uint8_t* h = dol.data();
    uint64_t total = 0;
    for (unsigned i = 0; i < fe9_dol_nops; i++) {
        const fe9_dol_op& op = fe9_dol_ops[i];
        const uint8_t* src = nullptr;
        for (int s = 0; s < 18; s++) {
            uint32_t o = be32(h + 4 * s), a = be32(h + 0x48 + 4 * s), n = be32(h + 0x90 + 4 * s);
            if (n && op.gc >= a && op.gc + op.len <= a + n && (uint64_t)o + (op.gc - a) + op.len <= dol.size()) {
                src = h + o + (op.gc - a);
                break;
            }
        }
        if (!src) fail("main.dol has no section for a data object", "");
        uint8_t* dst = (uint8_t*)FE9_WII(op.win);
        if (op.width <= 1) {
            memcpy(dst, src, op.len);
        } else {
            for (unsigned q = 0; q + op.width <= op.len; q += op.width)
                for (unsigned b = 0; b < op.width; b++) dst[q + b] = src[q + op.width - 1 - b];
        }
        total += op.len;
    }
    dumpData();
    if (getenv("FE9_TRACE_INIT"))
        fprintf(stderr, "fe9: %u data ops, %llu bytes from %s\n", fe9_dol_nops, (unsigned long long)total, from.c_str());
}
