typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    s32 w[8];
} Mat32;

typedef struct {
    s16 m[3][3];
} Mat3x3;

typedef struct {
    s32 f00;
    s32 f04;
    s16 m[3][3];
    s16 f1A;
    s32 f1C;
    s32 f20;
    s32 f24;
    s16 f28;
    s16 f2A;
    s16 f2C;
    u8 pad2E[0xA];
    Mat32 f38;
    s32 f58;
    s16 f5C;
    s16 f5E;
    s32 f60;
    s32 f64;
    u8 pad68[0xC4];
    s32 f12C;
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0x3C];
} Part; /* size 0x178 = 376 */

typedef struct {
    u8 pad00[0x14];
    s32 f14;
    u8 pad18[0x58];
    Mat32 *f70;
    u8 pad74[0x12F];
    u8 f1A3;
    u8 *f1A4;
    u8 pad1A8[0x10];
    Mat32 f1B8;
    s32 f1D8;
    s16 f1DC;
    u8 pad1DE[0x56];
    Part *f234;
} Obj;

extern Mat32 D_800e9028;
extern Mat3x3 D_800e9048;

void func_80089230(Obj *arg0) {
    u8 stack_pad[272];
    s32 cnt;
    Part *p;
    s16 *tbl;
    s32 k;
    s32 i, j;

    (void)&stack_pad;
    k = 0;
    cnt = arg0->f1A3;
    p = arg0->f234;
    tbl = (s16 *)(arg0->f1A4 + 8);
    p->f64 = (s32)&arg0->f14;
    p->f12C = (s32)arg0;
    arg0->f1D8 = 0;
    arg0->f1DC = 0;
    arg0->f1B8 = D_800e9028;
    arg0->f70 = &arg0->f1B8;

    while (--cnt != -1) {
        s16 *dst;
        s16 *src;
        p->f38 = D_800e9028;
        dst = &p->m[0][0];
        i = 2;
        src = &D_800e9048.m[0][0];
        do {
            s16 *d = dst;
            s16 *s;
            j = 2;
            s = src;
            do {
                *d++ = *s++;
            } while (--j != -1);
            dst += 3;
            src += 3;
        } while (--i != -1);
        p->f60 = 0x00808080;
        p->f04 = 0;
        p->f58 = 0;
        p->f5C = 0;
        p->f00 = 1;
        *(s16 *)((u8 *)p + 0x4C) = 0;
        p->f130 = 0;
        p->f132 = 0;
        p->f134 = 0;
        p->f136 = 0;
        p->f138 = 0;
        p->f13A = 0;
        p->f28 = p->f1C = tbl[k ^ 1];
        p->f2A = p->f20 = tbl[(k + 1) ^ 1];
        p->f2C = p->f24 = tbl[(k + 2) ^ 1];
        k += 3;
        p++;
    }
}
