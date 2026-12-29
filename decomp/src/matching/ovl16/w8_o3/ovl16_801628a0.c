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
    s32 f_19A78;
    u8 pad1[0x19A85 - 0x19A7C];
    u8 f_19A85;
    u8 pad2[0x19C72 - 0x19A86];
    s16 f_19C72;
    u8 pad3[0x19D38 - 0x19C74];
    s32 *f_19D38[2];
} GlobalC76B0;

typedef struct {
    u8 pad0[0x19A7A];
    u16 f_19A7A;
} GlobalC76B0_H;

extern u32 func_80036ea0();
extern GlobalC76B0 D_800c76b0;
extern s32 D_800e1130;

s32 *ovl16_801628a0(void *arg0) {
    if (D_800c76b0.f_19C72 < 0) {
        return NULL;
    }
    if (*(u8 *)((u8 *)arg0 + 4) == 7) {
        *(s8 *)((u8 *)arg0 + 0x2B5) = 0;
        return NULL;
    }
    if (*(u16 *)((u8 *)arg0 + 0x2C8) & 1) {
        *(s8 *)((u8 *)arg0 + 0x2B5) = 1;
        return &D_800e1130;
    }
    if (*(u8 *)((u8 *)arg0 + 0xD) < 2) {
        *(s8 *)((u8 *)arg0 + 0x2B5) = 2;
        return D_800c76b0.f_19D38[*(u8 *)((u8 *)arg0 + 0xD)];
    }
    switch (func_80036ea0(*(s32 *)((u8 *)arg0 + 0x28C), 0xBB8, 0x1388, 0x1B58)) {
    case 0:
        if (D_800c76b0.f_19A85 != 0) {
            *(s8 *)((u8 *)arg0 + 0x2B5) = 2;
            return &D_800e1130;
        }
        break;
    case 1:
        if (D_800c76b0.f_19A78 & 0x17) {
            *(s8 *)((u8 *)arg0 + 0x2B5) = 2;
            return &D_800e1130;
        }
        break;
    case 2:
    case 3:
        if (((GlobalC76B0_H *)&D_800c76b0)->f_19A7A & 5) {
            *(s8 *)((u8 *)arg0 + 0x2B5) = 2;
            return &D_800e1130;
        }
        break;
    }
    return NULL;
}
