#define _LANGUAGE_C
#define _MIPS_SZLONG 32
#define BUILD_VERSION 6
#define _FINALROM
#define __USE_ISOC99
#define __MIPSEB__
#line 1 "vigetcurrcontext.c"
#include "PR/os_internal.h"
#include "PRinternal/viint.h"

// TODO: this comes from a header

__OSViContext* __osViGetCurrentContext(void) {
    return __osViCurr;
}
