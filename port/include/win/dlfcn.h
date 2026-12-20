/* Windows (docs/port/WINDOWS.md): the few dlfcn calls of the runtime (symbol names for
   diagnostics, dlsym of the executable's own symbols). Implemented with DbgHelp over the
   executable's COFF symbol table in dol-extra/win_posix.cpp. */
#pragma once
#ifdef __cplusplus
extern "C" {
#endif
typedef struct {
    const char* dli_fname;
    void* dli_fbase;
    const char* dli_sname;
    void* dli_saddr;
} Dl_info;
#define RTLD_DEFAULT ((void*)0)
#define RTLD_NOW 2
#define RTLD_LAZY 1
int dladdr(const void* addr, Dl_info* info);
void* dlsym(void* handle, const char* name);
void* dlopen(const char* file, int mode);
const char* dlerror(void);
#ifdef __cplusplus
}
#endif
