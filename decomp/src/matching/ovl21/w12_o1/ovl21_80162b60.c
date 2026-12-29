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
    u16 f00;
    s16 f02;
    s16 f04;
    s16 f06;
    u16 f08;
    u16 f0A;
    u16 f0C;
} Entry14;

typedef struct {
    u8 pad00[0x38];
    u8 f38[0x140];
} Part178;

typedef struct {
    u32 f00;
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x30];
    u16 f64;
    u16 f66;
    u16 f68;
    u8 pad6A[6];
    void *f70;
    u8 pad74[0x180];
    s16 f1F4;
    u8 pad1F6[0xCC];
    u8 f2C2;
} Work;

typedef struct {
    u8 pad00[0x1825E];
    u16 f1825E;
    u8 pad18260[0x19A84 - 0x18260];
    s8 f19A84;
    s8 f19A85;
    u8 pad19A86[0x19CB4 - 0x19A86];
    Part178 *f19CB4;
} GState;

extern u32 func_80033604(void);
extern void func_80036b84(Work *, s32, s32, s32);
extern void func_80077d18(s32, Work *);
extern GState D_800c76b0;
extern u16 D_800e1136;
extern s32 D_8010c274;
extern Entry14 ovl21_D_8016393c[];
extern u32 ovl21_D_80163b04[1];
extern s32 ovl21_D_80163b08;
extern s32 ovl21_D_80163b0c;

void ovl21_80162b60(Work *arg0) {
    Part178 *base = D_800c76b0.f19CB4;
    Entry14 *p = &ovl21_D_8016393c[arg0->f2C2];

    switch (arg0->f04.b.b2) {
    case 0:
        func_80077d18(3, arg0);
        arg0->f00 |= 0x03000000;
        arg0->f64 = p->f08;
        arg0->f66 = p->f0A;
        arg0->f68 = p->f0C;
        arg0->f70 = base[p->f00].f38;
        arg0->f1F4 = ((u8)func_80033604() >> 4) + 0x5A;
        arg0->f04.b.b2++;
    case 1:
        arg0->f28 = p->f02;
        arg0->f2C = p->f04;
        arg0->f30 = p->f06;
        func_80036b84(arg0, 2, 0, 0);
        if (D_800c76b0.f1825E != 0 || D_8010c274 != 0) {
            arg0->f1F4 -= 8;
        } else {
            arg0->f1F4--;
        }
        if (arg0->f1F4 < 0 && ovl21_D_80163b08 == 0) {
            arg0->f04.w = 0x01040000;
            if (--ovl21_D_80163b04[0] == 0) {
                D_800c76b0.f19A84 = 1;
                D_800c76b0.f19A85 = 0;
                D_800e1136 = 0;
            }
        }
        break;
    }
    if (ovl21_D_80163b04[0] >= 3U) {
        ovl21_D_80163b0c++;
    }
}
