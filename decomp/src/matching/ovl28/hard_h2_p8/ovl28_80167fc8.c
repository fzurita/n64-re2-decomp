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
    s32 unk_19A5C;
} GlobalC76B0;

extern s32 func_80032b5c();
extern s32 func_80077adc();
extern s32 func_80089d54();
extern GlobalC76B0 D_800c76b0;

void ovl28_80167fc8(void *arg0, s32 arg1, s32 arg2) {
    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case 0: {
        s32 v = 1 | (s32)(((u32)arg0 << 1) & 1U);
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x01060300;
        *(u8 *)((s8 *)arg0 + 6) = v;
        *(s16 *)((s8 *)arg0 + 0x1E0) = 0x320;
        *(s16 *)((s8 *)arg0 + 0x1E4) = 0;
        D_800c76b0.unk_19A5C |= 0x40;
        *(s8 *)((s8 *)arg0 + 0x25C) = v;
        *(u8 *)((s8 *)arg0 + 0x26F) |= 0x80;
        func_80077adc(0x04010001, (s8 *)arg0 + 0x28, v);
    }
    case 1:
        *(u8 *)((s8 *)arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x400);
        *(s16 *)((s8 *)arg0 + 0x1E0) -= 0x96;
        if (*(s16 *)((s8 *)arg0 + 0x1E0) < 0x12C) {
            *(s16 *)((s8 *)arg0 + 0x1E0) = 0x12C;
        }
        break;
    case 2:
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x02000300;
        *(u8 *)((s8 *)arg0 + 6) = 3;
    case 3:
        *(u8 *)((s8 *)arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x400);
        *(s16 *)((s8 *)arg0 + 0x1E0) -= 0x14;
        if (*(s16 *)((s8 *)arg0 + 0x1E0) < 0) {
            *(s16 *)((s8 *)arg0 + 0x1E0) = 0;
        }
        break;
    case 4:
        *(s32 *)((s8 *)arg0 + 4) = 0x01000000;
        *(s8 *)((s8 *)arg0 + 0x25C) = 1;
        *(u8 *)((s8 *)arg0 + 0x26F) &= 0x7F;
        D_800c76b0.unk_19A5C &= ~0x40;
        break;
    }
    func_80032b5c(arg0, 0x800);
}
