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
    u8 pad0[0x19A78];
    u16 unk19A78;
    u8 pad1[0x19C72 - 0x19A7A];
    s16 unk19C72;
} S_800c76b0;

extern s32 func_800347b0();
extern s32 ovl26_80166584();
extern s32 ovl26_80166644();
extern s32 ovl26_80166978();
extern s32 ovl26_80166a44();
extern S_800c76b0 D_800c76b0;
extern s32 ovl26_D_80167268;
void ovl26_8016234c(s32 arg0, s32 arg1, s32 arg2) {
    u8 temp_v0;
    u8 temp_v0_2;
    u8 temp_v0_3;
    u8 temp_v0_4;
    u8 temp_v0_5;
    u8 temp_v0_6;
    void *temp_s0;

    temp_s0 = (u8 *)arg0 + 0x2B4;
    temp_v0 = (*(u8 *)((s8 *)(temp_s0) + (8)));
    if (temp_v0 != 0) {
        (*(u8 *)((s8 *)(temp_s0) + (8))) = (u8) (temp_v0 - 1);
    }
    temp_v0_2 = (*(u8 *)((s8 *)(temp_s0) + (9)));
    if (temp_v0_2 != 0) {
        (*(u8 *)((s8 *)(temp_s0) + (9))) = (u8) (temp_v0_2 - 1);
    }
    temp_v0_3 = (*(u8 *)((s8 *)(temp_s0) + (0xA)));
    if (temp_v0_3 != 0) {
        (*(u8 *)((s8 *)(temp_s0) + (0xA))) = (u8) (temp_v0_3 - 1);
    }
    temp_v0_4 = (*(u8 *)((s8 *)(temp_s0) + (0x22)));
    if (temp_v0_4 != 0) {
        (*(u8 *)((s8 *)(temp_s0) + (0x22))) = (u8) (temp_v0_4 - 1);
    }
    temp_v0_5 = (*(u8 *)((s8 *)(temp_s0) + (0x23)));
    if (temp_v0_5 != 0) {
        (*(u8 *)((s8 *)(temp_s0) + (0x23))) = (u8) (temp_v0_5 - 1);
    }
    temp_v0_6 = (*(u8 *)((s8 *)(temp_s0) + (0x1A)));
    if (temp_v0_6 != 0) {
        (*(u8 *)((s8 *)(temp_s0) + (0x1A))) = (u8) (temp_v0_6 - 1);
    }
    ovl26_80166644(arg0);
    ((s32 (*)(s32, s32, s32)) (&ovl26_D_80167268)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
    ovl26_80166a44(arg0);
    ovl26_80166584(arg0);
    func_800347b0(arg0, (s16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + ((*(u8 *)((s8 *)(arg0) + (0x2CD))) << 0xB)));
    ovl26_80166978(arg0);
    (*(u8 *)((s8 *)(arg0) + (0x2CA))) = (u8) (*(u8 *)((s8 *)(arg0) + (5)));
    (*(u8 *)((s8 *)(arg0) + (0x2CB))) = (u8) (*(u8 *)((s8 *)(arg0) + (6)));
    (*(u8 *)((s8 *)(arg0) + (0x2CC))) = (u8) (*(u8 *)((s8 *)(arg0) + (7)));
    if ((*(u8 *)((s8 *)(temp_s0) + (1))) != 0) {
        if ((*(s16 *)((s8 *)((*(s32 **)((s8 *)(temp_s0) + (0x1C)))) + (0x1F2))) < 0) {
            (*(u8 *)((s8 *)(temp_s0) + (1))) = 0U;
        }
    }
    if ((D_800c76b0.unk19A78 & 0x20) && (D_800c76b0.unk19C72 > 0)) {
        D_800c76b0.unk19A78 &= 0xFFDF;
    }
}
