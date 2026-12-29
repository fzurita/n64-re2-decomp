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

extern void func_80082498(void *, s32);
typedef struct {
    u8 pad0[0x1820C]; s32 f1820C; u8 pad18210[0x20]; s32 f18230;
    u8 pad18234[0x1808]; s32 f19A3C; u8 pad19A40[0x1C]; u8 f19A5C[0x1FC4];
    u8 pad1BA20[0x5A6E]; u8 f2148E; u8 pad2148F[0x16F]; s16 f215FE; s16 f21600;
    u8 pad21602[0x360]; u8 f21962;
} S_800c76b0;
typedef struct { s16 f0; u8 pad2[0x2A]; } Entry2C;
typedef struct { u8 pad0[0x10]; Entry2C entries[4]; u8 padC0[0xA]; u8 fCA; } S_800e9174;
extern S_800c76b0 D_800c76b0;
extern S_800e9174 D_800e9174;
void func_80027874(void) {
    S_800e9174 *e = &D_800e9174;
    S_800c76b0 *g = &D_800c76b0;
    u8 saved = g->f21962;
    s16 *p;
    func_80082498(g->f19A5C, 0x1FC4);
    p = &e->entries[0].f0;
    *p = -1;
    *(s16 *)((u8 *)p + 0x2C) = -1;
    *(s16 *)((u8 *)p + 0x58) = -1;
    *(s16 *)((u8 *)p + 0x84) = -1;
    g->f21600 = -1;
    g->f215FE = -1;
    g->f1820C = 0xFFFF0000;
    g->f18230 = 0xFFFF0000;
    g->f21962 = saved;
    g->f19A3C &= 0xD9;
    g->f2148E = e->fCA;
}