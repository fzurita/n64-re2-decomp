#define _LANGUAGE_C
#define _MIPS_SZLONG 32
#define _FINALROM
#include "PR/os_internal.h"
#include "PRinternal/controller.h"

s32 __osIdCheckSum(u16 *ptr, u16 *csum, u16 *icsum) {
    u16 data = 0;
    u32 j;

    *csum = *icsum = 0;

    for (j = 0; j < ((sizeof(__OSPackId) - sizeof(u32)) / sizeof(u8)); j += 2) {
        data = *(u16 *)((u8 *)ptr + j);
        *csum += data;
        *icsum += ~data;
    }

    return 0;
}
