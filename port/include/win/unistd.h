/* Windows (docs/port/WINDOWS.md): MinGW's unistd.h plus the few POSIX calls the runtime uses
   that the C runtime does not have (setenv / unsetenv, pread). This folder is on the include path
   of the runtime files only (port/CMakeLists.txt). */
#pragma once
#include_next <unistd.h>
#include <fcntl.h>
#include <io.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>

#ifdef __cplusplus
extern "C" {
#endif
static inline int fe9_setenv(const char* n, const char* v, int overwrite) {
    if (!overwrite && getenv(n)) return 0;
    return _putenv_s(n, v) == 0 ? 0 : -1;
}
static inline int fe9_unsetenv(const char* n) { return _putenv_s(n, "") == 0 ? 0 : -1; }
#define setenv fe9_setenv
#define unsetenv fe9_unsetenv
/* positional read (ReadFile with an offset: safe when the DVD thread and others share the
   descriptor of the disc image) */
long long fe9_pread(int fd, void* buf, size_t n, long long off);   /* dol-extra/win_posix.cpp */
#define pread fe9_pread
/* disc images and saves are binary: no CRLF translation */
#undef O_RDONLY
#define O_RDONLY (_O_RDONLY | _O_BINARY)
#ifdef __cplusplus
}
#endif
