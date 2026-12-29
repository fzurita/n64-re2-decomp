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
    u8 f00;
    u8 pad01;
    s8 f02;
    u8 pad03[5];
    s8 f08;
    u8 pad09[2];
    u8 f0B;
    u8 pad0C;
    s8 f0D;
    u8 pad0E;
    s8 f0F;
    u8 pad10[5];
    u8 f15;
} Sub2B4;

typedef struct {
    u32 f00;
    union {
        s32 w;
        struct {
            u16 h0, h2;
        } h;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x20];
    s32 f28;
    u8 pad2C[0x3A];
    s16 f66;
    u8 pad68[0x142];
    u16 f1AA;
    u8 pad1AC[0x3C];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x66];
    u8 f25C;
    u8 pad25D[3];
    s16 f260;
    s16 f262;
    u8 pad264[0xC];
    s16 f270;
    u8 pad272[0x42];
    Sub2B4 f2B4;
    u8 pad2CA[3];
    u8 f2CD;
} Work;

typedef struct {
    u8 pad00[0x19A78];
    u16 f19A78;
    u8 pad19A7A[0x19D3C - 0x19A7A];
    Work *f19D3C;
} GState;

extern void func_80032b5c(Work *, s32);
extern void func_800334c8(Work *, s32, s32, s32);
extern void func_800653d0(Work *, s32 *, s32, s32);
extern void func_80089d54(Work *, s32, s32, s32);
extern void ovl26_80162948(Work *);
extern s16 ovl26_80166d64(Work *, s16, s16, s32);
extern GState D_800c76b0;
extern Work D_800e1130;

void ovl26_801626ac(Work *arg0, s32 arg1, s32 arg2) {
    Work *target;
    Sub2B4 *sub;

    if (arg0->f2B4.f00 != 0) {
        target = D_800c76b0.f19D3C;
    } else {
        target = &D_800e1130;
    }
    sub = &arg0->f2B4;
    switch (arg0->f04.b.b2) {
    case 0:
        if (arg0->f1AA == 0x6002) {
            if (arg0->f270 == 0) {
                return;
            }
            arg0->f1AA &= 0xFFF;
        }
        arg0->f04.b.b2 = 1;
        arg0->f1E8 = ((arg0->f2CD * 0xD + 1) << 24) + 0x3F00;
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x40);
        arg0->f25C &= ~2;
        sub->f0D = 3;
        sub->f0F = 3;
        D_800c76b0.f19A78 &= ~0x40;
        arg0->f00 &= ~4;
        sub->f02 = 0;
        arg0->f2B4.f15 = 0;
        break;
    case 1:
        func_800653d0(arg0, &target->f28, 0, 0);
        arg0->f66 += ovl26_80166d64(arg0, arg0->f260, arg0->f262, 6);
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x40);
        func_80032b5c(arg0, 0);
        if (sub->f0B == 0) {
            arg0->f04.b.b2 = 2;
        }
        if (sub->f15 >= 0x79) {
            arg0->f04.b.b1 = 3;
            arg0->f04.h.h2 = 0;
        }
        break;
    case 2:
        arg0->f04.b.b2 = 3;
        arg0->f1F4 = 0x5A;
    case 3:
        func_800653d0(arg0, &target->f28, 0, 0);
        arg0->f66 += ovl26_80166d64(arg0, arg0->f260, arg0->f262, 6);
        sub->f08 = 0;
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x40);
        if (--arg0->f1F4 == 0) {
            arg0->f04.b.b2 = 1;
            arg0->f2B4.f15 = 0;
        }
        break;
    }
    ovl26_80162948(arg0);
}
