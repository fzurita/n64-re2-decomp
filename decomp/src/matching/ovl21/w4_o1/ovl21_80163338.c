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
    u8 pad[0x19A88];
    u8 f19A88;
} S_800c76b0;

extern S_800c76b0 D_800c76b0;
extern void (*ovl21_D_801638e4[])(void *, s32, s32, s32);

void ovl21_80163338(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 idx = (D_800c76b0.f19A88 == 0xF);
    ovl21_D_801638e4[idx](arg0, arg1, arg2, arg3);
}
