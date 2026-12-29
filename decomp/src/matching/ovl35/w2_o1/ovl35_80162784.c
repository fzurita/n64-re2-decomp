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

extern s32 func_80032bd8();
extern f32 func_80077d18();
extern void ovl35_80162564(arg0);
void ovl35_80162784(void *arg0) {
    s16 temp_v1;
    u16 temp_v0;
    u16 temp_v0_2;

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x700;
        (*(s32 *)((s8 *)(arg0) + (0x2C))) = (s32) (*(s16 *)((s8 *)(arg0) + (0x25E)));
        ovl35_80162564(arg0);
        (*(s16 *)((s8 *)(arg0) + (0x1E2))) = -0x50;
        func_80077d18(7, arg0);
    }
    func_80032bd8(arg0, 0, 0);
    temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1E0))) - 0xA;
    (*(u16 *)((s8 *)(arg0) + (0x1E0))) = temp_v0;
    if ((s16) temp_v0 < 0xB) {
        (*(u16 *)((s8 *)(arg0) + (0x1E0))) = 5U;
    }
    temp_v0_2 = (*(u16 *)((s8 *)(arg0) + (0x1E2))) + 0x1E;
    (*(u16 *)((s8 *)(arg0) + (0x1E2))) = temp_v0_2;
    if ((temp_v0_2 << 0x10) > 0) {
        temp_v1 = (*(s16 *)((s8 *)(arg0) + (0x25E)));
        if ((*(s32 *)((s8 *)(arg0) + (0x2C))) >= temp_v1) {
            (*(s32 *)((s8 *)(arg0) + (0x2C))) = (s32) temp_v1;
            (*(s16 *)((s8 *)(arg0) + (6))) = 0x300;
            (*(s8 *)((s8 *)(arg0) + (0x2BC))) = 0;
            func_80077d18(7, arg0);
        }
    }
}
