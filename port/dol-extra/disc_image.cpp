/* disc_image.cpp: random access to a GameCube disc image (fe9/discimage.h). Used by the disc
 * check (app_mac.cpp), the start-up data (dol_data.cpp) and the DVD layer (dvd_dol.cpp).
 *
 * Compressed images go through nod (github.com/encounter/nod, MIT / Apache-2.0; port/nod.cmake),
 * whose disc handle is a stream of the uncompressed disc. FE9_NOD=0 builds without it: then only
 * plain images open.
 */
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <dlfcn.h>
#endif

#include <algorithm>
#include <filesystem>
#include <system_error>
#include <vector>

#if FE9_NOD
#include <nod.h>
#endif

#include "fe9/discimage.h"

namespace {
const uint8_t kMagic[4] = {0xC2, 0x33, 0x9F, 0x3D};

bool fdRead(int fd, void* dst, size_t len, uint64_t off) {
    uint8_t* p = (uint8_t*)dst;
    while (len) {
        ssize_t n = pread(fd, p, len, (off_t)off);
        if (n <= 0) return false;
        p += n, len -= (size_t)n, off += (uint64_t)n;
    }
    return true;
}
uint32_t be32(const uint8_t* p) { return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3]; }

#if FE9_NOD
uint32_t le32(const uint8_t* p) { return (uint32_t)p[3] << 24 | (uint32_t)p[2] << 16 | (uint32_t)p[1] << 8 | p[0]; }
/* is this the start of a CISO, GCZ, RVZ or WIA file? nod gets no other file, and no GCZ header
   with impossible sizes: it ends the process on some of them instead of returning an error */
bool compressedHeader(const uint8_t* h) {
    if (!memcmp(h, "RVZ\1", 4) || !memcmp(h, "WIA\1", 4)) return true;
    const uint32_t ciso = le32(h + 4);
    if (!memcmp(h, "CISO", 4)) return ciso >= 0x8000 && !(ciso & (ciso - 1));   /* block size */
    if (le32(h) != 0xB10BC001) return false;
    const uint64_t size = le32(h + 16) | (uint64_t)le32(h + 20) << 32;
    const uint32_t block = le32(h + 24), blocks = le32(h + 28);
    return size && size <= (16ull << 30) && block >= 512 && block <= (64u << 20) && !(block & (block - 1)) &&
           blocks == (size + block - 1) / block;
}
/* the least size a compressed file (compressedHeader) must have by its own header; 0 = its
   header is cut off */
uint64_t leastSize(int fd, const uint8_t* h) {
    if (!memcmp(h, "CISO", 4)) {   /* block map; nod wants every block whole */
        std::vector<uint8_t> map(0x8000 - 8);
        if (!fdRead(fd, map.data(), map.size(), 8)) return 0;
        const uint64_t used = (uint64_t)std::count(map.begin(), map.end(), 1);
        return 0x8000 + used * le32(h + 4);
    }
    if (le32(h) == 0xB10BC001)     /* header, 8-byte pointer and 4-byte hash per block, data */
        return 32 + 12ull * le32(h + 28) + (le32(h + 8) | (uint64_t)le32(h + 12) << 32);
    uint8_t n[8];                  /* RVZ, WIA: wia_file_size */
    return fdRead(fd, n, 8, 0x2C) ? (uint64_t)be32(n) << 32 | be32(n + 4) : 0;
}
#endif
}  // namespace

DiscImage::Result DiscImage::open(const std::string& path) {
    close();
    int fd = ::open(path.c_str(), O_RDONLY);
    uint8_t head[0x20];
    if (fd < 0 || !fdRead(fd, head, sizeof head, 0)) {
        if (fd >= 0) ::close(fd);
        return Unreadable;
    }
    if (!memcmp(head + 0x1C, kMagic, 4)) {
        mFd = fd;
        return Ok;
    }
#if FE9_NOD
    const bool known = compressedHeader(head);
    const uint64_t least = known ? leastSize(fd, head) : 0;
    uint8_t last;
    const bool whole = least && fdRead(fd, &last, 1, least - 1);
    ::close(fd);
    if (!known) return NotADisc;
    if (!whole) return Incomplete;
    if (nod_disc_open(path.c_str(), nullptr, &mNod) != NOD_RESULT_OK) {
        const char* e = nod_error_message();
        fprintf(stderr, "fe9: disc image %s: %s\n", path.c_str(), e ? e : "unknown format");
        mNod = nullptr;
        return NotADisc;
    }
    if (read(head, sizeof head, 0) && !memcmp(head + 0x1C, kMagic, 4)) return Ok;
    close();
#else
    ::close(fd);
#endif
    return NotADisc;
}

bool DiscImage::complete() {
    uint8_t boot[0x440], dol[0x100], last;
    if (!read(boot, sizeof boot, 0)) return false;
    const uint32_t dolAt = be32(boot + 0x420), fstAt = be32(boot + 0x424), fstSize = be32(boot + 0x428);
    if (!read(dol, sizeof dol, dolAt)) return false;
    uint64_t end = (uint64_t)dolAt + 0x100;
    for (int i = 0; i < 18; i++)   /* 7 text + 11 data sections */
        if (uint32_t n = be32(dol + 0x90 + 4 * i)) end = std::max(end, (uint64_t)dolAt + be32(dol + 4 * i) + n);
    if (fstSize < 12 || fstSize > (64u << 20)) return true;   /* no usable FST: not a question of length */
    std::vector<uint8_t> fst(fstSize);
    if (!read(fst.data(), fst.size(), fstAt)) return false;
    const uint32_t count = std::min(be32(&fst[8]), fstSize / 12);
    for (uint32_t i = 1; i < count; i++) {
        const uint8_t* e = &fst[i * 12];
        if (!e[0] && be32(e + 8)) end = std::max(end, (uint64_t)be32(e + 4) + be32(e + 8));
    }
    return read(&last, 1, end - 1);
}

void DiscImage::close() {
    if (mFd >= 0) ::close(mFd);
    mFd = -1;
#if FE9_NOD
    if (mNod) nod_free(mNod);
#endif
    mNod = nullptr;
}

bool DiscImage::read(void* dst, size_t len, uint64_t off) {
    if (mFd >= 0) return fdRead(mFd, dst, len, off);
#if FE9_NOD
    if (mNod) {
        std::lock_guard<std::mutex> g(mLock);
        if (nod_seek(mNod, (int64_t)off, 0) != (int64_t)off) return false;
        uint8_t* p = (uint8_t*)dst;
        while (len) {
            int64_t n = nod_read(mNod, p, len);
            if (n <= 0) return false;
            p += n, len -= (size_t)n;
        }
        return true;
    }
#endif
    return false;
}

std::string fe9_nod_library(void) {
#if FE9_NOD && defined(_WIN32)
    wchar_t w[4096];
    char u[3 * 4096];
    HMODULE m = GetModuleHandleW(L"nod.dll");
    DWORD n = m ? GetModuleFileNameW(m, w, 4096) : 0;
    if (n && n < 4096 && WideCharToMultiByte(CP_UTF8, 0, w, -1, u, sizeof u, NULL, NULL) > 0) return u;
#elif FE9_NOD
    /* dlsym: the address of the function itself may be a stub in the executable */
    void* p = dlsym(RTLD_DEFAULT, "nod_disc_open");
    Dl_info di;
    std::error_code ec;   /* not realpath(): host_link.py makes a stub of macOS' realpath$DARWIN_EXTSN */
    if (p && dladdr(p, &di) && di.dli_fname)
        if (std::string r = std::filesystem::canonical(di.dli_fname, ec).string(); !ec) return r;
#endif
    return "";
}
