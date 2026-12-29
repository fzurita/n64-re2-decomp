/* Merged Pure-C TU: ovl26/ovl26_mod_08 (5 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad[0x19A78];
    u16 f19A78;
} S_c76b0;

extern S_c76b0 D_800c76b0;
extern u8 ovl26_D_80167230[];

extern s32 ovl26_80165770();
extern s32 ovl26_80166b98();
extern s32 func_80033604();
void ovl26_80165d20(void *arg0);

void ovl26_80165980(void *arg0) {
    extern s32 ovl26_8016561c();

    s32 temp_s0;
    s32 var_s1;
    s32 var_s3;

    ovl26_8016561c(arg0);
    (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) | 1);
    if ((((*(u8 *)((s8 *)(arg0) + (0x26E))) % 3) != 0) || ((*(u8 *)((s8 *)(arg0) + (0x2D9))) != 0)) {
        var_s1 = 0xC;
        var_s3 = 0xE;
    } else {
        var_s1 = 6;
        var_s3 = 9;
    }
    temp_s0 = (var_s1 - 1) & 0xFF;
    ovl26_80166b98(arg0, temp_s0, 0);
    ovl26_80166b98(arg0, temp_s0, 3);
    ovl26_80165770(arg0, var_s1, var_s3);
}

void ovl26_80165a48(void *arg0, s32 arg1, s32 arg2) {
    extern s32 ovl26_80165310();
    extern s32 ovl26_8016561c();
    extern s32 ovl26_801656c0();

    s8 *temp_s1;

    temp_s1 = (s8 *)arg0 + 0x2B4;
    if (*(u8 *)(temp_s1 + 0x25) == 0) {
        if (*(u8 *)((s8 *)arg0 + 6) == 0) {
            ovl26_80165310(arg0, 3, 6);
            ovl26_80165310(arg0, 3, 6);
            *(s32 *)arg0 &= ~4;
            ovl26_8016561c(arg0, arg1, arg2);
            D_800c76b0.f19A78 &= 0xFFBF;
            *(s8 *)(temp_s1 + 0xD) = 7;
            *(s8 *)(temp_s1 + 0xF) = 3;
            *(s16 *)(temp_s1 + 0x20) = 1;
        } else {
            ovl26_801656c0(arg0, arg1, arg2);
        }
    } else if (*(u8 *)((s8 *)arg0 + 6) == 0) {
        *(u8 *)((s8 *)arg0 + 6) = 1;
        *(u16 *)((s8 *)arg0 + 0x1F4) = 0x78;
        ovl26_80165310(arg0, 3, 6);
        ovl26_80165310(arg0, 3, 6);
        *(s8 *)(temp_s1 + 0xD) = 7;
        *(s8 *)(temp_s1 + 0xF) = 3;
        *(s16 *)(temp_s1 + 0x20) = 1;
    } else {
        if (--(*(s16 *)((s8 *)arg0 + 0x1F4)) == 0) {
            *(s32 *)((s8 *)arg0 + 4) = 0x07000000;
        }
    }
    ovl26_80165d20(arg0);
}

void ovl26_80165b8c(void *arg0, s32 arg1, s32 arg2) {
    extern void ovl26_80165310(void *, s32, s32);
    extern void ovl26_8016561c(void *, s32, s32);
    extern void ovl26_801656c0(void *);

    u32 i;
    if ((*(u8 *)((u8 *)arg0 + 6)) == 0) {
        ovl26_8016561c(arg0, arg1, arg2);
        (*(u8 *)((u8 *)arg0 + 0x2C1)) = 0x45;
        (*(u8 *)((u8 *)arg0 + 0x2C3)) = 3;
        ovl26_80165310(arg0, 8, 4);
        for (i = 0; i < 26; i++) {
            s32 off = i * 0x178;
            *(s32 *)((*(s32 *)((u8 *)arg0 + 0x234)) + off + 0x60) = 0x3F2F5F;
        }
        return;
    }
    ovl26_801656c0(arg0);
}

void ovl26_80165c1c(void *arg0) {
    extern s32 ovl26_8016561c();
    extern s32 ovl26_801656c0();

    u32 var_a0;
    void *temp_s2;
    u8 *p;

    temp_s2 = (unsigned char *)(arg0) + 0x2B4;
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        ovl26_8016561c();
        ovl26_80166b98(arg0, ovl26_D_80167230[func_80033604() & 0xF], 0xA);
        ovl26_80166b98(arg0, ovl26_D_80167230[func_80033604() & 0xF], 0xA);
        ovl26_80166b98(arg0, ovl26_D_80167230[func_80033604() & 0xF], 0xA);
        (*(s8 *)((s8 *)(arg0) + (0x25D))) = 0;
        (*(s8 *)((s8 *)(temp_s2) + (0x24))) = 0x2D;
        (*(s8 *)((s8 *)(temp_s2) + (0xD))) = 7;
        (*(s8 *)((s8 *)(temp_s2) + (0xF))) = 3;
        for (var_a0 = 0; var_a0 < 0x1AU; var_a0++) {
            p = (*(u8 **)((s8 *)(arg0) + (0x234))) + var_a0 * 0x178;
            (*(s32 *)(p + 0x60)) = 0x3F3F3F;
        }
    } else {
        ovl26_801656c0(arg0);
    }
    (*(s16 *)((s8 *)(temp_s2) + (0x20))) = 1;
}

void ovl26_80165d20(void *arg0) {
    s32 temp_v0;
    s32 var_a1;
    s32 var_a2;
    s32 var_v1;
    u32 var_t1;
    u8 *temp_a3;

    for (var_t1 = 0; var_t1 < 0x1AU; var_t1++) {
        temp_a3 = (*(u8 **)((s8 *)(arg0) + (0x234))) + var_t1 * 0x178;
        temp_v0 = (*(s32 *)(temp_a3 + 0x60));
        var_a2 = temp_v0 & 0xFF;
        if (var_a2 != 0) {
            var_a2 -= 1;
        }
        var_a1 = temp_v0 & 0xFF00;
        if (var_a1 != 0) {
            var_a1 -= 0x100;
        }
        var_v1 = temp_v0 & 0xFF0000;
        if (var_v1 & 0xFF0000) {
            var_v1 += 0xFFFF0000;
        }
        (*(s32 *)(temp_a3 + 0x60)) = (s32)(var_v1 | var_a1 | var_a2);
    }
}
