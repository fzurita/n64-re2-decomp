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
    s16 vx;
    s16 vy;
    s16 vz;
} SVEC3;

typedef struct {
    u8 pad0[0x1060];
    u8 f1060[0x18];
    s32 f1078;
    u8 pad107C[0x14C8 - 0x107C];
    u8 f14C8[0x18];
    s32 f14E0;
} Sub234;

typedef struct {
    u8 pad0[4];
    u32 f04;
    u8 pad08[0x66 - 8];
    s16 f66;
    u8 pad68[0x1A8 - 0x68];
    s16 f1A8;
    u8 pad1AA[0x1E8 - 0x1AA];
    u32 f1E8;
    u8 pad1EC[0x234 - 0x1EC];
    Sub234 *f234;
    u8 pad238[0x25C - 0x238];
    u8 f25C;
} Obj5f1d0;

typedef struct {
    u8 pad0[0x18210];
    s8 f18210;
    u8 pad18211[0x19A5C - 0x18211];
    u32 f19A5C;
} GlobalC76B0;

extern u32 func_80033604(void);
extern void func_80037780(s32, s32, void *, SVEC3 *);
extern s32 func_80089d54(void *, s32, s32, s32);
extern GlobalC76B0 D_800c76b0;
extern s8 D_8010dc05;
extern s8 D_8010dc06;

void func_8005f1d0(Obj5f1d0 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    SVEC3 sp10;

    if (*(u8 *)((u8 *)arg0 + 7) == 0) {
        *(u8 *)((u8 *)arg0 + 7) = 1;
        arg0->f1E8 = 0x09010F00;
    }
    if (arg0->f1A8 != 0) {
        Sub234 *p = arg0->f234;
        sp10.vx = 0;
        sp10.vy = 200;
        sp10.vz = 0;
        if (arg0->f1A8 < p->f1078 + 300) {
            func_80037780((((func_80033604() & 0xFF) * 4) + 0x60C) | 0x1A000000, arg0->f66, p->f1060, &sp10);
        }
        p = arg0->f234;
        if (arg0->f1A8 < p->f14E0 + 300) {
            func_80037780((((func_80033604() & 0xFF) * 4) + 0x60C) | 0x1A000000, arg0->f66, p->f14C8, &sp10);
        }
    }
    {
        s32 x = D_800c76b0.f18210;
        if ((arg3 & 8) || x < D_8010dc06) {
            arg0->f66 -= 0x40;
        }
        if ((arg3 & 2) || x > D_8010dc05) {
            arg0->f66 += 0x40;
        }
    }
    if (func_80089d54(arg0, arg1, arg2, 0x10100) != 0) {
        arg0->f04 = 0x01000000;
        arg0->f25C &= ~0x12;
        D_800c76b0.f19A5C &= ~0x80;
    }
}
