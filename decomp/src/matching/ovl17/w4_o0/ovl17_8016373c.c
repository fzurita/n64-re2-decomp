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
extern s32 func_80089d54();
extern s32 ovl17_801669f8();
extern s32 ovl17_80167938();
extern u16 ovl17_D_80167df2;
void ovl17_8016373c(s32 arg0, s32 arg1, s32 arg2) {
    u16 temp_v0;
    void *temp_a2;

    temp_a2 = (*(s32 **)((s8 *)(arg0) + (0x2DC)));
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x02000300;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = 0x3CU;
        (*(u16 *)((s8 *)(arg0) + (0x1F6))) = func_80032e74(arg0, (*(s32 *)((s8 *)(temp_a2) + (0x28))), (*(s32 *)((s8 *)(temp_a2) + (0x30))), 0x40);
    }
    (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + (*(u16 *)((s8 *)(arg0) + (0x1F6))));
    func_80089d54(arg0, arg1, arg2, 0x400);
    ovl17_80167938(arg0);
    ovl17_801669f8(arg0, 1);
    (*(u16 *)((s8 *)(arg0) + (0x1E0))) += ovl17_D_80167df2;
    temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
    (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
    }
    if (!((*(s32 *)((s8 *)(arg0) + (0x1AC))) & 1)) {
        func_80032b5c(arg0, (s32) (*(s16 *)((s8 *)(arg0) + (0x2B6))));
    }
}
