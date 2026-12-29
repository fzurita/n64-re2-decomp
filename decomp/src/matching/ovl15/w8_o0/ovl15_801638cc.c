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
    u8 pad0[0x19A5C];
    s32 unk19A5C;
    u8 pad1[0x212];
    s16 unk19C72;
    u8 pad2[0x7988];
    s16 unk215FC;
} S_800c76b0;

extern s32 func_80033604();
extern S_800c76b0 D_800c76b0;
void ovl15_801638cc(void *arg0) {
    if ((*(s16 *)((s8 *)(arg0) + (0x1F2))) < 0x61A8) {
        (*(u16 *)((s8 *)(arg0) + (0x2B4))) |= 0x20;
    }
    if (D_800c76b0.unk19C72 >= 0) {
        if ((*(u8 *)((s8 *)(arg0) + (0x2C2))) == 7) {
            if ((*(u8 *)((s8 *)(arg0) + (0x2CC))) != 1) {
                (*(s8 *)((s8 *)(arg0) + (0x26E))) = 1;
                return;
            }
            (*(s8 *)((s8 *)(arg0) + (0x26E))) = 0;
            return;
        }
        if (((*(u16 *)((s8 *)(arg0) + (0x2B4))) & 0x10) && (D_800c76b0.unk215FC == 8) && ((*(s16 *)((s8 *)(arg0) + (0x1F2))) < 0x61A8)) {
            if (D_800c76b0.unk19A5C & 0x40000000) {
                (*(s16 *)((s8 *)(arg0) + (0x2C4))) = 0;
                (*(s16 *)((s8 *)(arg0) + (0x2C6))) = 0;
                (*(s8 *)((s8 *)(arg0) + (0x2C0))) = 0;
                (*(s8 *)((s8 *)(arg0) + (0x26E))) = 3;
            } else {
                (*(s8 *)((s8 *)(arg0) + (0x2C0))) = 0;
                (*(s8 *)((s8 *)(arg0) + (0x26E))) = 2;
            }
            return;
        }
        if ((*(s8 *)((s8 *)(arg0) + (0x2C1))) == 0) {
            if ((*(u8 *)((s8 *)(arg0) + (0x2CA))) == 0) {
                if ((func_80033604() & 3) == 0) {
                    (*(s8 *)((s8 *)(arg0) + (0x26E))) = 4;
                    (*(u8 *)((s8 *)(arg0) + (0x2CA))) = (func_80033604() & 0x3F) + 0x78;
                    return;
                }
            }
        }
    }
    (*(s8 *)((s8 *)(arg0) + (0x26E))) = 0;
}
