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
extern s32 func_80032dbc();
extern s32 func_80032e74();
extern s32 func_80033604();
extern s32 func_80089d54();
extern void ovl13_80165c68();
extern s32 ovl13_801661d8();
void ovl13_80163508(void *arg0, s32 arg1, s32 arg2) {
    s32 pad[2];
    s32 var_s1;
    s8 temp_v0;
    s8 temp_v0_2;
    u8 *var_s2;

    switch ((*(u8 *)((s8 *)(arg0) + (6)))) {
    case 0:
        if (!(func_80033604() & 7)) {
            ovl13_801661d8(arg0, 1);
        }
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x04000700;
        (*(u8 *)((s8 *)(arg0) + (0x2B5))) = (u8) (func_80033604() & 0x3F);
        (*(u8 *)((s8 *)(arg0) + (0x2B6))) = 0U;
        (*(s8 *)((s8 *)(arg0) + (0x2B9))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
    case 1:
        var_s2 = (u8 *)arg0 + 0x2B4;
        temp_v0 = (*(u8 *)((s8 *)(arg0) + (0x2B6))) - 1;
        var_s2[2] = temp_v0;
        if ((temp_v0 & 0xFF) == 0xFF) {
            (*(u8 *)((s8 *)(arg0) + (0x2B6))) = 0xEU;
        }
        func_80032dbc(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), 0x60);
        var_s1 = 0;
        (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + (s8) (*(u8 *)((s8 *)(arg0) + (0x2B4))));
        func_80032bd8(arg0, 0, 0);
        func_80089d54(arg0, arg1, arg2, 0x200);
        if ((func_80032e74(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), 0x60) == 0) || (temp_v0_2 = (*(u8 *)((s8 *)(arg0) + (0x2B5))) - 1, var_s2[1] = temp_v0_2, ((temp_v0_2 & 0xFF) == 0xFF))) {
            var_s1 = 1;
        }
        if (var_s1 != 0) {
            ovl13_80165c68(arg0, 4);
        }
        break;
    }
}
