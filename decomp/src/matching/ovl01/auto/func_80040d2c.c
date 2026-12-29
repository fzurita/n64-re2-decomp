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

void func_80040d2c(void *arg0, void *arg1) {
    (*(s16 *)(arg0)) = (s16) ((s32) ((*(s16 *)(arg0)) * (*(s32 *)(arg1))) >> 0xC);
    (*(s16 *)((s8 *)(arg0) + (6))) = (s16) ((s32) ((*(s16 *)((s8 *)(arg0) + (6))) * (*(s32 *)(arg1))) >> 0xC);
    (*(s16 *)((s8 *)(arg0) + (0xC))) = (s16) ((s32) ((*(s16 *)((s8 *)(arg0) + (0xC))) * (*(s32 *)(arg1))) >> 0xC);
    (*(s16 *)((s8 *)(arg0) + (2))) = (s16) ((s32) ((*(s16 *)((s8 *)(arg0) + (2))) * (*(s32 *)((s8 *)(arg1) + (4)))) >> 0xC);
    (*(s16 *)((s8 *)(arg0) + (8))) = (s16) ((s32) ((*(s16 *)((s8 *)(arg0) + (8))) * (*(s32 *)((s8 *)(arg1) + (4)))) >> 0xC);
    (*(s16 *)((s8 *)(arg0) + (0xE))) = (s16) ((s32) ((*(s16 *)((s8 *)(arg0) + (0xE))) * (*(s32 *)((s8 *)(arg1) + (4)))) >> 0xC);
    (*(s16 *)((s8 *)(arg0) + (4))) = (s16) ((s32) ((*(s16 *)((s8 *)(arg0) + (4))) * (*(s32 *)((s8 *)(arg1) + (8)))) >> 0xC);
    (*(s16 *)((s8 *)(arg0) + (0xA))) = (s16) ((s32) ((*(s16 *)((s8 *)(arg0) + (0xA))) * (*(s32 *)((s8 *)(arg1) + (8)))) >> 0xC);
    (*(s16 *)((s8 *)(arg0) + (0x10))) = (s16) ((s32) ((*(s16 *)((s8 *)(arg0) + (0x10))) * (*(s32 *)((s8 *)(arg1) + (8)))) >> 0xC);
}
