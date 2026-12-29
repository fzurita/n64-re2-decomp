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
    u8 pad0[0x28];
    s32 f28;
    u8 pad1[0x1F2 - 0x2C];
    s16 f1F2;
} S_800e1130;

extern s32 func_80032b5c();
extern s32 func_80032e74();
extern s32 func_800334c8();
extern s32 func_80033648();
extern s32 func_800653d0();
extern s32 func_8006568c();
extern f32 func_80077d18();
extern s32 func_80089d54();
extern s32 ovl30_80162ea8();
extern s32 ovl30_801631d4();
extern s32 ovl30_80164d9c();
extern s32 ovl30_80165e14();
extern S_800e1130 D_800e1130;
extern u16 ovl30_D_80167d80[];
void ovl30_80162c88(void *arg0, s32 arg1, s32 arg2) {
    S_800e1130 *p = &D_800e1130;
    s32 var_a3;
    s32 var_s1;
    u16 temp_v0;
    u16 temp_v1_2;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0;
        (*(s8 *)((s8 *)(arg0) + (0x2C0))) = 0;
        (*(u8 *)((s8 *)(arg0) + (0x2C1))) = 0U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) ((((*(u8 *)((s8 *)(arg0) + (0x2B4))) + 1) << 0x18) + 0xF00);
        (*(u8 *)((s8 *)(arg0) + (0x25C))) &= 0xFE;
    case 1:
        func_800653d0(arg0, &p->f28, 0, 0);
        var_a3 = 0x18;
        if ((u32) (*(u32 *)((s8 *)(arg0) + (0x28C))) >= 0x1389U) {
            var_a3 = 0x20;
        }
        if (p->f1F2 >= 0) {
            (*(u16 *)((s8 *)(arg0) + (0x66))) += func_80032e74(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), var_a3);
        }
        func_800334c8(arg0, arg1, arg2, 0);
        if ((u8) (*(u8 *)((s8 *)(arg0) + (0x2C1))) >= 0x15U) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 2U;
        }
        break;
    case 2:
        (*(u8 *)((s8 *)(arg0) + (6))) = 3U;
        {
            u8 idx = func_8006568c((*(s16 *)((s8 *)(arg0) + (0x2A))), (*(s16 *)((s8 *)(arg0) + (0x32))));
            temp_v1_2 = ovl30_D_80167d80[idx];
        }
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = 0x2DU;
        (*(u16 *)((s8 *)(arg0) + (0x2B6))) = temp_v1_2;
    case 3:
        func_800334c8(arg0, arg1, arg2, 0);
        var_s1 = 0;
        if ((ovl30_80165e14(arg0, 0x10) != 0) || (temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1, (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0, ((temp_v0 << 0x10) == 0))) {
            var_s1 = 1;
        }
        if (var_s1 != 0) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
            (*(u8 *)((s8 *)(arg0) + (0x2C1))) = 0U;
        }
        break;
    }
    func_80089d54(arg0, arg1, arg2, 0x100);
    func_80032b5c(arg0, 0);
    func_80033648(arg0);
    if (ovl30_80162ea8(arg0) == -1) {
        func_80077d18(0xA, arg0);
    }
    ovl30_801631d4(arg0);
    ovl30_80164d9c(arg0);
}
