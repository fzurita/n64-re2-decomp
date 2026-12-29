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

extern void func_80041d50();
void func_80089c3c(void *arg0, void *arg1, void *arg2, s32 arg3) {
    s32 temp_v1;

    temp_v1 = 0x1000 - arg3;
    (*(s16 *)(arg2)) = (s16) ((u32) (((*(s16 *)(arg0)) * temp_v1) + ((*(s16 *)(arg1)) * arg3)) >> 0xC);
    (*(s16 *)((s8 *)(arg2) + (2))) = (s16) ((u32) (((*(s16 *)((s8 *)(arg0) + (2))) * temp_v1) + ((*(s16 *)((s8 *)(arg1) + (2))) * arg3)) >> 0xC);
    (*(s16 *)((s8 *)(arg2) + (4))) = (s16) ((u32) (((*(s16 *)((s8 *)(arg0) + (4))) * temp_v1) + ((*(s16 *)((s8 *)(arg1) + (4))) * arg3)) >> 0xC);
    (*(s16 *)((s8 *)(arg2) + (6))) = (s16) ((u32) (((*(s16 *)((s8 *)(arg0) + (6))) * temp_v1) + ((*(s16 *)((s8 *)(arg1) + (6))) * arg3)) >> 0xC);
    (*(s16 *)((s8 *)(arg2) + (8))) = (s16) ((u32) (((*(s16 *)((s8 *)(arg0) + (8))) * temp_v1) + ((*(s16 *)((s8 *)(arg1) + (8))) * arg3)) >> 0xC);
    (*(s16 *)((s8 *)(arg2) + (0xA))) = (s16) ((u32) (((*(s16 *)((s8 *)(arg0) + (0xA))) * temp_v1) + ((*(s16 *)((s8 *)(arg1) + (0xA))) * arg3)) >> 0xC);
    func_80041d50(arg2, arg2);
}
