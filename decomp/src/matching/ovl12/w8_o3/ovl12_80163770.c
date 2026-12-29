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
    u8 pad0[0x19D3C];
    void *f_19D3C;
} GlobalC76B0;

extern void func_80032b5c();
extern void func_80032dbc();
extern s32 func_80089d54();
extern void ovl12_801664d8();
extern void ovl12_8016655c();
extern GlobalC76B0 D_800c76b0;
extern s32 D_800e1130;

void ovl12_80163770(void *arg0, s32 arg1, s32 arg2) {
    void *target;
    u8 tmp;

    if (*(u8 *)((u8 *)arg0 + 0x2C3) != 0) {
        target = D_800c76b0.f_19D3C;
    } else {
        target = &D_800e1130;
    }
    if (*(u8 *)((u8 *)arg0 + 6) == 0) {
        *(u8 *)((u8 *)arg0 + 6) = 1;
        *(s16 *)((u8 *)arg0 + 0x1E0) = 0x32;
        *(s32 *)((u8 *)arg0 + 0x1E8) = 0x09000300;
        *(u8 *)((u8 *)arg0 + 0x25C) &= ~2;
    }
    tmp = *(u8 *)((u8 *)arg0 + 0x1E9);
    if (tmp < 0xF) {
        if (tmp >= 8) {
            ovl12_8016655c(arg0, 0x20, 0x1E);
        }
        func_80032b5c(arg0, 0x800);
        func_80032dbc(arg0, *(s32 *)((u8 *)target + 0x28), *(s32 *)((u8 *)target + 0x30), 0x40);
    }
    if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
        *(s32 *)((u8 *)arg0 + 4) = 0x01020000;
    }
    ovl12_801664d8(arg0);
}
