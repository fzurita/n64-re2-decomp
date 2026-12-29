/* Merged Pure-C TU: ovl12/ovl12_mod_05 (7 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u32 flags;
    u8 pad04[0x12C];
    u32 f130;
    u32 f134;
    u8 pad138[0x40];
} Part12;
typedef struct {
    u8 pad0[7];
    s8 f07;
    u8 f08;
} Sub2B4;
typedef struct {
    u8 pad0[4];
    s32 f04;
    u8 f08;
    u8 pad09[0x5D];
    u16 f66;
    u8 pad68[0x1BC];
    s32 f224;
    s32 f228;
    u8 pad22C[8];
    Part12 *f234;
    u8 pad238[0x18];
    void *f250;
    u8 pad254[0x1B];
    u8 f26F;
} PlayerWork;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad[0x1A3C];
        u32 f1A3C;
        u8 pad1A40[0x38];
        u16 f1A78;
        u8 pad1A7A[6];
        PlayerWork pl;
    } s18000;
} GameState;
typedef struct {
    u8 pad0[4];
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 pad08[0x24];
    s32 f2C;
    u8 pad30[0x36];
    u16 f66;
    u8 pad68[0x178];
    s16 f1E0;
    s16 f1E2;
    u8 pad1E4[4];
    s32 f1E8;
    u8 pad1EC[0x1A];
    s8 f206;
    u8 pad207[0x1D];
    s32 f224;
    s32 f228;
    u8 pad22C[8];
    Part12 *f234;
    u8 pad238[0x26];
    s16 f25E;
    u8 pad260[0x54];
    Sub2B4 f2B4;
} Work12;
typedef struct {
    u8 pad0[6];
    s16 f06_16;
    u8 pad08[0x1E1];
    u8 f1E9;
    u8 pad1EA[0xCB];
    s8 f2B5;
    u8 pad2B6[5];
    s8 f2BB;
} Work12Alt;
typedef struct {
    u8 pad0[0x19A78];
    u16 f19A78;
    u16 f19A7A;
    u8 pad1[0x19C22 - 0x19A7C];
    u8 f19C22;
} S_800c76b0;
typedef struct {
    u8 pad0[0x19A5C];
    s32 unk_19A5C;
    u8 pad1[0x19D3C - 0x19A60];
    void *unk_19D3C;
} GlobalC76B0;

extern u8 ovl12_D_80166dd8[];
extern u8 ovl12_D_80166c88[];
extern s32 D_800e1130;

extern void func_80032bd8(void *, s32, s32);
extern void func_800331fc(void *, s32, s32, s32);
extern void func_8003331c(void *, s32, s32, s32);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern void func_80052d10(s32, s32, s32, s32);
extern void ovl12_80166980(void *, s32, s32);
extern s32 func_80032b5c();
extern s32 func_80032e74();
extern s32 func_80033604(void);
extern s32 func_800653d0();
extern s32 func_80065628();
extern s32 ovl12_801664d8();
extern s32 ovl12_80166590();
extern s32 ovl12_80166b60();
extern s32 ovl12_80166bd4();
extern void ovl12_801621a0();
extern s32 func_80032dbc();
extern s32 func_80032fac();
extern s32 ovl12_80163604();
extern s32 ovl12_80164140();

void ovl12_801638b4(Work12 *arg0, s32 arg1, s32 arg2) {
    extern s32 func_800334c8(void *, s32, s32, s32);
    extern void func_80033648(void *);
    extern s32 func_80089d54(void *, s32, s32, s32);
    extern GameState D_800c76b0;

    PlayerWork *pl = &D_800c76b0.s18000.pl;
    Sub2B4 *sub = &arg0->f2B4;
    u32 i;
    Part12 *p;

    if (arg0->f07 == 0) {
        arg0->f07 = 1;
        sub->f08 = 0;
        arg0->f1E0 = 0;
        arg0->f206 = 0xC;
        arg0->f1E8 = 0x17001F00;
        func_80089d54(arg0, arg1, arg2, 0x80);
        sub->f07 = 0;
        pl->f250 = arg0;
        func_800331fc(pl, arg1, arg2, 0);
        pl->f224 = arg0->f224;
        pl->f228 = arg0->f228;
        pl->f26F |= 0x80;
        pl->f66 = arg0->f66 + 0x800;
        pl->f04 = 0x06000000;
        func_80052d10(0x1E, 0x32, 0x96, 0);
        func_80052c6c(8, 0xFA, 0x1E);
        func_80052bd0(5, 0x32);
        func_80052c6c(0x3C, 0x78, 0x32);
        func_80052bd0(5, 0x46);
        func_80052bd0(5, 0x55);
        func_80052bd0(0x14, 0x64);
        func_80052d10(8, 0x64, 0xFA, 0x71);
        func_80052d10(0x3C, 0xFA, 0, 0x79);
    } else {
        func_800331fc(pl, arg1, arg2, 0);
        func_8003331c(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x80) != 0) {
            ((Work12Alt *)arg0)->f06_16 = 0x100;
            arg0->f1E8 = 0x18001F00;
            func_800334c8(arg0, arg1, arg2, 0);
            func_80089d54(arg0, arg1, arg2, 0x80);
            ((Work12Alt *)arg0)->f2BB = 0;
            return;
        }
        if (((Work12Alt *)arg0)->f1E9 == 0x62) {
            sub->f07 = 0x12;
            p = &arg0->f234[4];
            p->flags |= 0x80;
            p->f130 = 0x60;
            p->f134 = 0x101010;
        }
        if (((Work12Alt *)arg0)->f1E9 == 0x66) {
            for (i = 0; i < 4; i++) {
                p = &D_800c76b0.s18000.pl.f234[ovl12_D_80166dd8[i]];
                p->f130 = 0x60;
                p->f134 = 0x101010;
                p->flags |= 0x80;
            }
        }
    }
    if (arg0->f206 == 0 || (pl->f08 & 1)) {
        if (sub->f08 == 0) {
            sub->f08 = 1;
            D_800c76b0.s18000.f1A3C |= 0x04000100;
            D_800c76b0.s18000.f1A78 |= 0x40;
        }
        func_80032bd8(arg0, 0, 0);
        arg0->f1E2 += 0x28;
        if (arg0->f2C >= arg0->f25E) {
            arg0->f2C = arg0->f25E;
            arg0->f1E2 = 0;
            ((Work12Alt *)arg0)->f2B5 = 0;
        }
        if (pl->f08 & 1) {
            arg0->f206--;
        }
    } else {
        arg0->f206--;
    }
    ovl12_80166980(arg0, 4, 0);
    ovl12_80166980(arg0, 8, 4);
    ovl12_80166980(arg0, 8, 4);
    func_80033648(arg0);
}

s32 ovl12_80163c44(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 func_800334c8();
    extern s32 func_80033648();
    extern s32 func_80089d54();

    s32 temp_s0;
    u16 temp_v0;

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        func_800334c8(arg0, arg1, arg2, 0);
        temp_s0 = func_80089d54(arg0, arg1, arg2, 0x80);
        func_80032b5c(arg0, 0);
        if (temp_s0 != 0) {
            (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
            (*(u16 *)((s8 *)(arg0) + (0x1F4))) = 2U;
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x19001F00;
            func_800334c8(arg0, arg1, arg2, 0);
            func_80089d54(arg0, arg1, arg2, 0x80);
        }
    } else {
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x80) != 0) {
            temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
            (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
            if ((temp_v0 << 0x10) == 0) {
                (*(s8 *)((s8 *)(arg0) + (5))) = 0xC;
                (*(s16 *)((s8 *)(arg0) + (6))) = 0;
            }
        }
    }
    return func_80033648(arg0);
}

void ovl12_80163d60(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();

    s16 temp_v0;
    u16 temp_v0_2;
    void *temp_s1;

    temp_s1 = (unsigned char *)(arg0) + 0x2B4;
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(u8 *)((s8 *)(arg0) + (0x2B4))) = func_80065628();
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = (u16) (ovl12_D_80166c88[func_80033604() & 7] + 0x1E);
        (*(u16 *)((s8 *)(temp_s1) + (2))) = (u16) ((*(u16 *)((s8 *)(temp_s1) + (2))) + 0x12C);
    }
    ovl12_80166bd4(arg0);
    func_800653d0(arg0, 0, (*(u8 *)((s8 *)(arg0) + (0x2B4))), 1);
    temp_v0 = func_80032e74(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), (*(s16 *)((s8 *)(temp_s1) + (0xC))));
    (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + temp_v0);
    func_80032b5c(arg0, 0);
    temp_v0_2 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
    (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0_2;
    if ((temp_v0_2 << 0x10) == 0) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 2;
        (*(u16 *)((s8 *)(arg0) + (6))) = 0;
        (*(s8 *)((s8 *)(temp_s1) + (5))) = 0;
    }
    ovl12_80166590(arg0, temp_v0);
    func_80089d54(arg0, arg1, arg2, 0x100);
    ovl12_801664d8(arg0);
    ovl12_80166b60(arg0);
}

s32 ovl12_80163e94(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();

    u16 temp_v0;

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = 0x3CU;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0xF00;
    }
    temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
    (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 0;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01000F00;
    }
    func_80089d54(arg0, arg1, arg2, 0x100);
    return ovl12_801664d8(arg0);
}

void ovl12_80163f10(void *arg0) {
    extern S_800c76b0 D_800c76b0;

    ovl12_801621a0();
    if ((D_800c76b0.f19C22 == (*(u8 *)((s8 *)(arg0) + (0x1A2)))) && (((u32) (*(u32 *)((s8 *)(arg0) + (0x28C))) < 0xFA0U) || (D_800c76b0.f19A78 & 0x20) || (D_800c76b0.f19A7A & 1))) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 2;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
    }
}

void ovl12_80163f90(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();
    extern GlobalC76B0 D_800c76b0;

    void *s0;

    s0 = D_800c76b0.unk_19D3C;
    if (!(D_800c76b0.unk_19A5C & 0x10000000) || *(s16 *)((s8 *)s0 + 0x1F2) != 0) {
        s0 = &D_800e1130;
    }
    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case 0:
        *(u8 *)((s8 *)arg0 + 6) = 1;
        *(s16 *)((s8 *)arg0 + 0x1E0) = 0x1E;
        *(s16 *)((s8 *)arg0 + 0x1E4) = 0;
        *(s8 *)((s8 *)arg0 + 0x2B5) = 0;
        *(s8 *)((s8 *)arg0 + 0x2C9) = 0;
        *(u8 *)((s8 *)arg0 + 0x25C) &= 0xFD;
        *(s32 *)((s8 *)arg0 + 0x1E8) = ((func_80033604() & 0x3F) << 0x10) + 0x01000F00;
    case 1:
        func_800653d0(arg0, (s8 *)s0 + 0x28, 0, 0);
        func_80032dbc(arg0, *(s16 *)((s8 *)arg0 + 0x260), *(s16 *)((s8 *)arg0 + 0x262), 0x10);
        func_80032b5c(arg0, 0);
        if ((func_80032fac((s8 *)arg0 + 0x28, (s8 *)s0 + 0x28, *(s16 *)((s8 *)arg0 + 0x66), 0x100) == 0 && *(u32 *)((s8 *)arg0 + 0x28C) < 0x9C4U) || *(u8 *)((s8 *)arg0 + 0xD) != 0xFF) {
            *(u8 *)((s8 *)arg0 + 6) = 2;
            *(s32 *)((s8 *)arg0 + 0x1E8) = 0xF00;
        }
        break;
    case 2:
        break;
    }
    func_80089d54(arg0, arg1, arg2, 0x100);
    ovl12_801664d8(arg0);
}

void ovl12_80164108(void *arg0) {
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        ovl12_80164140();
        return;
    }
    ovl12_80163604();
}
