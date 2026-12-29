#define _LANGUAGE_C
#define _MIPS_SZLONG 32
#define BUILD_VERSION 6
#define _FINALROM
#define __USE_ISOC99
#define __MIPSEB__
#line 1 "epirawwrite.c"
#include "PRinternal/piint.h"
#include "PR/ultraerror.h"

// TODO: this comes from a header

s32 __osEPiRawWriteIo(OSPiHandle* pihandle, u32 devAddr, u32 data) {
    register u32 stat;
    register u32 domain;

#ifdef _DEBUG
    if (devAddr & 0x3) {
        __osError(ERR_OSPIRAWWRITEIO, 1, devAddr);
        return -1;
    }
#endif

    EPI_SYNC(pihandle, stat, domain);
    IO_WRITE(pihandle->baseAddress | devAddr, data);

    return 0;
}
