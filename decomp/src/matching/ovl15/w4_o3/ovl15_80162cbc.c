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
    u8 pad[0x19C72];
    s16 unk19C72;
} S_800c76b0;

extern s32 func_80036c68();
extern s32 ovl15_80162d84();
extern S_800c76b0 D_800c76b0;
void ovl15_80162cbc(void *arg0) {
    s32 var_v0;
    u16 temp_a0;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        ovl15_80162d84(arg0);
        (*(u8 *)((s8 *)(arg0) + (0x2CA))) = 0xFF;
        func_80036c68(arg0, 0, 0x20, 0);
        (*(u16 *)((s8 *)(arg0) + (0x2B4))) |= 0x10;
        if ((u8) (*(u8 *)((s8 *)(arg0) + (0x1E9))) >= 0x43U) {
            (*(u8 *)((s8 *)(arg0) + (6))) += 1;
            return;
        }
        return;
    case 1:
        temp_a0 = ((*(u16 *)((s8 *)(arg0) + (0x2B4))) | 2) & 0xFFEF;
        (*(u16 *)((s8 *)(arg0) + (0x2B4))) = temp_a0;
        if (D_800c76b0.unk19C72 < 0) {
            var_v0 = 0x01060000;
        } else {
            (*(u16 *)((s8 *)(arg0) + (0x2B4))) = (u16) (temp_a0 | 4);
            var_v0 = 0x01040000;
        }
        (*(s32 *)((s8 *)(arg0) + (4))) = var_v0;
        break;
    }
}
