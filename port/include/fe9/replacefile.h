// Files that another program may hold for a moment (Windows: virus scanner, sync program). Without
// sharing, nobody else can open, move or delete them there, so each step is tried again for up to a second.
#pragma once
#include <cerrno>
#include <chrono>
#include <cstdio>
#include <system_error>
#include <thread>

namespace fe9 {
constexpr int kFileTries = 20;
inline void fileWait() { std::this_thread::sleep_for(std::chrono::milliseconds(50)); }

/* the finished temporary file takes the place of the old one (card_dol.cpp) */
bool replaceFile(const char* from, const char* to);

/* fopen; a sharing violation arrives as EACCES */
inline FILE* openFile(const char* path, const char* mode) {
    for (int k = 0;; k++) {
        FILE* f = fopen(path, mode);
        if (f || errno != EACCES || k == kFileTries) return f;
        fileWait();
    }
}

/* a std::filesystem step that reports into an error_code: fn(ec); true when it went through */
template <class F> bool fileStep(F fn) {
    for (int k = 0;; k++) {
        std::error_code ec;
        fn(ec);
        if (!ec) return true;
        if (ec == std::errc::no_such_file_or_directory || k == kFileTries) return false;
        fileWait();
    }
}
}
