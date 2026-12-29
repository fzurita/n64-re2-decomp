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
    u8 pad0[0xC];
    s16 f0C;
    s16 f0E;
    s16 f10;
    u8 pad12[0x34 - 0x12];
    s32 f34;
    u16 f38;
    u16 pad3A;
    s32 f3C;
    u16 f40;
    union {
        s16 f42;
        struct {
            s8 pad42;
            s8 f43;
        } b;
    } u42;
    u8 pad44[6];
    s16 f4A;
} S_ebb94;

extern u32 func_80033604(void);
extern S_ebb94 *D_800ebb94;

void func_8003bfc8(void) {
    S_ebb94 *p;
    s32 v;

    D_800ebb94->f0C = D_800ebb94->u42.b.f43 * ((u8)((func_80033604() & 0xFF) % 70U) + 50);
    D_800ebb94->f10 = D_800ebb94->u42.b.f43 * (u8)((func_80033604() & 0xFF) % 50U);
    v = (u8)((func_80033604() & 0xFF) % 20U) + 40;
    p = D_800ebb94;
    p->u42.f42 = (s8)(p->u42.b.f43 * -1);
    p->f34 = p->f3C;
    p->f38 = p->f40;
    p->f0E = v;
    p->f4A = -(v * 3) / 10;
}
