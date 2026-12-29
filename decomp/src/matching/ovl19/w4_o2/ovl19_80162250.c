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
    u8 pad[0x19AA8];
    s32 f19AA8;
    s32 pad2;
    s32 f19AB0;
} S_c76b0;
extern s32 func_80032e74();
extern S_c76b0 D_800c76b0;
void ovl19_80162250(void *arg0) {
    u32 temp_s0 = (*(u32 *)((u8 *)arg0 + 0x28C));
    s16 r = func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x80);
    if ((temp_s0 < 0xBB8U) && (r == 0)) {
        (*(s32 *)((u8 *)arg0 + 4)) = 0x01020000;
    }
}
