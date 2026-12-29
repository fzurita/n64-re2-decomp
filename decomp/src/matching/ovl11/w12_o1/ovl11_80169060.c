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
    s16 pad;
} SVECTOR;

typedef struct {
    u8 pad00[0x38];
    s32 f38;
} Part38;

typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x1A2];
    u16 f1AA;
    u8 pad1AC[0x3C];
    s32 f1E8;
    u8 pad1EC[0x48];
    Part38 *f234;
    u8 pad238[0x7E];
    u16 f2B6;
    u8 pad2B8[0x1D];
    u8 f2D5;
    u8 f2D6;
} Work;

extern u32 func_80033604(void);
extern void func_80037780(s32, s32, void *, SVECTOR *);
extern void func_80077d18(s32, Work *);
extern s32 func_80089d54(Work *, s32, s32, s32);
extern void ovl11_80167910(Work *);
extern void ovl11_80167abc(Work *);
extern void ovl11_80167c88(Work *);

void ovl11_80169060(Work *arg0, s32 arg1, s32 arg2) {
    s16 tbl[2] = { -0x1C2, 0xFA };
    SVECTOR sv;

    switch (arg0->f04.b.b2) {
    case 0:
        {
            Part38 *p;
            arg0->f1E8 = ((func_80033604() & 7) << 16) + 0x06000300;
            p = arg0->f234;
            arg0->f04.b.b2 = 1;
            sv.vx = 0;
            sv.vy = 0;
            sv.vz = 0;
            func_80037780(0x1770, 0, &p->f38, &sv);
        }
        if (arg0->f2D5 == 0) {
            func_80077d18(0xC, arg0);
            arg0->f2D5 = 0x96;
        }
        if (arg0->f04.b.b1 == 0xA && !(arg0->f1AA & 0x80)) {
            ovl11_80167910(arg0);
            arg0->f2B6 |= 0x800;
        }
        if (arg0->f04.b.b1 == 0xB) {
            ovl11_80167abc(arg0);
        }
        if (arg0->f04.b.b1 == 0xE) {
            ovl11_80167c88(arg0);
        }
        if (arg0->f04.b.b1 == 0x10) {
            if (!(arg0->f1AA & 0x80) && arg0->f2D6 >= 9) {
                ovl11_80167910(arg0);
                arg0->f2B6 |= 0x800;
            }
            arg0->f2D6++;
        }
    case 1:
        arg0->f04.b.b2 += func_80089d54(arg0, arg1, arg2, 0x400);
        break;
    case 2:
        arg0->f1AA = 1;
        arg0->f04.w = 0x01000000;
        break;
    }
}
