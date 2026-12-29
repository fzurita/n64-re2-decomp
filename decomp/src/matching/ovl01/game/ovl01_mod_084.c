/* Merged Pure-C TU: ovl01/game/ovl01_mod_086 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    void (*fn)(void);
    u8 pad[0x10];
    s32 f14;
    s32 f18;
} Err;
typedef struct {
    u8 pad[0x40];
    void *f40;
} Mem;
typedef struct {
    Err *err;
    Mem *mem;
} Ctx;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    u8 pad[0x10];
    s32 f20;
    void *f24;
} Node;

void func_8003025c(Ctx *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    extern Node *func_8002fd38(Ctx *, s32, s32);
    extern s32 func_80030edc(s32, s32);

    Mem *mem = arg0->mem;
    Node *node;

    if (arg1 != 1) {
        do {
            arg0->err->f14 = 0xB;
            arg0->err->f18 = arg1;
            arg0->err->fn();
        } while (0);
    }
    arg3 = func_80030edc(arg3, arg4);
    node = func_8002fd38(arg0, arg1, 0x74);
    node->f0 = 0;
    node->f4 = arg3;
    node->f8 = arg2;
    node->fC = arg4;
    node->f20 = 0;
    node->f24 = mem->f40;
    mem->f40 = node;
}

void func_80030324(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    extern s32 func_8002fd38();
    extern s32 func_80030edc();

    void *temp_s3;
    void *temp_v0;

    temp_s3 = (*(s32 **)((s8 *)(arg0) + (4)));
    if (arg1 != 1) {
        do {
            (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x14))) = 0xB;
            (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x18))) = arg1;
            (*(s32 (**)())((*(s32 **)(arg0))))();
        } while (0);
    }
    arg3 = func_80030edc(arg3, arg4);
    temp_v0 = (void *)func_8002fd38(arg0, arg1, 0x74);
    (*(s32 *)(temp_v0)) = 0;
    (*(s32 *)((s8 *)(temp_v0) + (4))) = arg3;
    (*(s32 *)((s8 *)(temp_v0) + (8))) = arg2;
    (*(s32 *)((s8 *)(temp_v0) + (0xC))) = arg4;
    (*(s32 *)((s8 *)(temp_v0) + (0x20))) = 0;
    (*(s32 **)((s8 *)(temp_v0) + (0x24))) = (void *) (*(s32 **)((s8 *)(temp_s3) + (0x44)));
    (*(s32 **)((s8 *)(temp_s3) + (0x44))) = temp_v0;
}
