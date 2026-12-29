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

void func_800411b8(void *arg0, void *arg1) {
    s32 t;
    (*(s32 *)(arg1)) = (s32) ((((*(s16 *)(arg0)) * 0x10) & 0xFFFF0000) | (((s32) ((*(u16 *)((s8 *)(arg0) + (6))) << 0x10) >> 0x1C) & 0xFFFF));
    (*(s32 *)((s8 *)(arg1) + (0x20))) = (s32) ((((*(s16 *)(arg0)) << 0x14) & 0xFFFF0000) | (((s16) (*(u16 *)((s8 *)(arg0) + (6))) * 0x10) & 0xFFFF));
    (*(s32 *)((s8 *)(arg1) + (4))) = (s32) (((*(s16 *)((s8 *)(arg0) + (0xC))) * 0x10) & 0xFFFF0000);
    (*(s32 *)((s8 *)(arg1) + (0x24))) = (s32) (((*(s16 *)((s8 *)(arg0) + (0xC))) << 0x14) & 0xFFFF0000);
    (*(s32 *)((s8 *)(arg1) + (8))) = (s32) ((((*(s16 *)((s8 *)(arg0) + (2))) * 0x10) & 0xFFFF0000) | (((s32) ((*(u16 *)((s8 *)(arg0) + (8))) << 0x10) >> 0x1C) & 0xFFFF));
    (*(s32 *)((s8 *)(arg1) + (0x28))) = (s32) ((((*(s16 *)((s8 *)(arg0) + (2))) << 0x14) & 0xFFFF0000) | (((s16) (*(u16 *)((s8 *)(arg0) + (8))) * 0x10) & 0xFFFF));
    (*(s32 *)((s8 *)(arg1) + (0xC))) = (s32) (((*(s16 *)((s8 *)(arg0) + (0xE))) * 0x10) & 0xFFFF0000);
    (*(s32 *)((s8 *)(arg1) + (0x2C))) = (s32) (((*(s16 *)((s8 *)(arg0) + (0xE))) << 0x14) & 0xFFFF0000);
    (*(s32 *)((s8 *)(arg1) + (0x10))) = (s32) ((((*(s16 *)((s8 *)(arg0) + (4))) * 0x10) & 0xFFFF0000) | (((s32) ((*(u16 *)((s8 *)(arg0) + (0xA))) << 0x10) >> 0x1C) & 0xFFFF));
    (*(s32 *)((s8 *)(arg1) + (0x30))) = (s32) ((((*(s16 *)((s8 *)(arg0) + (4))) << 0x14) & 0xFFFF0000) | (((s16) (*(u16 *)((s8 *)(arg0) + (0xA))) * 0x10) & 0xFFFF));
    (*(s32 *)((s8 *)(arg1) + (0x14))) = (s32) (((*(s16 *)((s8 *)(arg0) + (0x10))) * 0x10) & 0xFFFF0000);
    (*(s32 *)((s8 *)(arg1) + (0x34))) = (s32) (((*(s16 *)((s8 *)(arg0) + (0x10))) << 0x14) & 0xFFFF0000);
    (*(s32 *)((s8 *)(arg1) + (0x18))) = (s32) ((((*(s32 *)((s8 *)(arg0) + (0x14))) << 0x10) & 0xFFFF0000) | (*(u16 *)((s8 *)(arg0) + (0x1A))));
    (*(s32 *)((s8 *)(arg1) + (0x38))) = 0;
    t = (*(s32 *)((s8 *)(arg0) + (0x1C)));
    (*(s32 *)((s8 *)(arg1) + (0x3C))) = 0;
    (*(s32 *)((s8 *)(arg1) + (0x1C))) = (s32) (((t << 0x10) & 0xFFFF0000) + 1);
}
