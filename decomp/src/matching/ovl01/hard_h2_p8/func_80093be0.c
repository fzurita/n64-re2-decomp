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
    u8 pad0[0xA];
    s16 fA;
    void *fC;
    u8 pad10[4];
} S_14;

typedef struct {
    u8 pad0[0xA];
    s16 fA;
    u8 padC[0x18];
    void *f24;
} S_28;

typedef struct {
    u8 pad0[3];
    s8 f3;
    u8 pad4[0xC];
} S_10;

typedef struct {
    u8 u;
    u8 v;
    u8 w;
    u8 h;
} S_uvwh;

typedef struct {
    u8 pad0[0x50];
    s16 f50;
    s16 f52;
} S_8012bf98;

extern void func_80047824(void *, s32, u16, s32, s32);
extern void func_8004786c(void *, s32, s32, s32);
extern void func_8004787c(void *, s32, s32, s32);
extern void func_8004788c(void *, s32, s32, s32);
extern void func_8004789c(void *, s32, s32, s32);
extern void func_800478ac(void *, u16, u16);
extern void func_800479bc(void *, u16, u16);
extern void func_80047b04(void *, s32);
extern void func_80047b20(void *, s32);
extern void func_80047b3c(void *, s32);
extern void func_80047b58(void *, s32);
extern u8 *D_800c52dc;
extern S_8012bf98 D_8012bf98;
extern s32 D_8012f54c;
extern s32 D_8012f568;
extern S_uvwh D_8012faa0[25];

void func_80093be0(void) {
    S_14 *p0;
    S_28 *p4;
    S_10 *p5;
    S_10 *p6;
    s32 i;
    s16 z;
    void *ref;

    p6 = (S_10 *)(D_800c52dc + 0x3B8F0);
    p5 = (S_10 *)(D_800c52dc + 0x3B910);
    p4 = (S_28 *)(D_800c52dc + 0x3B800);
    p0 = (S_14 *)(D_800c52dc + 0x3B970);
    z = (s16)(((u32)p4 << 1) & 1U);
    i = 25;
    ref = &D_8012f54c;
    do {
        i--;
        func_80047b04(p0, 0);
        func_8004786c(p0, 0x80, 0x80, 0x80);
        func_800478ac(p0, D_8012faa0[i].u, D_8012faa0[i].v);
        func_800479bc(p0, D_8012faa0[i].w, D_8012faa0[i].h);
        p0->fA = z;
        p0->fC = ref;
        p0++;
    } while (i != 0);
    if (((u32)p0 << 1) & 1U) {
        p0->fC = ref;
    }
    i = 6;
    do {
        i--;
        func_80047824(p4, 0x28, (i + 1) * 30, 0x28, 0x1E);
        p4->f24 = &D_8012f568;
        p4->fA = 0x200;
        func_80047b3c(p4, 0);
        func_8004787c(p4, 0x80, 0x80, 0x80);
        p4++;
    } while (i != 0);
    i = 2;
    do {
        i--;
        func_80047b20(p6, 0);
        func_8004789c(p6, 0x20, 0x20, 0x40);
        p6++;
    } while (i != 0);
    i = 6;
    do {
        i--;
        func_8004788c(p5, 0x80, 0x20, 0x20);
        func_80047b58(p5, 0);
        p5->f3 = 0;
        p5++;
    } while (i != 0);
    D_8012bf98.f50 = 7;
    D_8012bf98.f52 = 14;
}
