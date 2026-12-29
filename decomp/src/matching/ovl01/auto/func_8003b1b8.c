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

extern s32 func_80038a20();
extern s32 D_800e9028;
extern s32 D_800ebb94;
void func_8003b1b8(void) {
    u8 temp_v0;

    temp_v0 = (*(u8 *)((s8 *)(D_800ebb94) + (2)));
    if (temp_v0 != 0) {
        if (!(temp_v0 & 1)) {
            if (((*(s16 *)((s8 *)(D_800ebb94) + (0x34))) + (*(s16 *)((s8 *)(D_800ebb94) + (0x36))) + (*(s16 *)((s8 *)(D_800ebb94) + (0x38)))) != 0) {
                func_80038a20(((*(u16 *)((s8 *)(D_800ebb94) + (0x3A))) + 0xB00) | 0x03090000, 0, &D_800e9028, D_800ebb94 + 0x34);
            }
        }
        (*(u8 *)((s8 *)(D_800ebb94) + (2))) = (u8) ((*(u8 *)((s8 *)(D_800ebb94) + (2))) - 1);
    }
}
