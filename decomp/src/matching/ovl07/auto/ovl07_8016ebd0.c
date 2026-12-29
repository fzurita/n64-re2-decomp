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
extern s32 func_8002767c();
extern s32 ovl07_801700ac();
extern u8 ovl07_D_80171dd9;
extern s32 ovl07_D_80171dec;
extern u16 ovl07_D_80171df4;
void ovl07_8016ebd0(void) {
    u16 temp_v0;

    if (*(u16 *)((s32)&ovl07_D_80171df4) & 1) {
        if (func_8002767c(0) != 0) {
            *(s8 *)((s32)&ovl07_D_80171dd9) = 1;
            *(u16 *)((s32)&ovl07_D_80171df4) ^= 1;
        }
    } else {
        func_800274f8(0x200, -0x100, 7, 1);
        (*(s8 *)((void *)((s32)&ovl07_D_80171dd9))) = 0;
        temp_v0 = *(u16 *)((s32)&ovl07_D_80171df4) | 1;
        *(u16 *)((s32)&ovl07_D_80171df4) = temp_v0;
        if (temp_v0 & 0x800) {
            func_800274e4(0, 0);
            *(u16 *)((s32)&ovl07_D_80171df4) ^= 0x800;
        } else {
            func_800274e4(2, 1);
        }
        if ((*(u16 *)((void *)((s32)&ovl07_D_80171df4))) & 0x1000) {
            ovl07_801700ac(*(s32 *)((s32)&ovl07_D_80171dec), 1, 0);
            *(s32 *)((s32)&ovl07_D_80171dec) = 0;
            (*(u16 *)((void *)((s32)&ovl07_D_80171df4))) = (u16) ((*(u16 *)((void *)((s32)&ovl07_D_80171df4))) ^ 0x1000);
        }
    }
}
