/* @rodata_f32 0x3f800000=D_800b8a04 */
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

extern f32 func_80006be0(f32);
extern f32 func_8000d050(f32);
void func_800493d4(void *arg0, f32 arg1) {
    f32 temp_f0;
    f32 temp_f20;
    void *temp_s0;
    void *temp_v0;

    temp_f20 = func_8000d050(arg1);
    temp_f0 = func_80006be0(arg1);
    temp_v0 = (unsigned char *)(arg0) + 0xC;
    (*(s32 *)((s8 *)(arg0) + (4))) = 0;
    (*(s32 *)((s8 *)(arg0) + (8))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0xC))) = 0;
    (*(f32 *)(arg0)) = 1.0f;
    (*(f32 *)((s8 *)(temp_v0) + (4))) = temp_f0;
    (*(f32 *)((s8 *)(temp_v0) + (8))) = temp_f20;
    (*(s32 *)((s8 *)(arg0) + (0x18))) = 0;
    temp_s0 = (unsigned char *)(arg0) + 0x18;
    (*(f32 *)((s8 *)(temp_s0) + (4))) = (f32) -temp_f20;
    (*(f32 *)((s8 *)(temp_s0) + (8))) = temp_f0;
}
