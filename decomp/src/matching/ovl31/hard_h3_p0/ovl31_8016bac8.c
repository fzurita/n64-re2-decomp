#include "common.h"

typedef struct {
    u8 pad[0x178];
} Part;

typedef struct {
    u8 pad00[0x234];
    Part *f234;
} Work;

typedef struct {
    s8 f00;
    s8 f01;
    s8 f02;
    s8 f03;
    union {
        s16 w;
        struct {
            s8 hi;
            u8 lo;
        } b;
    } f04;
    union {
        s16 w;
        struct {
            s8 hi;
            u8 lo;
        } b;
    } f06;
    s16 f08;
    s16 f0A;
    u8 pad0C[0x8];
    u8 f14;
    s8 f15;
    s8 f16;
    s8 f17;
    s8 f18;
    u8 pad19[0x3];
} Entry;

extern void func_800341f4(Part *, s16, s16, s32);
extern s32 D_800eb290;
extern Entry ovl31_D_8016c3ac[];

void ovl31_8016bac8(Work *arg0, u8 arg1) {
    Entry *e = &ovl31_D_8016c3ac[arg1];
    s16 old0 = e->f08;
    s16 old1 = e->f0A;
    Part *part = &arg0->f234[e->f14];

    if (e->f00 > e->f02) {
        e->f08 = -1;
    }
    if (e->f00 < e->f02) {
        e->f08 = 1;
    }
    if (e->f01 > e->f03) {
        e->f0A = -1;
    }
    if (e->f01 < e->f03) {
        e->f0A = 1;
    }

    if (-e->f08 == old0) {
        e->f04.w = (e->f04.w * 2) / 3;
    }
    if (-e->f0A == old1) {
        e->f06.w = (e->f06.w * 2) / 3;
    }

    if (e->f00 == e->f02) {
        s32 v = e->f04.w;
        if (v < 0) {
            v = -v;
        }
        if (v < 3) {
            e->f00 = e->f02;
            e->f08 = 0;
            e->f04.w = 0;
        }
    }
    if (e->f01 == e->f03) {
        s32 v = e->f06.w;
        if (v < 0) {
            v = -v;
        }
        if (v < 3) {
            e->f01 = e->f03;
            e->f0A = 0;
            e->f06.w = 0;
        }
    }

    if (e->f00 == e->f02 && (e->f00 >= e->f15 || e->f00 <= e->f16)) {
        e->f04.w = 0;
        e->f08 = 0;
    }
    if (e->f01 == e->f03 && (e->f01 >= e->f17 || e->f01 <= e->f18)) {
        e->f06.w = 0;
        e->f0A = 0;
    }

    {
        s8 tmp0 = e->f00;
        old0 = tmp0;
        old1 = e->f01;
        e->f04.w += e->f08;
        e->f00 = tmp0 + e->f04.b.lo;
        e->f06.w += e->f0A;
        e->f01 += e->f06.b.lo;
    }

    if (e->f00 > e->f15) {
        e->f00 = e->f15;
    }
    if (e->f00 < e->f16) {
        e->f00 = e->f16;
    }
    if (e->f01 > e->f17) {
        e->f01 = e->f17;
    }
    if (e->f01 < e->f18) {
        e->f01 = e->f18;
    }

    { s16 d0 = e->f00 - old0; s16 d1 = e->f01 - old1; func_800341f4(part, d1, d0, D_800eb290); }
}
