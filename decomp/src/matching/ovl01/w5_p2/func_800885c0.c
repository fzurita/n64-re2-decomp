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
    s32 f00;
    s32 f04;
    s32 f08;
} S885c0Ent;

typedef struct {
    u16 f00;
    u16 f02;
    u16 f04;
    u16 f06;
    S885c0Ent *f08;
} S885c0Glob;

extern s32 func_8000bd80(void *, s32, s32, s32, s32, s32, void *);
extern S885c0Glob D_8012bcb0;
extern s32 D_8012bd30;
extern s32 D_8013a350;

s32 func_800885c0(void) {
    S885c0Glob *g = &D_8012bcb0;
    u16 idx;
    S885c0Ent *e;

    if (g->f04 < g->f02) {
        idx = ++g->f04;
        e = (S885c0Ent *)(idx * sizeof(S885c0Ent) + (u32)g->f08) - 1;
        func_8000bd80(&D_8013a350, 0, 0, e->f04, e->f08, ((S885c0Ent *)(g->f04 * sizeof(S885c0Ent) + (u32)g->f08) - 1)->f00, &D_8012bd30);
        return 1;
    }
    return 0;
}
