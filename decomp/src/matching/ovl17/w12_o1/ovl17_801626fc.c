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
    s32 f00;
    s16 f04;
    s16 f06;
} Entry8;

typedef struct {
    Entry8 e[2];
} Table16;

typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x5E];
    s16 f66;
    u8 pad68[0x180];
    s32 f1E8;
    u8 pad1EC[0xA];
    s16 f1F6;
} Work;

extern s32 func_80033604(void);
extern void func_80089d54(Work *, s32, s32, s32);
extern s16 ovl17_80166b04(Work *, s16);
extern void ovl17_80167938(Work *);
extern Table16 ovl17_D_80167c00;

void ovl17_801626fc(Work *arg0, s32 arg1, s32 arg2) {
    Table16 tbl = ovl17_D_80167c00;
    s16 d;

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8 = (tbl.e[arg0->f04.b.b1 - 5].f00 << 24) + 0x300;
        arg0->f04.b.b2 = 1;
        arg0->f1F6 = (func_80033604() & 0x1F) + 0x3C;
    case 1:
        d = ovl17_80166b04(arg0, tbl.e[arg0->f04.b.b1 - 5].f06);
        arg0->f66 += d;
        arg0->f1F6--;
        if (arg0->f1F6 == -1 || d == 0) {
            arg0->f04.b.b2 = 2;
        }
        func_80089d54(arg0, arg1, arg2, 0x400);
        ovl17_80167938(arg0);
        break;
    case 2:
        arg0->f04.w = 0x01000000;
        break;
    }
}
