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

extern s32 func_80036290();
extern s32 func_80036734();
extern s32 func_80040e58();
extern s32 func_800424ec();
extern s32 ovl32_D_8016731c;
extern s32 ovl32_D_80167388;
void ovl32_801655b4(void *arg0) {
    s32 pad[8];
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_s1_2;

    temp_s1 = (s32)((unsigned char *)(arg0) + 0x14);
    temp_s0 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80040e58((unsigned char *)(arg0) + 0x64, temp_s1);
    temp_s1_2 = temp_s0 + 0x38;
    func_800424ec(temp_s1, temp_s0 + 8, temp_s1_2);
    func_800424ec(temp_s1_2, temp_s0 + 0x180, temp_s0 + 0x1B0);
    func_800424ec(temp_s1_2, temp_s0 + 0x2F8, temp_s0 + 0x328);
    func_800424ec(temp_s1_2, temp_s0 + 0x470, temp_s0 + 0x4A0);
    func_80036290(arg0, temp_s0, &ovl32_D_8016731c);
    func_80036290(arg0, temp_s0, &ovl32_D_80167388);
    func_80036734(arg0, temp_s0);
}
