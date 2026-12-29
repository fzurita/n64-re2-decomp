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
    u8 pad00[0x66];
    s16 rot_y;
    u8 pad68[0x1CC];
    Part *parts;
} Work;

typedef struct {
    u8 pad00[0x19A4E];
    u16 f19A4E;
    u16 pad1;
    u16 f19A52;
    u16 pad2;
    u16 f19A56;
} GState;

extern s32 func_80033604(void);
extern void func_80037780(s32, s32, void *, SVECTOR *);
extern GState D_800c76b0;

void ovl32_80163ddc(Work *arg0) {
    SVECTOR sv;
    Part *p;

    p = &arg0->parts[2];
    sv.vx = D_800c76b0.f19A4E - p->f4E;
    sv.vy = D_800c76b0.f19A52 - p->f52;
    sv.vz = D_800c76b0.f19A56 - p->f56;
    func_80037780(0x05042710, arg0->rot_y, p->f38, &sv);
    func_80037780(((func_80033604() & 0xFF) << 2) | 0x040F1000, arg0->rot_y, p->f38, &sv);
}
