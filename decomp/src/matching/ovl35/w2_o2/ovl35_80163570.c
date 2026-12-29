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

extern s32 func_80033604();
extern s32 func_80089d54();
extern u8 ovl35_D_80166710[];
void ovl35_80163570(void *arg0, s32 arg1, s32 arg2) {
    u16 temp_v0_2;
    s32 r;
    u8 t;

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        r = func_80033604();
        t = ovl35_D_80166710[r & 7];
        (*(u8 *)((s8 *)(arg0) + (0x2C3))) = 0U;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = (u16) ((s8) t + 0x96);
    }
    temp_v0_2 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
    (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0_2;
    if (((temp_v0_2 << 0x10) == 0) || ((*(u8 *)((s8 *)(arg0) + (0x2C3))) != 0)) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x200;
    }
    func_80089d54(arg0, arg1, arg2, 0x100);
}
