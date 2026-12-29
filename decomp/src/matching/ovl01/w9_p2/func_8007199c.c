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
    u8 a;
    u8 b;
} Pair2;

typedef struct {
    u8 pad0[4];
    u32 f4;
    u8 f8;
    u8 pad9[0x257];
    u16 f260;
    u16 f262;
    u8 pad264[3];
    u8 f267;
    u16 f268;
    u8 pad26A[6];
    s16 f270;
    s16 f272;
    u16 f274;
    u16 f276;
} Sub_154;

typedef struct {
    u8 pad0[2];
    u8 f2;
    u8 f3;
    u16 f4;
    u16 f6;
} Cmd8;

typedef struct {
    u8 pad0[0x1C];
    Cmd8 *f1C;
    u8 pad20[0x134];
    Sub_154 *f154;
} Arg_7199c;

extern Pair2 D_80115130[];
extern Pair2 D_80115170[];
extern Pair2 D_801151b0[];
extern Pair2 D_801151f0[];
extern Pair2 D_80115230[];

s32 func_8007199c(Arg_7199c *arg0) {
    Sub_154 *a2 = arg0->f154;
    Cmd8 *t0 = arg0->f1C;
    u32 a3 = a2->f8;
    u32 a1 = t0->f2;
    u8 b3;

    if (!(a2->f268 & 4) || ((u8 *)a2)[5] != a1) {
        a2->f4 = (a1 << 16) | 0x04000000;
    }
    if (a3 < 16) {
        switch (a1) {
        case 4:
        case 18:
            a2->f270 = D_80115130[a3 + 16].b;
            break;
        case 5:
            a2->f270 = D_80115230[a3 + 16].b;
            break;
        case 7:
            a2->f270 = D_80115170[a3 + 16].b;
            break;
        case 8:
            a2->f270 = D_801151f0[a3 + 16].b;
            break;
        case 9:
            a2->f270 = D_801151b0[a3 + 16].b;
            break;
        }
    } else {
        switch (a1) {
        case 4:
        case 18:
            a2->f270 = D_80115130[a3 - 64].b;
            break;
        case 5:
            a2->f270 = D_80115230[a3 - 64].b;
            break;
        case 7:
            a2->f270 = D_80115170[a3 - 64].b;
            break;
        case 8:
            a2->f270 = D_801151f0[a3 - 64].b;
            break;
        case 9:
            a2->f270 = D_801151b0[a3 - 64].b;
            break;
        }
    }
    b3 = t0->f3;
    a2->f268 = 0;
    a2->f272 = 0;
    a2->f267 = b3;
    a2->f260 = t0->f4;
    a2->f262 = t0->f6;
    a2->f274 = a2->f260;
    a2->f276 = a2->f262;
    arg0->f1C = t0 + 1;
    return 1;
}
