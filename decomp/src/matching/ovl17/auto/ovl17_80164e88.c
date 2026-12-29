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
extern s32 ovl17_80162148();
extern s32 ovl17_8016753c();
extern s32 ovl17_80167688();
extern s32 ovl17_D_80167f0c;
void ovl17_80164e88(void *arg0, s32 arg1, s32 arg2) {
    u8 temp_a3;
    void *temp_s0;

    temp_s0 = (unsigned char *)(arg0) + 0x2B4;
    if ((*(u8 *)((s8 *)(temp_s0) + (0x1E))) != 0) {
        ovl17_8016753c();
        temp_a3 = (*(u8 *)((s8 *)(temp_s0) + (0x1D)));
        (*(s32 *)((s8 *)(arg0) + (4))) = (s32) (((*(u8 *)((s8 *)(temp_s0) + (0x1B))) << 0x10) + ((*(u8 *)((s8 *)(temp_s0) + (0x1C))) << 8) + temp_a3 + 0x01000000);
        ovl17_80162148(arg0, arg1, arg2, temp_a3);
        return;
    }
    if (!((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 1)) {
        ((s32 (*)(void *, s32, s32)) (&ovl17_D_80167f0c)[(*(u8 *)((s8 *)(arg0) + (6)))])(arg0, arg1, arg2);
        return;
    }
    ovl17_8016753c(arg0);
    ovl17_80167688(arg0, 0x2004, (func_80033604() & 1) + 1);
    (*(s8 *)((s8 *)(temp_s0) + (0x19))) = 1;
    (*(s32 *)((s8 *)(arg0) + (4))) = 0x01040000;
}
