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

extern s32 func_8002d330();
extern s32 func_800311d0();
extern void func_80031290();
extern s32 func_80031298();
s32 func_8003132c(s32 arg0, s32 arg1) {
    s32 var_s0;
    void *temp_v0;
    void *temp_v1;

    temp_v0 = (*(void *(**)(s32, s32, s32))((*(s32 **)((s8 *)(arg0) + (4)))))(arg0, 1, 0x30);
    (*(void (**)())(temp_v0)) = func_80031290;
    (*(s32 (**)(s32, s32))((s8 *)(temp_v0) + (8))) = func_80031298;
    (*(s32 *)((s8 *)(temp_v0) + (0x18))) = arg1;
    (*(s32 (**)(s32, s32))((s8 *)(temp_v0) + (4))) = func_800311d0;
    func_8002d330(arg0);
    var_s0 = (*(s32 *)((s8 *)(arg0) + (0x5C))) * (*(s32 *)((s8 *)(arg0) + (0x68)));
    (*(s32 *)((s8 *)(temp_v0) + (0x20))) = var_s0;
    if (var_s0 & 3) {
        do {
            var_s0 += 1;
        } while (var_s0 & 3);
    }
    (*(s32 *)((s8 *)(temp_v0) + (0x24))) = var_s0;
    (*(s32 *)((s8 *)(temp_v0) + (0x28))) = (s32) (var_s0 - (*(s32 *)((s8 *)(temp_v0) + (0x20))));
    (*(s32 *)((s8 *)(temp_v0) + (0x1C))) = (*(s32 (**)(s32, s32, s32, s32, s32))((s8 *)((*(s32 **)((s8 *)(arg0) + (4)))) + (0x10)))(arg0, 1, var_s0, (*(s32 *)((s8 *)(arg0) + (0x60))), 1);
    (*(s32 *)((s8 *)(temp_v0) + (0x2C))) = 0;
    temp_v1 = (*(s32 **)((s8 *)(arg0) + (8)));
    if (temp_v1 != NULL) {
        (*(s32 *)((s8 *)(temp_v1) + (0x18))) = (s32) ((*(s32 *)((s8 *)(temp_v1) + (0x18))) + 1);
    }
    (*(s32 *)((s8 *)(temp_v0) + (0x10))) = (*(s32 (**)(s32, s32, s32, s32))((s8 *)((*(s32 **)((s8 *)(arg0) + (4)))) + (8)))(arg0, 1, var_s0, 1);
    (*(s32 *)((s8 *)(temp_v0) + (0x14))) = 1;
    return (s32) temp_v0;
}
