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
    u8 pad[0x19A5C];
    s32 unk19A5C;
} S_800c76b0;

extern s32 func_80032b5c();
extern s32 func_800334c8();
extern f32 func_80077adc();
extern s32 func_80089d54();
extern S_800c76b0 D_800c76b0;
void ovl20_80167840(void *arg0, s32 arg1, s32 arg2) {
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) (((*(u8 *)((s8 *)(arg0) + (5))) << 0x18) + 0x300);
        D_800c76b0.unk19A5C |= 0x40;
        (*(s8 *)((s8 *)(arg0) + (0x25C))) = 1;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) |= 0x80;
        if ((*(u8 *)((s8 *)(arg0) + (5))) == 0) {
            func_80077adc(0x04000001, (unsigned char *)(arg0) + 0x28);
        } else {
            func_80077adc(0x04010001, (unsigned char *)(arg0) + 0x28);
        }

    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
            (*(s8 *)((s8 *)(arg0) + (0x25C))) = 0;
            (*(u8 *)((s8 *)(arg0) + (0x26F))) &= 0x7F;
            D_800c76b0.unk19A5C &= ~0x40;
        }
        func_80032b5c(arg0, 0);
        return;
    }
}
