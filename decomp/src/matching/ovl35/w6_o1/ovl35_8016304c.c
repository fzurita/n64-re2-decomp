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
    u8 pad0[0x28];
    s32 f28;
    u8 pad2C[0x1C6];
    s16 f1F2;
} StructE1130;

typedef struct {
    u8 pad0[9];
    u8 f9;
    u8 padA;
    s8 fB;
} Sub2B4;

typedef struct {
    u8 pad0[0x64];
    u16 f64;
    s16 f66;
    u8 pad68[0x178];
    u16 f1E0;
    u8 pad1E2[0x12];
    u16 f1F4;
    u8 pad1F6[0x1E];
    s32 *f214;
    u8 pad218[0x48];
    s16 f260;
    s16 f262;
    u8 pad264[0x50];
    Sub2B4 sub;
} Obj_ovl35_8016304c;

extern void func_80032b5c(void *, s32);
extern s32 func_80032e74(void *, s32, s32, s32);
extern void func_800653d0(void *, void *, s32, s32);
extern StructE1130 D_800e1130;
extern u16 ovl35_D_801666e4[];

void ovl35_8016304c(Obj_ovl35_8016304c *arg0) {
    StructE1130 *e1130 = &D_800e1130;
    Sub2B4 *sub = &arg0->sub;
    s32 v;
    s32 cur;
    u16 spd;

    func_800653d0(arg0, &e1130->f28, 0, 0);
    v = func_80032e74(arg0, arg0->f260, arg0->f262, sub->fB);
    cur = arg0->f66;
    { s32 res;
    if (e1130->f1F2 >= 0) res = cur + (s16)v; else res = cur - (s16)v;
    arg0->f66 = res; }
    arg0->f64 = ovl35_D_801666e4[(arg0->f1F4 & 0xE) >> 1];
    spd = (sub->f9 & 1) ? 0x32 : 0x4B;
    arg0->f1E0 = spd;
    if (!(*arg0->f214 & 0x10000)) {
        arg0->f1E0 = spd >> 1;
    }
    func_80032b5c(arg0, 0);
}
