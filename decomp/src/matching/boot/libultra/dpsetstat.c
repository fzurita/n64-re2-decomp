#define _LANGUAGE_C
#define _MIPS_SZLONG 32
#define BUILD_VERSION 6
#define _FINALROM
#define __USE_ISOC99
#define __MIPSEB__
#line 1 "dpsetstat.c"
#include "PR/os_internal.h"
#include "PR/rcp.h"

// TODO: this comes from a header

void osDpSetStatus(u32 data) {
    IO_WRITE(DPC_STATUS_REG, data);
}
