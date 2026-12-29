typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 pad0[0x19A3C];
    s32 unk_19A3C;
} GlobalC76B0;

typedef struct {
    s32 w[8];
} Copy32;

extern s32 func_80033604(void);
extern s32 func_800339dc();
extern s32 func_80036ed8();
extern s32 func_800667d4();
extern s32 func_80089d54();
extern s32 ovl17_80166b94();
extern GlobalC76B0 D_800c76b0;
extern u16 ovl17_D_80167ca4[];
extern u16 ovl17_D_80167cc4[];
extern Copy32 ovl17_D_80167d10[];

void ovl17_80161e0c(void *arg0, s32 arg1, s32 arg2) {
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
