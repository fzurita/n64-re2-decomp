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
    u8 pad[0x19A76];
    u8 f19a76;
} S5ab10;

extern S5ab10 D_800c76b0;

void func_8005ab10(void *arg0, void *arg1) {
    if (D_800c76b0.f19a76 != 0) {
        (*(s8 *)((s8 *)(arg0) + (0x289))) = 0;
        (*(u8 *)((s8 *)(arg0) + (0x288))) = (u8) (*(u8 *)((s8 *)((*(s32 **)((s8 *)(arg1) + (4)))) + (1)));
    }
}
