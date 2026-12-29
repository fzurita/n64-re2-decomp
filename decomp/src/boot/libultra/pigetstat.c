#define _LANGUAGE_C
#define _MIPS_SZLONG 32
#define BUILD_VERSION 6
#define _FINALROM
#define __USE_ISOC99
#define __MIPSEB__
#line 1 "pigetstat.c"
#include "PR/os_internal.h"
#include "PRinternal/piint.h"

// TODO: this comes from a header

u32 osPiGetStatus(void) {
    return IO_READ(PI_STATUS_REG);
}
