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
    u8 pad[0x19AE6];
    s16 unk19AE6;
} S_800c76b0;

typedef struct {
    s32 unk0;
    s32 unk4;
} S_arg0;

extern void func_80032ef4(S_arg0 *, s32, s32);
extern s32 func_80032f64(S_arg0 *, s32, s32);
extern S_800c76b0 D_800c76b0;
void func_8007ecd8(S_arg0 *arg0) {
    if (func_80032f64(arg0, D_800c76b0.unk19AE6, 0x50) == 0) {
        arg0->unk4 = 0x01000000;
    } else {
        func_80032ef4(arg0, D_800c76b0.unk19AE6, 0xA0);
    }
}
