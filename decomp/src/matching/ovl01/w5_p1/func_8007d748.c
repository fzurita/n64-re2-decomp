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
    s16 f19ae6;
} G800c76b0;

extern s32 func_80032e74();
extern s32 func_80032f64();
extern G800c76b0 D_800c76b0;
extern s32 D_800e1130;

void func_8007d748(s32 arg0) {
    s32 temp_v0_2;

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        temp_v0_2 = func_80032e74((s32) &D_800e1130, (*(s32 *)((s8 *)(arg0) + (0x28))), (*(s32 *)((s8 *)(arg0) + (0x30))), 1);
        (*(u16 *)((s8 *)(arg0) + (0x1F6))) = (u16) (temp_v0_2 * 0x60);
        if ((temp_v0_2 * 0x600000) == 0) {
            (*(u16 *)((s8 *)(arg0) + (0x1F6))) = 0x60U;
        }
        (*(s8 *)((s8 *)(arg0) + (0x206))) = 0;
    }
    if ((func_80032f64(arg0, (s32) D_800c76b0.f19ae6, 0x200) == 0) && ((*(s8 *)((s8 *)(arg0) + (0x206))) >= 6)) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
    }
    if ((*(s8 *)((s8 *)(arg0) + (0x206))) >= 0x79) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
    }
    (*(u16 *)((s8 *)(arg0) + (0x66))) += (*(u16 *)((s8 *)(arg0) + (0x1F6)));
}
