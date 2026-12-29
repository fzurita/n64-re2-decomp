#define _LANGUAGE_C
#define _MIPS_SZLONG 32
#define BUILD_VERSION 6
#define _FINALROM
#define __USE_ISOC99
#define __MIPSEB__
#line 1 "spsetstat.c"
#include "PR/os_internal.h"
#include "PR/rcp.h"

// TODO: this comes from a header

void __osSpSetStatus(u32 data) {
    IO_WRITE(SP_STATUS_REG, data);
}
