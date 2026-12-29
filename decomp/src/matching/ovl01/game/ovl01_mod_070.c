/* Merged Pure-C TU: ovl01/game/ovl01_mod_072 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0xC];
    s32 fC;
    u32 f10;
} Sub170;
typedef struct {
    s32 f0;
    void (*fn)(void *, s32, s32, s32, s32, u32 *, u32);
} Sub180;
typedef struct {
    s32 f0;
    void (*fn)(void *, s32, s32, u32);
} Sub188;
typedef struct {
    u8 pad0[0x170];
    Sub170 *f170;
    u8 pad174[0xC];
    Sub180 *f180;
    u8 pad184[4];
    Sub188 *f188;
} Ctx_2e640;

void func_8002e640(Ctx_2e640 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, u32 *arg5, u32 arg6);

void func_8002e5d0(void *arg0, s32 arg1) {
    void *temp_s0;

    temp_s0 = (*(s32 **)((s8 *)(arg0) + (0x170)));
    if (arg1 == 0) {
        if ((*(s32 *)((s8 *)(arg0) + (0x44))) != 0) {
            (*(s32 **)((s8 *)(temp_s0) + (4))) = &func_8002e640;
        } else {
            (*(s32 **)((s8 *)(temp_s0) + (4))) = (s32 *) (*(s32 **)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x180)))) + (4)));
        }
    } else {
        (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x14))) = 4;
        (*(s32 (**)())((*(s32 **)(arg0))))();
    }
    (*(s32 *)((s8 *)(temp_s0) + (0x18))) = 0;
    (*(s32 *)((s8 *)(temp_s0) + (0x14))) = 0;
}

void func_8002e640(Ctx_2e640 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, u32 *arg5, u32 arg6) {
    Sub170 *s = arg0->f170;
    u32 cnt;
    u32 done;
    cnt = arg6 - *arg5;
    if (cnt > s->f10) {
        cnt = s->f10;
    }
    done = 0;
    arg0->f180->fn(arg0, arg1, arg2, arg3, s->fC, &done, cnt);
    arg0->f188->fn(arg0, s->fC, arg4 + *arg5 * 4, done);
    *arg5 += done;
}
