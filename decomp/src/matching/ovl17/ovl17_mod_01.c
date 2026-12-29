/* Merged Pure-C TU: ovl17/ovl17_mod_01 (5 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad00[0x19A60];
    s32 f19A60;
} GState;
typedef struct {
    u8 pad00[4];
    u8 f04;
    u8 pad05[0x23];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x16E];
    s8 f1A2;
    u8 pad1A3;
    s32 f1A4;
    u8 pad1A8[0x70];
    s32 f218;
    u8 pad21C[0x42];
    s16 f25E;
    u8 pad260[0x0F];
    u8 f26F;
    u8 pad270[0x69];
    u8 f2D9;
    u8 pad2DA;
    u8 f2DB;
} Work;
typedef struct {
    u8 pad0[0x19A3C];
    s32 unk_19A3C;
} GlobalC76B0;
typedef struct {
    s32 w[8];
} Copy32;

extern void (*ovl17_D_80167d90[])(Work *, s32, s32);
extern u16 ovl17_D_80167ca4[];
extern u16 ovl17_D_80167cc4[];
extern Copy32 ovl17_D_80167d10[];
extern void (*ovl17_D_80167db0[])(void *, s32, s32);
extern s32 ovl17_D_80167dc0;

extern void func_8004db5c(Work *);
extern void func_8004dcb8(Work *, s32);
extern s32 func_80074d64(s32, s32);
extern void ovl17_801667b0(Work *);
extern void ovl17_80167a60(Work *);
extern s32 func_80033604(void);
extern s32 func_800339dc();
extern s32 func_80036ed8();
extern s32 func_800667d4();
extern s32 func_80089d54();
extern s32 ovl17_80166b94();
extern s32 ovl17_801678c8();
extern s32 ovl17_80167b1c();

void ovl17_80161cf0(Work *arg0) {
    extern GState D_800c76b0;

    if (!(D_800c76b0.f19A60 & 0x20000000)) {
        if (arg0->f26F & 0x7F) {
            arg0->f26F--;
        }
        if (arg0->f2D9 != 0) {
            arg0->f2D9--;
        }
        ovl17_D_80167d90[arg0->f04](arg0, arg0->f1A4, arg0->f218);
        arg0->f1A2 = -arg0->f2C / 1800;
        func_8004db5c(arg0);
        func_8004dcb8(arg0, 0x600);
        ovl17_801667b0(arg0);
        ovl17_80167a60(arg0);
    } else if (arg0->f2DB != 0) {
        s32 y = func_80074d64(arg0->f28, arg0->f30) + 0x46;
        if (y < arg0->f25E) {
            arg0->f2C = y;
        } else {
            arg0->f2C = arg0->f25E;
        }
    }
}

void ovl17_80161e0c(void *arg0, s32 arg1, s32 arg2) {
    extern GlobalC76B0 D_800c76b0;

    s32 s0;
    u32 i;
    u8 *p;
    u8 *s2;
    u32 flags;

    *(s32 *)((s8 *)arg0 + 4) = 0x01000000;
    *(s32 *)arg0 |= 0xC00000;
    s0 = func_80033604() & 3;
    {
        s32 hp;
        u8 *q;
        if (D_800c76b0.unk_19A3C & 0x20) {
            hp = ovl17_D_80167cc4[func_80033604() & 0xF] + s0;
        } else {
            hp = ovl17_D_80167ca4[func_80033604() & 0xF] + s0;
        }
        i = 0;
        q = (u8 *)arg0;
        *(s16 *)((s8 *)arg0 + 0x1F2) = hp;
        *(s8 *)((s8 *)arg0 + 0x1ED) = 6;
        *(s8 *)((s8 *)arg0 + 0x1EE) = 6;
        *(s8 *)((s8 *)arg0 + 0x1EF) = 6;
        *(s16 *)((s8 *)arg0 + 0x26C) = 0;
        *(s16 *)((s8 *)arg0 + 0x268) = 0;
        *(s16 *)((s8 *)arg0 + 0x264) = 0;
        do {
            *(s32 *)(q + 0x2B4) = 0;
            i++;
            q += 4;
        } while (i < 0xCU);
    }
    *(s32 *)((s8 *)arg0 + 0x1E8) = 0x01000000;
    func_80089d54(arg0, arg1, arg2, 0x100);
    *(s8 *)((s8 *)arg0 + 0x25C) = 0;
    *(s8 *)((s8 *)arg0 + 0x25D) = 8;
    p = *(u8 **)((s8 *)arg0 + 0x234) + 0xBC0;
    *(s16 *)(p + 0x134) = 0x60;
    *(s16 *)(p + 0x136) = 0x60;
    *(s16 *)(p + 0x138) = 0x200;
    *(s16 *)(p + 0x130) = 0;
    *(s16 *)(p + 0x132) = 0;
    *(s16 *)(p + 0x13A) = 0x138;
    func_800339dc((s8 *)arg0 + 0x208, 0, 0x03200320, 0, (s8 *)arg0 + 0x28);
    s2 = (u8 *)arg0 + 0x2B4;
    s2[9] = 8;
    *(s32 *)((s8 *)arg0 + 0x284) = 1;
    *(Copy32 *)((s8 *)arg0 + 0x120) = ovl17_D_80167d10[0];
    *(s16 *)((s8 *)arg0 + 0x28A) = 0x320;
    if (func_80036ed8(arg0, (s8 *)arg0 + 0x2DC, 0x25, 1) == 0) {
        *(s32 *)(s2 + 0x28) = 0;
    }
    switch (*(u16 *)((s8 *)arg0 + 0x1AA) & 0xF) {
    case 0:
        s2[0xA] = 0;
        *(s16 *)(s2 + 2) = 0;
        *(s32 *)arg0 |= 0x0C000000;
        break;
    case 2:
    case 3:
        s2[0xA] = 1;
        *(s16 *)(s2 + 2) = 0x800;
        *(s16 *)((s8 *)arg0 + 0x68) = 0x800;
        *(s16 *)((s8 *)arg0 + 0x134) = 0;
        *(s32 *)arg0 |= 0x10000000;
        *(s32 *)(s2 + 0x14) = *(s32 *)((s8 *)arg0 + 0x2C) + 0x4E2;
        break;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        s2[0xA] = 3;
        *(s16 *)(s2 + 2) = 0x800;
        s2[0x18] = (s8)((*(u8 *)((s8 *)arg0 + 0x1AB) - 4) >> 1);
        *(s16 *)((s8 *)arg0 + 0x66) = (s16)(s2[0x18] << 0xA);
        *(Copy32 *)((s8 *)arg0 + 0x120) = ovl17_D_80167d10[2];
        func_800667d4((s8 *)arg0 + 0x28, 0x320, 1 << *(u8 *)((s8 *)arg0 + 0x1A2), 0x400);
        ovl17_80166b94(arg0);
        flags = *(u16 *)((s8 *)arg0 + 0x1AA) & 0xF0;
        if (flags == 0) {
            *(s32 *)(s2 + 0x14) = -0xF78;
        } else {
            *(s32 *)(s2 + 0x14) = -((flags >> 4) * 0x708) + 0x4E2;
        }
        s2[0xD] = 1;
        break;
    }
}

void ovl17_80162148(void *arg0, s32 arg1, s32 arg2) {
    u8 *p = (u8 *)arg0 + 0x2B4;

    ovl17_801678c8();
    ovl17_D_80167db0[*(u8 *)((u8 *)arg0 + 0x2BE)](arg0, arg1, arg2);
    ovl17_80167b1c(arg0);
    if (*(s16 *)((u8 *)arg0 + 0x2B4) != 0) {
        *(s16 *)((u8 *)arg0 + 0x2B4) -= 1;
    }
    if (p[0x1A] != 0) {
        p[0x1A] -= 1;
    }
    if (*(s16 *)(p + 4) != 0) {
        *(u16 *)(p + 6) += 1;
    } else {
        *(u16 *)(p + 6) = 0;
        p[0x1B] = *(u8 *)((u8 *)arg0 + 5);
        p[0x1C] = *(u8 *)((u8 *)arg0 + 6);
        p[0x1D] = *(u8 *)((u8 *)arg0 + 7);
    }
}

void ovl17_80162218(void *arg0) {
    ((s32 (*)()) (&ovl17_D_80167dc0)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void ovl17_8016224c(void *arg0, s32 arg1, s32 arg2) {
    u16 temp_v0;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x300;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = (u16) (((func_80033604() & 0xFF) + 0xA) & 0x1F);
        
    case 1:
        func_80089d54(arg0, arg1, arg2, 0x400);
        temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
        if ((s16) temp_v0 == -1) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
            if (func_80033604() & 1) {
                (*(s32 *)((s8 *)(arg0) + (4))) = 0x01040000;
            }
        }
        return;
    }
}
