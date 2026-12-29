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

extern s32 func_800274e4();
extern s32 func_800274f8();
extern s32 ovl07_801700ac();
extern s16 D_800e9184;
extern u8 ovl07_D_80171dd9;
extern u16 ovl07_D_80171df4;
void ovl07_8016ecb8(void) {
    u16 temp_a0;
    u16 temp_v1;
    u16 temp_v1_2;

    temp_a0 = *(u16 *)((s32)&ovl07_D_80171df4);
    if (temp_a0 & 2) {
        if ((D_800e9184 < 0) || (D_800e9184 == 0x7FFF)) {
            temp_v1 = temp_a0 ^ 2;
            *(u16 *)((s32)&ovl07_D_80171df4) = temp_v1;
            if (temp_v1 & 4) {
                *(u16 *)((s32)&ovl07_D_80171df4) = temp_a0 ^ 6;
                *(s8 *)((s32)&ovl07_D_80171dd9) = 3;
            } else if (temp_v1 & 8) {
                *(u16 *)((s32)&ovl07_D_80171df4) = temp_a0 ^ 0xA;
                (*(s8 *)((void *)((s32)&ovl07_D_80171dd9))) = 1;
            } else {
                (*(s8 *)((void *)((s32)&ovl07_D_80171dd9))) = 0;
            }
            temp_v1_2 = (*(u16 *)((void *)((s32)&ovl07_D_80171df4)));
            if (temp_v1_2 & 0x2000) {
                (*(u16 *)((void *)((s32)&ovl07_D_80171df4))) = (u16) (temp_v1_2 ^ 0x2000);
                ovl07_801700ac(-1, 0, 1);
            }
            func_800274e4(2, 1);
        }
    } else {
        func_800274f8(0x200, 0x100, 7, 1);
        (*(s8 *)((void *)((s32)&ovl07_D_80171dd9))) = 2;
        *(u16 *)((s32)&ovl07_D_80171df4) |= 2;
    }
}
