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
    u8 pad0[0x18498];
    s32 f18498;
    u8 pad1[0x199B4 - 0x1849C];
    s32 f199B4;
} Unk9be80;
extern Unk9be80 D_800c76b0;
void func_8009be80(void) {
    D_800c76b0.f199B4 = 0;
    D_800c76b0.f18498 = 0;
}
