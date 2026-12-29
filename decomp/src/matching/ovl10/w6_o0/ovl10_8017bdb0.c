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
    u8 pad0[0x19AE6];
    u16 unk19AE6;
    u8 pad1[0x1CC];
    u8 *unk19CB4;
} S_800c76b0;

typedef struct {
    s16 f0;
    s16 f2;
    s16 f4;
    s16 f6;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    u16 f2C;
    s16 f2E;
    s32 f30;
    s16 f34;
    s16 f36;
    s32 f38;
    void *f3C;
} S_ovl10;

extern s32 ovl10_8017be6c();
extern s32 ovl10_8017c168();
extern s32 ovl10_8017c234();
extern s32 ovl10_8017c664();
extern S_800c76b0 D_800c76b0;
extern s32 ovl10_D_8017e530;
extern S_ovl10 ovl10_D_8017e700;
void ovl10_8017bdb0(void) {
    u8 *temp_a1;
    s32 *temp_a0;
    s32 rot;

    ovl10_D_8017e700.f28 = 0xBB8;
    ovl10_D_8017e700.f4 = 0;
    ovl10_D_8017e700.f30 = 0;
    ovl10_D_8017e700.f0 = 8;
    ovl10_D_8017e700.f36 = 1;
    ovl10_D_8017e700.f2E = 0x10;
    rot = D_800c76b0.unk19AE6;
    temp_a1 = D_800c76b0.unk19CB4 + 0x38;
    ovl10_D_8017e700.f3C = &ovl10_D_8017e530;
    ovl10_D_8017e700.f2C = (u16)rot;
    temp_a0 = &ovl10_D_8017e700.f8;
    temp_a0[2] = *(s32 *)(temp_a1 + 0x18) - 0x3E8;
    temp_a0[4] = *(s32 *)(temp_a1 + 0x14);
    temp_a0[6] = *(s32 *)(temp_a1 + 0x1C);
    temp_a0[5] = *(s32 *)(temp_a1 + 0x18) - 0x12C;
    ovl10_8017c234(temp_a0, temp_a1, rot);
    ovl10_8017be6c();
    ovl10_8017c168();
    ovl10_8017c664();
}
