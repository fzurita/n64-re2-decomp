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
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1AAA];
        s16 f1AAA;
        u8 pad1AAC[6];
        s16 f1AB2;
    } s18000;
} GameState;

typedef struct {
    u8 pad00[0x2A];
    s16 f2A;
    u8 pad2C[6];
    s16 f32;
    u8 pad34[0x234 - 0x34];
    u8 *f234;
    u8 pad238[0x26E - 0x238];
    u8 f26E;
    u8 pad26F[0x2C5 - 0x26F];
    u8 f2C5;
    s8 f2C6;
    u8 pad2C7;
    u16 f2C8;
} Enemy;

extern s32 func_80032d14(s16, s16, s16, s16);
extern u32 func_80033604(void);
extern void func_80037780(s32, s32, void *, void *);
extern void func_80040e58(SVECTOR *, MATRIX *);
extern void func_8004276c(MATRIX *, SVECTOR *, SVECTOR *);

extern GameState D_800c76b0;
extern s32 D_800e9028;

void ovl29_80167c0c(Enemy *arg0) {
    SVECTOR sv1;
    SVECTOR sv2;
    SVECTOR sv3;
    MATRIX mat;
    u16 ang;

    switch (arg0->f2C5) {
    case 0:
        break;
    case 1:
        arg0->f2C5 = 2;
        arg0->f2C6 = 0;
        arg0->f2C8 = func_80032d14(arg0->f2A, arg0->f32, D_800c76b0.s18000.f1AAA, D_800c76b0.s18000.f1AB2);
        /* fallthrough */
    case 2:
        sv1.vx = 0;
        ang = arg0->f2C8;
        sv1.vy = ang;
        sv1.vz = 0;
        func_80040e58(&sv1, &mat);

        sv1.vx = -(arg0->f2C6 * 100);
        sv1.vy = 200;
        func_8004276c(&mat, &sv1, &sv2);

        sv1.vx = -100;
        sv1.vy = -500;
        sv1.vz = 0;
        if ((arg0->f26E % 3) == 0) {
            sv1.vy = 500;
        }
        func_8004276c(&mat, &sv1, &sv3);

        {
            u8 *p = arg0->f234;
            sv1.vx = arg0->f2A + sv2.vx;
            sv1.vy = *(s16 *)(p + 0x342) + sv2.vy;
            sv1.vz = arg0->f32 + sv2.vz;
        }
        func_80037780(((0x65C - (arg0->f2C6 * 0x24)) - (func_80033604() & 0xFF)) | 0x10000, (s16)ang, &D_800e9028, &sv1);

        arg0->f2C6++;
        sv1.vx = (arg0->f2A + sv2.vx + sv3.vx) - ((func_80033604() & 0xFF) - 0x80);
        sv1.vz = (arg0->f32 + sv2.vz + sv3.vz) - ((func_80033604() & 0xFF) - 0x80);
        func_80037780(((1 - (func_80033604() & 1)) << 16) | ((0x65C - (arg0->f2C6 * 0x24)) - (func_80033604() & 0xFF)), (s16)ang, &D_800e9028, &sv1);

        if (arg0->f2C6 == 1) {
            func_80037780(0x217D0, (s16)(ang + 0x800), &D_800e9028, &sv1);
            func_80037780(0x20C18, (s16)(ang + 0x800), &D_800e9028, &sv1);
        }

        arg0->f2C6++;
        sv1.vx = arg0->f2A + sv2.vx + ((u16)sv3.vx << 1);
        sv1.vz = arg0->f32 + sv2.vz + ((u16)sv3.vz << 1);
        func_80037780(((0x65C - (arg0->f2C6 * 0x24)) - (func_80033604() & 0xFF)) | 0x10000, (s16)ang, &D_800e9028, &sv1);

        arg0->f2C6++;
        sv1.vx = (arg0->f2A + sv2.vx + sv3.vx * 3) - ((func_80033604() & 0xFF) - 0x80);
        sv1.vz = (arg0->f32 + sv2.vz + sv3.vz * 3) - ((func_80033604() & 0xFF) - 0x80);
        func_80037780(((1 - (func_80033604() & 1)) << 16) | ((0x65C - (arg0->f2C6 * 0x24)) - (func_80033604() & 0xFF)), (s16)ang, &D_800e9028, &sv1);

        arg0->f2C6++;
        sv1.vx = arg0->f2A + sv2.vx + ((u16)sv3.vx << 2);
        sv1.vz = arg0->f32 + sv2.vz + ((u16)sv3.vz << 2);
        func_80037780(((0x65C - (arg0->f2C6 * 0x24)) - (func_80033604() & 0xFF)) | 0x10000, (s16)ang, &D_800e9028, &sv1);

        arg0->f2C6++;
        sv1.vx = (arg0->f2A + sv2.vx + sv3.vx * 5) - ((func_80033604() & 0xFF) - 0x80);
        sv1.vz = (arg0->f32 + sv2.vz + sv3.vz * 5) - ((func_80033604() & 0xFF) - 0x80);
        func_80037780(((1 - (func_80033604() & 1)) << 16) | ((0x65C - (arg0->f2C6 * 0x24)) - (func_80033604() & 0xFF)), (s16)ang, &D_800e9028, &sv1);

        arg0->f2C6++;
        sv1.vx = arg0->f2A + sv2.vx + sv3.vx * 6;
        sv1.vz = arg0->f32 + sv2.vz + sv3.vz * 6;
        func_80037780(((0x65C - (arg0->f2C6 * 0x24)) - (func_80033604() & 0xFF)) | 0x10000, (s16)ang, &D_800e9028, &sv1);

        arg0->f2C6++;
        sv1.vx = (arg0->f2A + sv2.vx + sv3.vx * 7) - ((func_80033604() & 0xFF) - 0x80);
        sv1.vz = (arg0->f32 + sv2.vz + sv3.vz * 7) - ((func_80033604() & 0xFF) - 0x80);
        func_80037780(((1 - (func_80033604() & 1)) << 16) | ((0x65C - (arg0->f2C6 * 0x1E)) - (func_80033604() & 0xFF)), (s16)ang, &D_800e9028, &sv1);

        if (arg0->f2C6++ >= 17) {
            arg0->f2C5 = 0;
        }
        break;
    }
}
