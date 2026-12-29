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
    u8 pad[0x19A78];
    u16 unk19A78;
} S_800c76b0;

extern s32 ovl27_80162930();
extern s32 ovl27_80162a14();
extern S_800c76b0 D_800c76b0;
void ovl27_8016289c(void *arg0, s32 arg1, s32 arg2) {
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        ovl27_80162930(arg0, arg1, arg2);
    } else {
        ovl27_80162a14(arg0, arg1, arg2);
    }
    (*(u8 *)((s8 *)(arg0) + (0x2C9))) = (*(u8 *)((s8 *)(arg0) + (6)));
    (*(u8 *)((s8 *)(arg0) + (0x2CA))) = (*(u8 *)((s8 *)(arg0) + (7)));
    if (((*(s16 *)((s8 *)(arg0) + (0x270))) == 1) || (D_800c76b0.unk19A78 & 0x10)) {
        (*(s16 *)((s8 *)(arg0) + (0x1F2))) = -1;
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x030A0000;
    }
}
