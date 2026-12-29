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

extern s32 func_80032b5c();
extern s32 func_80032e74();
extern s32 func_800653d0();
extern s32 ovl12_80166528();
extern s32 ovl12_8016655c();
extern s32 ovl12_80166590();
extern s32 ovl12_80166bd4();
void ovl12_80162a4c(void *arg0) {
    s16 temp_s0;
    s16 temp_v0;
    s32 var_a0;

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = 0;
    }
    func_800653d0(arg0, ovl12_80166bd4(arg0) + 0x28, 0, 0);
    temp_s0 = func_80032e74(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), 0x60);
    func_80032b5c(arg0, -(*(s16 *)((s8 *)(arg0) + (0x1F4))));
    ovl12_80166590(arg0, temp_s0);
    if ((*(u8 *)((s8 *)(arg0) + (7))) == 1) {
        ovl12_8016655c(arg0, 6, 0xA);
        if ((*(s16 *)((s8 *)(arg0) + (0x1E0))) < 0xB) {
            (*(u8 *)((s8 *)(arg0) + (7))) = (u8) ((*(u8 *)((s8 *)(arg0) + (7))) + 1);
        }
    } else {
        ovl12_80166528(arg0, 6, 0xF0);
    }
    temp_v0 = (u16) (*(s16 *)((s8 *)(arg0) + (0x1F4))) + temp_s0;
    var_a0 = temp_v0;
    (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + temp_s0);
    (*(s16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
    if (var_a0 < 0) {
        var_a0 = -var_a0;
    }
    if ((var_a0 >= 0x800) || !(temp_s0 & 0xFFFF)) {
        (*(s8 *)((s8 *)(arg0) + (6))) = 1;
    }
}
