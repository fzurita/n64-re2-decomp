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
    u8 f38[0x16];
    u16 f4E;
    u16 pad50;
    u16 f52;
    u16 pad54;
    u16 f56;
    u8 pad58[0x120];
} Part;

typedef struct {
    u8 pad00[0x2A];
    s16 x;
    u8 pad2C[6];
    s16 z;
    u8 pad34[0x200];
    Part *parts;
} Work;

typedef struct {
    u8 a;
    u8 b;
    u16 c;
    u16 d;
} Entry6;

extern s32 func_80032d14(s32, s32, s32, s32);
extern void func_80037780(s32, s32, void *, SVECTOR *);
extern Work D_800e1130;
extern s32 D_800e9028;
extern Entry6 ovl30_D_80167ff4[];

void ovl30_8016747c(Work *arg0, u8 arg1, u8 arg2, SVECTOR *arg3) {
    SVECTOR sv;
    Entry6 *e;
    s32 ang;
    Part *p;
    u8 f0;
    s32 id;

    e = &ovl30_D_80167ff4[arg2];
    ang = (s16)func_80032d14(arg0->x, arg0->z, D_800e1130.x, D_800e1130.z);
    p = &arg0->parts[arg1];
    f0 = e->a;
    id = f0 & 0x7F;
    if (!(f0 & 0x80)) {
        sv.vx = p->f4E + arg3->vx;
        sv.vy = p->f52 + arg3->vy;
        sv.vz = p->f56 + arg3->vz;
        func_80037780((id << 24) | ((e->b + e->c) << 16) | e->d, ang, &D_800e9028, &sv);
    } else {
        func_80037780((id << 24) | ((e->b + e->c) << 16) | e->d, ang, p->f38, arg3);
    }
}
