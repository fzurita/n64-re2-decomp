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
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} VECTOR;

typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct {
    u8 pad0[4];
    union {
        s32 l;
        struct {
            u16 h;
            u16 l;
        } w;
    } f04;
    union {
        s32 l;
        struct {
            u16 h;
            u16 l;
        } w;
    } f08;
    union {
        s32 l;
        struct {
            u16 h;
            u16 l;
        } w;
    } f0C;
    s32 f10;
    s32 f14;
    s32 f18;
    u8 pad1C[4];
} CamEntry;

typedef struct {
    u8 pad0[0x24];
    CamEntry *f24;
} StageInfo;

typedef struct {
    u8 pad0[0x1827C];
    StageInfo *f1827C;
    u8 pad18280[0x17F6];
    u8 f19A76;
    u8 pad19A77[0x7B85];
    s16 f215FC;
} GlobalC76B0;

typedef struct {
    u8 pad0[0x1AA];
    u16 f1AA;
} Player59F1C;

typedef struct {
    u8 pad0[0x38];
    MATRIX f38;
} WeaponMat;

typedef struct {
    u8 pad0[2];
    s16 f02;
    s16 f04;
    u8 pad6[2];
} WpnOff;

extern u8 func_80033604(void);
extern void func_80037780(s32, s32, MATRIX *, SVECTOR *);
extern void func_80040aa8(VECTOR *, VECTOR *);
extern void func_80042824(MATRIX *, SVECTOR *, VECTOR *);

extern GlobalC76B0 D_800c76b0;
extern MATRIX D_800e9028;
extern u8 D_8010dd04[];
extern WpnOff D_8010dd18[];

void func_80059f1c(Player59F1C *arg0, WeaponMat *arg1) {
    SVECTOR base;
    MATRIX unused_m;
    SVECTOR sv;
    VECTOR v40;
    VECTOR v50;
    VECTOR v60;
    VECTOR unused_v;
    u8 type;
    s32 idx;
    CamEntry *cam;
    WpnOff *off;

    if (D_800c76b0.f19A76 >= 3) {
        return;
    }

    type = D_8010dd04[arg0->f1AA & 0xFFF];
    if (type == 0) {
        return;
    }

    cam = &D_800c76b0.f1827C->f24[D_800c76b0.f215FC];
    v50.vx = cam->f04.l - arg1->f38.t[0];
    v50.vy = cam->f08.l - arg1->f38.t[1];
    v50.vz = cam->f0C.l - arg1->f38.t[2];
    idx = type - 1;
    off = &D_8010dd18[idx];
    func_80040aa8(&v50, &v50);

    sv.vx = off->f02;
    sv.vy = off->f04;
    sv.vz = 0;
    func_80042824(&arg1->f38, &sv, &v60);
    func_80040aa8(&v60, &v60);

    if (v50.vx * v60.vx + v50.vy * v60.vy + v50.vz * v60.vz > 0x00FF069C) {
        {
            s32 dx = cam->f10 - cam->f04.l;
            s32 dz = cam->f18 - cam->f0C.l;
            v40.vx = dx;
            v40.vy = cam->f14 - cam->f08.l;
            v40.vz = dz;
        }
        func_80040aa8(&v40, &v40);

        sv.vx = cam->f04.w.l + (v40.vx >> 3) - (func_80033604() - 0x80);
        sv.vy = cam->f08.w.l + (v40.vy >> 3) - (func_80033604() - 0x80);
        sv.vz = cam->f0C.w.l + (v40.vz >> 3) - (func_80033604() - 0x80);
        func_80037780(0x070002C8, 0, &D_800e9028, &sv);

        if (idx != 0) {
            base.vx = cam->f04.w.l + (v40.vx >> 3);
            base.vy = cam->f08.w.l + (v40.vy >> 3);
            base.vz = cam->f0C.w.l + (v40.vz >> 3);

            { s32 r = (func_80033604() << 1) - 0x100; sv.vx = base.vx - r; }
            { s32 r = (func_80033604() << 1) - 0x100; sv.vy = base.vy - r; }
            { s32 r = (func_80033604() << 1) - 0x100; sv.vz = base.vz - r; }
            func_80037780(0x070002C8, 0, &D_800e9028, &sv);

            { s32 r = (func_80033604() << 1) - 0x100; sv.vx = base.vx - r; }
            { s32 r = (func_80033604() << 1) - 0x100; sv.vy = base.vy - r; }
            { s32 r = (func_80033604() << 1) - 0x100; sv.vz = base.vz - r; }
            func_80037780(0x070002C8, 0, &D_800e9028, &sv);

            { s32 r = (func_80033604() << 1) - 0x100; sv.vx = base.vx - r; }
            { s32 r = (func_80033604() << 1) - 0x100; sv.vy = base.vy - r; }
            { s32 r = (func_80033604() << 1) - 0x100; sv.vz = base.vz - r; }
            func_80037780(0x070002C8, 0, &D_800e9028, &sv);

            { s32 r = (func_80033604() << 1) - 0x100; sv.vx = base.vx - r; }
            { s32 r = (func_80033604() << 1) - 0x100; sv.vy = base.vy - r; }
            { s32 r = (func_80033604() << 1) - 0x100; sv.vz = base.vz - r; }
            func_80037780(0x070002C8, 0, &D_800e9028, &sv);

            { s32 r = (func_80033604() << 1) - 0x100; sv.vx = base.vx - r; }
            { s32 r = (func_80033604() << 1) - 0x100; sv.vy = base.vy - r; }
            { s32 r = (func_80033604() << 1) - 0x100; sv.vz = base.vz - r; }
            func_80037780(0x070002C8, 0, &D_800e9028, &sv);
        }
    }
}
