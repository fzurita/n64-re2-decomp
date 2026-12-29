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
extern s32 func_80033604();
extern s32 func_800653d0();
extern s32 func_80065628();
extern s32 func_80089d54();
extern s32 ovl12_801664d8();
extern s32 ovl12_80166590();
extern s32 ovl12_80166b60();
extern s32 ovl12_80166bd4();
extern u8 ovl12_D_80166c88[];
void ovl12_80163d60(void *arg0, s32 arg1, s32 arg2) {
    s16 temp_v0;
    u16 temp_v0_2;
    void *temp_s1;

    temp_s1 = (unsigned char *)(arg0) + 0x2B4;
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(u8 *)((s8 *)(arg0) + (0x2B4))) = func_80065628();
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = (u16) (ovl12_D_80166c88[func_80033604() & 7] + 0x1E);
        (*(u16 *)((s8 *)(temp_s1) + (2))) = (u16) ((*(u16 *)((s8 *)(temp_s1) + (2))) + 0x12C);
    }
    ovl12_80166bd4(arg0);
    func_800653d0(arg0, 0, (*(u8 *)((s8 *)(arg0) + (0x2B4))), 1);
    temp_v0 = func_80032e74(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), (*(s16 *)((s8 *)(temp_s1) + (0xC))));
    (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + temp_v0);
    func_80032b5c(arg0, 0);
    temp_v0_2 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
    (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0_2;
    if ((temp_v0_2 << 0x10) == 0) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 2;
        (*(u16 *)((s8 *)(arg0) + (6))) = 0;
        (*(s8 *)((s8 *)(temp_s1) + (5))) = 0;
    }
    ovl12_80166590(arg0, temp_v0);
    func_80089d54(arg0, arg1, arg2, 0x100);
    ovl12_801664d8(arg0);
    ovl12_80166b60(arg0);
}
