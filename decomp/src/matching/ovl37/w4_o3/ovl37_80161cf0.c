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
    u8 pad[0x19A60];
    u32 unk19A60;
} S_800c76b0;

extern S_800c76b0 D_800c76b0;
extern void (*ovl37_D_80161f80[])(void *, s32, s32);
void ovl37_80161cf0(void *arg0) {
    if (!(D_800c76b0.unk19A60 & 0x20000000)) {
        ovl37_D_80161f80[(*(u8 *)((s8 *)(arg0) + (4)))](arg0, (*(s32 *)((s8 *)(arg0) + (0x1A4))), (*(s32 *)((s8 *)(arg0) + (0x218))));
    }
}
