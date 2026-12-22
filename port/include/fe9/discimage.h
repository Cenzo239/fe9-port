/* fe9/discimage.h: random access to a GameCube disc image (disc_image.cpp), docs/port/P7_APP.md.
   A plain image (.iso / .gcm, NKit .iso too) is read directly; CISO, GCZ, RVZ and WIA images are
   read through the nod library, so that offsets are always those of the disc. */
#ifndef FE9_DISCIMAGE_H
#define FE9_DISCIMAGE_H

#include <stddef.h>
#include <stdint.h>

#include <mutex>
#include <string>

struct NodHandle;

class DiscImage {
public:
    enum Result { Ok, Unreadable, NotADisc, Incomplete };

    DiscImage() = default;
    ~DiscImage() { close(); }
    DiscImage(const DiscImage&) = delete;
    DiscImage& operator=(const DiscImage&) = delete;

    /* opens the image and checks that it is a GameCube disc (magic at 0x1C); Incomplete: a
       compressed file that is shorter than its header says */
    Result open(const std::string& path);
    void close();
    bool isOpen() const { return mFd >= 0 || mNod; }
    /* exactly len bytes at disc offset off; any thread */
    bool read(void* dst, size_t len, uint64_t off);
    /* does the image reach the end of main.dol and of every file of the disc (FST)? False for a
       cut-off copy; images without the unused end of the disc are fine. Damage in the middle is
       not found. */
    bool complete();

private:
    int mFd = -1;               /* plain image */
    NodHandle* mNod = nullptr;  /* compressed image; one position, so reads take mLock */
    std::mutex mLock;
};

/* the nod library's file, for the mod builder (tools/mods/gcdisc.py loads it too); "" = none */
std::string fe9_nod_library(void);

#endif
