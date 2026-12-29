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
    u8 pad01[0x0F];
    u8 f10;
    u8 pad11;
    u8 f12;
    u8 f13;
    u8 pad14[0x0A];
    s16 f1E;
    s16 f20;
} Sub;

typedef struct {
    u8 pad00[5];
    u8 f05;
    u8 pad06[0x22];
    s32 f28;
    s32 pad2C;
    s32 f30;
    u8 pad34[0x1AC];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    union {
        u32 w;
        u8 b[4];
    } f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0xBE];
    Sub sub;
    u8 f2D6;
    u8 f2D7;
} Work;

typedef struct {
    u8 pad00[0x19D3C];
    Work *f19D3C;
} GState;

extern void func_80032dbc(Work *, s32, s32, s32);
extern void func_80089d54(Work *, s32, s32, s32);
extern void ovl35_80164544(Work *);
extern GState D_800c76b0;
extern Work D_800e1130;

void ovl35_801647ac(Work *arg0, s32 arg1, s32 arg2) {
    Work *target;
    Sub *s;

    if (arg0->sub.f00 != 0) {
        target = D_800c76b0.f19D3C;
    } else {
        target = &D_800e1130;
    }
    s = &arg0->sub;
    arg0->f1E0 = 0;
    arg0->f1E2 = s->f1E;
    arg0->f1E4 = s->f20;
    if (arg0->f1E2 < 0) {
        arg0->f1E2 = 40;
    }
    arg0->f1F4 = 40;
    func_80032dbc(arg0, target->f28, target->f30, -0x100);
    s->f13 = 0;
    s->f12 = 0;
    s->f10 = 0;
    ovl35_80164544(arg0);
    arg0->f2D6 = arg0->f05;
    if (arg0->f1E8.b[0] != 4) {
        arg0->f1E8.w = 0x04000F00;
    }
    func_80089d54(arg0, arg1, arg2, 0x100);
    arg0->f2D7 = 0;
}
