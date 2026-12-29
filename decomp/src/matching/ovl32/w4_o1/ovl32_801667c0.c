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
    u8 pad[0x19D38];
    void *f19D38[16];
} S_800c76b0;

extern s32 func_800844e4();
extern S_800c76b0 D_800c76b0;

void ovl32_801667c0(s32 arg0, s32 arg1) {
    void *p = D_800c76b0.f19D38[arg0 + 3];
    *(s32 *)((u8 *)p + 4) = func_800844e4(arg1);
}
