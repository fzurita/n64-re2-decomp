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
    u8 pad0[0x18];
    s16 f18;
    u8 pad1[0x62];
} S37380;

extern void func_8003751c(void *, s32, s32);
extern s32 D_800c52dc;
extern u8 D_800ebb98[16];
extern s32 D_800ebba8[64];
extern s32 D_800ebca8[64];
extern S37380 D_800ebda8[96];
extern s32 D_801111d0;

s32 func_80037380(void) {
    s32 i;

    for (i = 96; i != 0; ) {
        i--;
        D_800ebda8[i].f18 = 0;
    }
    for (i = 16; i != 0; ) {
        i--;
        D_800ebb98[i] = 0xFF;
    }
    for (i = 64; i != 0; ) {
        i--;
        D_800ebba8[i] = -1;
        D_800ebca8[i] = -1;
    }
    func_8003751c(&D_801111d0, D_800c52dc, 0);
    return 0;
}
