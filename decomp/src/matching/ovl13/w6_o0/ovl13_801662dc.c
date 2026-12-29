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
    u8 pad0[0x19A84];
    s8 unk19A84;
    s8 unk19A85;
    s8 unk19A86;
    s8 unk19A87;
    u8 pad1[0x1EA];
    s16 unk19C72;
} S_800c76b0;

extern s32 func_80089d54();
extern void ovl13_80165c58();
extern S_800c76b0 D_800c76b0;
extern s32 D_800e1130;
void ovl13_801662dc(s32 arg0, s32 arg1, s32 arg2) {
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x700;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
    case 1:
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01000700;
            (*(u8 *)((s8 *)(arg0) + (6))) = 2U;
        }
        break;
    case 2:
        func_80089d54(arg0, arg1, arg2, 0x200);
        break;
    case 3:
        if (D_800c76b0.unk19C72 < 0) {
            D_800c76b0.unk19A84 = 3;
            D_800c76b0.unk19A85 = 0;
            D_800c76b0.unk19A86 = 0;
            D_800c76b0.unk19A87 = 0;
            return;
        }
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x02000700;
        (*(u8 *)((s8 *)(arg0) + (6))) = 4U;
    case 4:
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01000700;
            ovl13_80165c58((s32) &D_800e1130, 1, 0);
        }
        break;
    case 5:
        break;
    }
}
