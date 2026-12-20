#if TARGET_PC /* native port: the host C library's fixed-width types */
#include_next <stdint.h>
#else
#ifndef _STDINT_H_
#define _STDINT_H_

#ifdef __UINTPTR_TYPE__   /* host builds: 8 bytes also on LLP64 Windows */
typedef __UINTPTR_TYPE__ uintptr_t;
#else
typedef unsigned long int uintptr_t;
#endif

#endif
#endif
