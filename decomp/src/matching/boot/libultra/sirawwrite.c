#define _LANGUAGE_C
#define _MIPS_SZLONG 32
#define BUILD_VERSION 6
#define _FINALROM
#define __USE_ISOC99
#define __MIPSEB__
#line 1 "sirawwrite.c"
#include "PR/os_internal.h"
#include "PRinternal/siint.h"
#include "assert.h"








































// Adjust line numbers to match assert
#if BUILD_VERSION < VERSION_J
#line 46
#endif

// TODO: this comes from a header

s32 __osSiRawWriteIo(u32 devAddr, u32 data) {
    assert((devAddr & 0x3) == 0);

    if (__osSiDeviceBusy()) {
        return -1;
    }

    IO_WRITE(devAddr, data);
    return 0;
}
