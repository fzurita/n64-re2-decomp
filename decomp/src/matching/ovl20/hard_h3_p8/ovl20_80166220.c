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
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct {
    u32 f00;
    u32 f04;
    u8 pad08[0x16];
    s16 f1E;
    u8 pad20[2];
    s16 f22;
    u8 pad24[2];
    s16 f26;
    u8 pad28[0x10];
    MATRIX f38;
    u8 pad58[8];
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } f60;
    u8 pad64[0xAD];
    s8 f111;
    s8 f112;
    u8 pad113[9];
    s16 f11C;
    s16 f11E;
    u8 pad120[4];
    s16 f124;
    s16 f126;
    s16 f128;
    u8 pad12A[6];
    u8 f130;
    u8 pad131[0x47];
} Part;

typedef struct {
    u8 pad00[0x66];
    s16 f66;
    u8 pad68[0x19F];
    s8 f207;
    u8 pad208[0x2C];
    Part *f234;
    u8 pad238[0x26];
    s16 f25E;
    u8 pad260[0x5A];
    u16 f2BA;
} Work;

extern u32 func_80033604(void);
extern void func_80037780(s32, s16, MATRIX *, SVECTOR *);
extern void func_8004a5b4(void *, s32);

void ovl20_80166220(Work *arg0, Part *arg1) {
    SVECTOR sv;
    s32 i;
    Part *p;

    if (arg0->f2BA & 1) {
        arg1->f00 |= 0x40;
        arg0->f2BA = (arg0->f2BA | 2) & 0xFFFE;
        arg1->f130 = 0;
    }

    if (arg0->f2BA & 2) {
        s32 *pos = arg1->f38.t;
        p = &arg0->f234[1];
        switch (arg1->f130) {
        case 0:
            arg1->f130 = 1;
            arg1->f11C = 0x64;
            arg1->f112 = 4;
            arg1->f111 = 0;
            sv.vx = arg1->f1E - ((func_80033604() & 0x7F) - 0x40);
            sv.vy = arg1->f22 - ((func_80033604() & 0x7F) - 0x40);
            sv.vz = arg1->f26 - ((func_80033604() & 0x7F) - 0x40);
            func_80037780(0x91F40, arg0->f66 - 0x400, &p->f38, &sv);
        case 1:
            if (++arg1->f111 < 0x5A && !(arg1->f111 & 3)) {
                sv.vx = arg1->f1E - ((func_80033604() & 0x7F) - 0x40);
                sv.vy = arg1->f22 - ((func_80033604() & 0x7F) - 0x40);
                sv.vz = arg1->f26 - ((func_80033604() & 0x7F) - 0x40);
                func_80037780((((func_80033604() & 0xFF) * 8) + 0x1000) | 0x80000, arg0->f66 - 0x400, &p->f38, &sv);
                sv.vx = 0x40 - (func_80033604() & 0x7F);
                sv.vy = 0x40 - (func_80033604() & 0x7F);
                sv.vz = 0x40 - (func_80033604() & 0x7F);
                func_80037780((((func_80033604() & 0xFF) * 8) + 0x1000) | 0x80000, 0, &arg1->f38, &sv);
            }
            pos[1] += (arg1->f11C += 0x1E);
            if (arg0->f25E - 0xC8 < pos[1]) {
                pos[1] = arg0->f25E - 0xC8;
                arg1->f112--;
                arg1->f11C *= -1;
                arg1->f11C >>= 1;
                sv.vx = 0x40 - (func_80033604() & 0x7F);
                sv.vy = 0x40 - (func_80033604() & 0x7F);
                sv.vz = 0x40 - (func_80033604() & 0x7F);
                func_80037780(((func_80033604() & 0xFF) * 8) | 0x81000, 0, &arg1->f38, &sv);
                if (arg1->f112 == 0) {
                    arg1->f130 = 2;
                }
            }
            break;
        case 2:
            arg1->f130 = 3;
            for (i = 4; i != 0; i--) {
                p = &arg1[i] - 1;
                p->f00 |= 0x2000;
                p->f124 = 0x1000;
                p->f126 = 0x1000;
                p->f128 = 0x1000;
            }
            arg1->f11C = 0;
        case 3:
            arg1->f11C++;
            pos[1] += 2;
            for (i = 4; i != 0; i--) {
                p = &arg1[i] - 1;
                p->f00 |= 0x2000;
                p->f124 += 0x14;
                p->f126 -= 0x28;
                p->f128 += 0x14;
                p->f60.w += 0xFFFEFFFF;
            }
            if (!(arg1->f11C & 1)) {
                sv.vx = 0x80 - (func_80033604() & 0xFF);
                sv.vy = 0x80 - (func_80033604() & 0xFF);
                sv.vz = 0x80 - (func_80033604() & 0xFF);
                func_80037780((((func_80033604() & 0xFF) * 4) + 0x448) | 0x80000, 0, &arg1[(func_80033604() & 1) + 1].f38, &sv);
            }
            if (arg1->f126 < 0x28) {
                arg1->f130 = 4;
            }
            break;
        case 4:
            for (i = 4; i != 0; i--) {
                p = &arg1[i] - 1;
                func_8004a5b4(&p->f04, 1);
                p->f04 |= 2;
                p->f60.w -= 0x2000;
            }
            arg1->f130 = 5;
        case 5:
            if (arg1->f60.b.b3 != 0) {
                for (i = 4; i != 0; i--) {
                    p = &arg1[i] - 1;
                    p->f60.w += 0xFFFEFFFF;
                }
            }
            if (arg1->f60.w & 0xFF00) {
                for (i = 4; i != 0; i--) {
                    p = &arg1[i] - 1;
                    p->f60.w -= 0x100;
                }
            } else {
                arg1->f130 = 6;
            }
            break;
        case 6:
            for (i = 4; i != 0; i--) {
                p = &arg1[i] - 1;
                p->f04 &= ~2;
                p->f00 &= ~0x2000;
                p->f00 |= 0x400;
                p->f00 &= ~0x40;
                p->f00 &= ~0x200;
                if (i != 1) {
                    p->f00 |= 0x800;
                }
                p->f60.w = 0x508050;
                p->f124 = 0x1000;
                p->f126 = 0;
                p->f128 = 0x1000;
            }
            arg1->f130 = 7;
            arg1->f11C = 0;
        case 7:
            if (arg1->f11C == 0xFF) {
                arg1->f130 = 8;
                arg1->f112 = 4;
                arg1->f11C = 0;
                arg1->f111 = 1;
                arg1->f11E = 0;
            }
            break;
        case 8:
            if (!(++arg1->f11C & 3)) {
                sv.vx = 0x80 - (func_80033604() & 0xFF);
                sv.vy = 0x80 - (func_80033604() & 0xFF);
                sv.vz = 0x80 - (func_80033604() & 0xFF);
                func_80037780((((func_80033604() & 0xFF) * 8) + 0xC18) | 0x80000, arg0->f66 - 0x400, &arg1->f38, &sv);
                sv.vx = 0x80 - (func_80033604() & 0xFF);
                sv.vy = 0x80 - (func_80033604() & 0xFF);
                sv.vz = 0x80 - (func_80033604() & 0xFF);
                func_80037780((((func_80033604() & 0xFF) * 8) + 0x830) | 0x110000, arg0->f66 - 0x400, &arg1->f38, &sv);
            }
            if (arg1->f11C >= 0x3D && arg1->f60.b.b3 != 0x80) {
                p = arg1;
                for (i = 4; i != 0; i--) {
                    p->f60.w += 0x80008;
                    p++;
                }
            }
            p = &arg1[arg1->f112] - 1;
            p->f126 += 0xF0 + (arg1->f111 * 0x78);
            arg1->f111 *= -1;
            if (p->f126 >= 0x1001) {
                p->f126 = 0x1000;
                p->f00 &= ~0x400;
                p[1].f00 &= ~0x800;
                arg1->f112--;
                arg0->f207 = 0;
                if (arg1->f112 == 0) {
                    arg1->f130 = 9;
                }
            }
            break;
        case 9:
            break;
        }
    }
}
