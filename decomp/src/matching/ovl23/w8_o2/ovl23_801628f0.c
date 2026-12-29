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
    u8 pad00[0x234];
    Part *parts;
} Work;

extern void func_80037780(s32, s32, void *, SVECTOR *);
extern void func_8004276c(void *, s32, SVECTOR *);
extern s32 D_800e9028;

void ovl23_801628f0(Work *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    SVECTOR sv;
    Part *p;

    p = &arg0->parts[arg5];
    func_8004276c(p->f38, arg6, &sv);
    sv.vx += p->f4E;
    sv.vy += p->f52;
    sv.vz += p->f56;
    func_80037780((arg1 << 24) | (arg2 << 16) | arg3, (s16)arg4, &D_800e9028, &sv);
}
