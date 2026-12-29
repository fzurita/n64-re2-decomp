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
    u8 pad00[0x18270];
    s32 f18270;
} GState;

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    s32 f00;
    u8 pad04[0x18];
    u8 f1C[0x1C];
    u8 f38[0x20];
    u8 f58[4];
    u16 f5C;
    u8 pad5E[0x11A];
} Part;

typedef struct {
    u8 pad00[0x234];
    Part *f234;
} Work;

typedef struct {
    u16 f00;
    s16 f02;
    u16 f04;
    u16 f06;
    u16 f08;
    s16 f0A;
    s16 f0C;
    s16 f0E;
    s16 f10;
    s16 f12;
} Entry20;

extern u32 func_80033604(void);
extern void func_800838c0(void *, void *, void *, SVECTOR *);
extern GState D_800c76b0;
extern Entry20 ovl23_D_801662e0[];

void ovl23_80161cf0(Work *arg0) {
    u32 i;
    Entry20 *p;
    Part *part;
    SVECTOR sv;

    D_800c76b0.f18270 = 0x2DE4;
    for (i = 0; i < 15; i++) {
        p = &ovl23_D_801662e0[i];
        part = &arg0->f234[p->f00];
        part->f00 |= 0x40;
        p->f02 = (func_80033604() & 0xFF) * 0x10;
        p->f04 += (u32)((s8)func_80033604() / 2);
        p->f08 += (s8)func_80033604();
        p->f0C = ((s8)func_80033604()) * 2;
        p->f0E = 0;
        sv.vz = 0;
        sv.vy = 0;
        sv.vx = 0;
        func_800838c0(part->f1C, part->f58, part->f38, &sv);
        part->f5C &= 0xFFF;
        p->f10 = (part->f5C >= 0x400 && part->f5C < 0xC00);
        p->f0A = 0;
    }
}
