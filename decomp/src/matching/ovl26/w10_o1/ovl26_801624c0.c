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
    u8 pad0[5];
    s8 f5;
    union {
        u16 h;
        struct {
            u8 b0, b1;
        } b;
    } f6;
    u8 pad8[0x1A2];
    u16 f1AA;
    u8 pad1AC[0x3C];
    s32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    s16 f1F4;
    u8 pad1F6[0x66];
    u8 f25C;
    u8 pad25D[0x13];
    s16 f270;
    u8 pad272[0x1A];
    u32 f28C;
    u32 f290;
    u8 pad294[0x20];
    u8 f2B4;
    u8 pad2B5[1];
    s8 f2B6;
    u8 pad2B7[0xA];
    s8 f2C1;
    u8 pad2C2[1];
    s8 f2C3;
    u8 pad2C4[5];
    s8 f2C9;
    u8 pad2CA[3];
    u8 f2CD;
} Work;

typedef struct {
    u8 pad0[0x19A78];
    u16 f19A78;
    u8 pad19A7A[0x2C2];
    Work *f19D3C;
} S_800c76b0;

extern void func_80089d54(void *, s32, s32, s32);
extern void ovl26_80162678(void *);
extern void ovl26_80166a04(void *);
extern S_800c76b0 D_800c76b0;
extern Work D_800e1130;

void ovl26_801624c0(Work *arg0, s32 arg1, s32 arg2) {
    Work *pl;

    if (arg0->f2B4 != 0) {
        pl = D_800c76b0.f19D3C;
    } else {
        pl = &D_800e1130;
    }
    switch (arg0->f6.b.b0) {
    case 0:
        if (arg0->f1AA == 0x6002) {
            if (arg0->f270 == 0) {
                return;
            }
            arg0->f1AA &= 0xFFF;
        }
        arg0->f6.b.b0 = 1;
        arg0->f2C1 = 1;
        arg0->f2C3 = 3;
        arg0->f1E8 = ((arg0->f2CD * 13) << 24) + 0x3F00;
        arg0->f25C |= 2;
        D_800c76b0.f19A78 &= 0xFFBF;
        arg0->f2B6 = 1;
    case 1:
        if ((arg0->f2B4 ? (arg0->f290 & 0x3FFFFFFF) : arg0->f28C) < 10000) {
            if (pl->f1F2 >= 0) {
                arg0->f6.b.b0 = 2;
                arg0->f1F4 = 30;
                arg0->f2C1 = 3;
                arg0->f2C3 = 3;
                arg0->f25C &= 0xFD;
            }
        }
        break;
    case 2:
        if (--arg0->f1F4 == 0) {
            arg0->f5 = 1;
            arg0->f6.h = 0;
            arg0->f2C9 = 0;
        }
        break;
    }
    func_80089d54(arg0, arg1, arg2, 0x40);
    ovl26_80166a04(arg0);
    ovl26_80162678(arg0);
}
