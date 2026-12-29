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
    u8 pad0[0x19CB4];
    void *unk_19CB4;
} GlobalC76B0;

extern s32 func_80032d14();
extern s32 func_80089d54();
extern GlobalC76B0 D_800c76b0;

void ovl33_801634b4(void *arg0, s32 arg1, s32 arg2) {
    void *s0;

    s0 = *(void **)((s8 *)arg0 + 0x234);
    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case 0:
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0;
        *(u8 *)((s8 *)arg0 + 6) = 1;
        *(s32 *)s0 |= 1;
        *(s16 *)((s8 *)arg0 + 0x68) = -0x20;
        *(s16 *)((s8 *)arg0 + 0x66) = 0;
        *(s16 *)((s8 *)arg0 + 0x64) = func_80032d14(
            *(s16 *)((s8 *)arg0 + 0x2E),
            (s16)-*(s16 *)((s8 *)arg0 + 0x32),
            *(s16 *)((s8 *)D_800c76b0.unk_19CB4 + 0x52),
            (s16)-*(s16 *)((s8 *)D_800c76b0.unk_19CB4 + 0x56));
    case 1:
        func_80089d54(arg0, arg1, arg2, 0x40);
        *(s16 *)((s8 *)s0 + 0x124) += 0x40;
        if (*(s16 *)((s8 *)s0 + 0x124) >= 0x801) {
            *(u8 *)((s8 *)arg0 + 6) = 2;
            *(s32 *)((s8 *)arg0 + 0x1E8) = 0x09001F00;
        }
        break;
    case 2:
        func_80089d54(arg0, arg1, arg2, 0x80);
        *(s16 *)((s8 *)s0 + 0x124) += 0x40;
        if (*(s16 *)((s8 *)s0 + 0x124) >= 0x1001) {
            *(s16 *)((s8 *)s0 + 0x124) = 0x1000;
            *(s32 *)((s8 *)arg0 + 4) = 0x01040000;
        }
        break;
    }
}
