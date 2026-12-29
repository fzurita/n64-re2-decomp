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
    u8 f0;
    u8 f1;
    u16 f2;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fA;
    u16 fC;
    u16 fE;
} Cmd713e0;

typedef struct {
    u8 pad[0x1C];
    Cmd713e0 *f1C;
} Arg713e0;

typedef struct {
    u16 x;
    u16 y;
    u16 z;
} Vec16_713e0;

extern void func_800385a4(u32, u32, s32, Vec16_713e0 *);
extern s32 func_800717a0(s32, s32);

s32 func_800713e0(Arg713e0 *arg0) {
    Vec16_713e0 sp10;
    u32 temp_s0;
    Cmd713e0 *p;
    u32 temp_a1;
    s32 temp_a2;
    u32 a0;

    p = arg0->f1C;
    temp_a1 = p->f4;
    temp_s0 = p->f2;
    temp_a2 = func_800717a0((s32)(temp_a1 << 16) >> 24, (s8)temp_a1);
    temp_a1 = p->f6;
    a0 = ((temp_s0 >> 8) << 24) | ((temp_s0 & 0xFF) << 16);
    sp10.x = p->f8;
    sp10.y = p->fA;
    sp10.z = p->fC;
    func_800385a4(a0 | temp_a1, (p->fE << 16) | p->f1, temp_a2, &sp10);
    arg0->f1C = p + 1;
    return 1;
}
