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
    u8 pad[8];
    u16 unk8;
    u16 unkA;
} Ovl15Item;

extern s32 func_80033604();
extern s32 func_80037780();
extern Ovl15Item ovl15_D_80166254[];
extern Ovl15Item *ovl15_D_8016636c;

void ovl15_80165cb8(void *arg0) {
    s32 temp_s0;
    s32 temp_s3;

    temp_s3 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    if ((*(u8 *)((s8 *)(arg0) + (0x2CD))) == 0) {
        ovl15_D_8016636c = ovl15_D_80166254;
        (*(void (**)(void *))((s8 *)(arg0) + (0x2D0))) = ovl15_80165cb8;
        (*(u8 *)((s8 *)(arg0) + (0x2CD))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x2CD))) + 1);
        return;
    }
    do {
        if (!(ovl15_D_8016636c->unkA & 2)) {
            temp_s0 = temp_s3 + (ovl15_D_8016636c->unk8 * 0x178) + 0x38;
            func_80037780((((func_80033604() & 0xFF) * 2) + 0x1800) | 0x06000000, 0, temp_s0, ovl15_D_8016636c);
        }
    } while ((ovl15_D_8016636c++)->unkA & 1);
    if ((*(u8 *)((s8 *)(arg0) + (0x2CD))) == 0x18) {
        (*(void (**)(void *))((s8 *)(arg0) + (0x2D0))) = NULL;
    }
    (*(u8 *)((s8 *)(arg0) + (0x2CD))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x2CD))) + 1);
}
