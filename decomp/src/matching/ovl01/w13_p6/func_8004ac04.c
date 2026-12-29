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
    u8 pad0[0x3C];
    u8 *f3C;
} StagePtr;

typedef struct {
    u8 pad0[0x1827C];
    StagePtr *f1827C;
    u8 pad18280[0x17BC];
    u32 f19A3C;
    u8 pad19A40[0x1C];
    u32 f19A5C;
    u32 f19A60;
} GlobalC76B0;

typedef struct {
    u8 pad0[0xD00C];
    u8 fD00C;
    u8 fD00D;
    u8 fD00E;
    u8 padD00F[5];
    u8 *fD014;
    u8 padD018[0xC];
    u16 fD024;
    u16 fD026;
    u16 fD028;
    u8 padD02A[2];
    u32 fD02C;
    s32 fD030;
} GlobalFE288;

extern s16 func_800844cc(s16);

extern GlobalC76B0 D_800c76b0;
extern u8 D_800f9fc8[];
extern u16 D_800fa364[];
extern u8 D_800fa394[];
extern u16 D_800fa66c[];
extern u8 D_800fb530[];
extern u16 D_800fc818[];
extern u8 D_800fc900[];
extern u16 D_800fdfa0[];
extern GlobalFE288 D_800fe288;

s32 func_8004ac04(u32 arg0, u16 arg1, s32 arg2, s32 arg3) {
    GlobalFE288 *fe = &D_800fe288;
    GlobalC76B0 *g = &D_800c76b0;

    if (fe->fD00C & 0x80) {
        return -1;
    }

    fe->fD030 = arg3;
    fe->fD00C = 0x80;
    fe->fD00D = 0;
    fe->fD028 = 3;
    g->f19A5C |= 0x40;
    fe->fD02C = g->f19A60;

    switch (arg1 & 0x300) {
    case 0x100:
        fe->fD024 = 0x22;
        fe->fD026 = 0xB9;
        fe->fD00E = 0x80;
        fe->fD028 = 0x2003;
        if (g->f19A3C & 0x40) {
            fe->fD028 = 0x6003;
            fe->fD014 = D_800f9fc8 + D_800fa364[arg2];
        } else {
            fe->fD014 = D_800fa394 + D_800fa66c[arg2];
        }
        break;
    case 0x200:
        fe->fD024 = 0x22;
        fe->fD026 = 0xBA;
        fe->fD00E = 0x80;
        fe->fD028 = 0x403;
        if (g->f19A3C & 0x40) {
            fe->fD028 = 0x4403;
            fe->fD014 = D_800fc900 + D_800fdfa0[arg2];
        } else {
            fe->fD014 = D_800fb530 + D_800fc818[arg2];
        }
        break;
    case 0x300:
        fe->fD024 = 0x22;
        fe->fD026 = 0xB9;
        fe->fD028 = 0x803;
        fe->fD00E = 0x80;
        if (arg1 & 1) {
            fe->fD028 = 0x4803;
        }
        if (g->f19A3C & 0x40) {
            fe->fD028 |= 0x4000;
            fe->fD014 = g->f1827C->f3C;
        } else {
            fe->fD014 = g->f1827C->f3C;
        }
        goto do_sub;
    default:
        fe->fD026 = arg0 >> 16;
        fe->fD00E = (arg1 & 0x8000) >> 8;
        fe->fD024 = arg0;
        fe->fD028 = arg1;
        switch (arg1 & 0xC00) {
        case 0:
            if (D_800c76b0.f19A3C & 0x40) {
                fe->fD028 = arg1 | 0x4000;
                fe->fD014 = D_800f9fc8 + D_800fa364[arg2];
            } else {
                fe->fD014 = D_800fa394 + D_800fa66c[arg2];
            }
            break;
        case 0x400:
            if (D_800c76b0.f19A3C & 0x40) {
                fe->fD028 = arg1 | 0x4000;
                fe->fD014 = D_800fc900 + D_800fdfa0[arg2];
            } else {
                fe->fD014 = D_800fb530 + D_800fc818[arg2];
            }
            break;
        case 0x800:
            if (D_800c76b0.f19A3C & 0x40) {
                fe->fD028 = arg1 | 0x4000;
            }
            do {
                fe->fD014 = g->f1827C->f3C;
            } while (0);
do_sub:
            {
                u32 off = (u32)arg2 * 2;
                u32 base = (u32)fe->fD014;
                fe->fD014 += func_800844cc(*(s16 *)(base + off));
            }
            break;
        case 0xC00:
            fe->fD014 = (u8 *)arg2;
            break;
        }
        break;
    }

    return 0;
}
