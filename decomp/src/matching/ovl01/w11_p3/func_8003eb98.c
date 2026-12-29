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
    u8 pad0[2];
    u8 f2;
    u8 pad3;
    u16 f4;
    u8 pad6[0xC];
    u16 f12;
    u16 f14;
    u8 pad16[0xA];
    u8 f20;
    u8 f21;
    u8 pad22[0x22];
    s16 f44;
    s16 f46;
    u8 pad48[0x28];
    u32 f70;
} S_800ebb94;

extern u8 func_80033604(void);
extern void func_80039ba8(void);
extern S_800ebb94 *D_800ebb94;

void func_8003eb98(void) {
    func_80039ba8();
    D_800ebb94->f4 += (u8)(func_80033604() % 5) << 9;
    D_800ebb94->f21 += func_80033604() & 1;
    D_800ebb94->f20 = *(u8 *)(D_800ebb94->f70 + (D_800ebb94->f21 << 3) + 2);
    D_800ebb94->f44 = D_800ebb94->f12 + (u8)(func_80033604() % 5) * 3;
    D_800ebb94->f46 = D_800ebb94->f14 + (u8)(func_80033604() % 5) * 3;
    D_800ebb94->f2 = 4;
}
