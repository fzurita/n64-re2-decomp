typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    s8 f00;
    s8 f01;
    s8 f02;
    s8 f03;
    s16 f04;
    s16 f06;
    s16 f08;
    s16 f0A;
    u8 pad0C[8];
    u8 f14;
    s8 f15;
    s8 f16;
    s8 f17;
    s8 f18;
    u8 pad19[3];
} Item32;

typedef struct {
    u8 pad0[0x178];
} Part32;

typedef struct {
    u8 pad0[0x234];
    Part32 *parts;
} Work32;

extern void func_800341f4(Part32 *, s16, s16, s32);
extern s32 D_800eb290;
extern Item32 ovl32_D_80166f54[];

static inline s32 my_abs(s32 x) {
    return x < 0 ? -x : x;
}

void ovl32_801669b4(Work32 *arg0, u8 arg1) {
    Item32 *p = &ovl32_D_80166f54[arg1];
    s16 old08 = p->f08;
    s16 old0A = p->f0A;
    Part32 *part = &arg0->parts[p->f14];
    s16 dx;
    s16 dy;

    if (p->f00 > p->f02) {
        p->f08 = -1;
    }
    if (p->f00 < p->f02) {
        p->f08 = 1;
    }
    if (p->f01 > p->f03) {
        p->f0A = -1;
    }
    if (p->f01 < p->f03) {
        p->f0A = 1;
    }
    if (-p->f08 == old08) {
        p->f04 = (p->f04 * 2) / 3;
    }
    if (-p->f0A == old0A) {
        p->f06 = (p->f06 * 2) / 3;
    }
    if (p->f00 == p->f02) {
        if (my_abs(p->f04) < 3) {
            p->f00 = p->f02;
            p->f08 = 0;
            p->f04 = 0;
        }
    }
    if (p->f01 == p->f03) {
        if (my_abs(p->f06) < 3) {
            p->f01 = p->f03;
            p->f0A = 0;
            p->f06 = 0;
        }
    }
    { u8 t = p->f00; old08 = (s8)t; old0A = p->f01; p->f04 += p->f08; p->f06 += p->f0A; p->f00 = t + p->f04; }
    p->f01 += p->f06;
    if (p->f00 > p->f15) {
        p->f00 = p->f15;
    }
    if (p->f00 < p->f16) {
        p->f00 = p->f16;
    }
    if (p->f01 > p->f17) {
        p->f01 = p->f17;
    }
    if (p->f01 < p->f18) {
        p->f01 = p->f18;
    }
    dx = p->f00 - old08;
    dy = p->f01 - old0A;
    func_800341f4(part, dy, dx, D_800eb290);
}
