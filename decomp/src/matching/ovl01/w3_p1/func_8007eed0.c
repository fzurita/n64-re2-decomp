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
    u8 pad[0x19C60];
    s16 f19c60;
} S7eed0;

extern s32 func_80032dbc();
extern S7eed0 D_800c76b0;

s32 func_8007eed0(s32 arg0) {
    u16 temp_v1;

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = 0x3C;
    }
    if ((*(s16 *)((s8 *)(arg0) + (0x1F4))) != 0) {
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = (s16) ((u16) (*(s16 *)((s8 *)(arg0) + (0x1F4))) - 1);
    }
    temp_v1 = (*(u16 *)((s8 *)(arg0) + (0x2BA)));
    if (temp_v1 < 0xC8U) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x010B0000;
        return 0x010B0000;
    }
    if (((*(s16 *)((s8 *)(arg0) + (0x1F4))) < 0x1E) && (temp_v1 >= 0x3E9U)) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x010D0000;
        return 0x010D0000;
    }
    if (((u16) (*(u16 *)((s8 *)(arg0) + (0x2BA))) >= 0x2BDU) && (D_800c76b0.f19c60 >= 0x65)) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x010D0000;
    }
    if ((*(s16 *)((s8 *)(arg0) + (0x1F4))) == 0) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x010D0000;
    }
    return func_80032dbc(arg0, (s32) (*(s16 *)((s8 *)(arg0) + (0x260))), (s32) (*(s16 *)((s8 *)(arg0) + (0x262))), -0x30);
}
