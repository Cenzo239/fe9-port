/* Windows (docs/port/WINDOWS.md): backtrace for the crash reports, dol-extra/win_posix.cpp */
#pragma once
#ifdef __cplusplus
extern "C" {
#endif
int backtrace(void** buf, int n);
void backtrace_symbols_fd(void* const* buf, int n, int fd);
#ifdef __cplusplus
}
#endif
