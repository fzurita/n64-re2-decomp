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
    u8 pad0[0x19AA8];
    s32 f_19AA8;
    s32 f_19AAC;
    s32 f_19AB0;
    u8 pad1[0x19CEF - 0x19AB4];
    u8 f_19CEF;
} GlobalC76B0;

extern void func_80032bd8();
extern void func_80032dbc();
extern s32 func_80033604();
extern void func_80089d54();
extern GlobalC76B0 D_800c76b0;

void ovl19_801626fc(void *arg0, s32 arg1, s32 arg2) {
    switch (*(u8 *)((u8 *)arg0 + 6)) {
    case 0:
        *(s32 *)((u8 *)arg0 + 0x1E8) = 0x02000300;
        *(u8 *)((u8 *)arg0 + 6) = 1;
        *(s16 *)((u8 *)arg0 + 0x1E2) = -0xB4;
        *(s16 *)((u8 *)arg0 + 0x1E0) += 0xC8;
        if (*(s16 *)((u8 *)arg0 + 0x1E0) > 0x12C) {
            *(s16 *)((u8 *)arg0 + 0x1E0) = 0x12C;
        }
        *(s16 *)((u8 *)arg0 + 0x1F4) = 0;
        *(s16 *)((u8 *)arg0 + 0x1F6) = 0;
    case 1:
        func_80032dbc(arg0, D_800c76b0.f_19AA8, D_800c76b0.f_19AB0, 0x28);
        func_80089d54(arg0, arg1, arg2, 0x200);
        func_80032bd8(arg0, 0, 0);
        *(s16 *)((u8 *)arg0 + 0x1E2) += *(s16 *)((u8 *)arg0 + 0x1F4) * 0xF;
        if (*(s16 *)((u8 *)arg0 + 0x1E2) > 0 && *(s16 *)((u8 *)arg0 + 0x1F6) == 0) {
            *(s16 *)((u8 *)arg0 + 0x1F6) = 1;
            *(s32 *)((u8 *)arg0 + 0x1E8) = 0x03000700;
        }
        *(s16 *)((u8 *)arg0 + 0x1F4) += 1;
        if (*(s16 *)((u8 *)arg0 + 0x25E) < *(s32 *)((u8 *)arg0 + 0x2C)) {
            *(s32 *)((u8 *)arg0 + 0x2C) = *(s16 *)((u8 *)arg0 + 0x25E);
            *(s32 *)((u8 *)arg0 + 4) = 0x01010000;
            *(s16 *)((u8 *)arg0 + 0x1E0) -= 0x96;
            if (func_80033604() & 1) {
                *(s32 *)((u8 *)arg0 + 4) = 0x01070000;
            }
        }
        if (*(u32 *)((u8 *)arg0 + 0x28C) < 0x2BCU && D_800c76b0.f_19CEF == 0) {
            *(s32 *)((u8 *)arg0 + 4) = 0x01040000;
        }
        break;
    }
}
