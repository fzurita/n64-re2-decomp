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
    s32 f_0x0;
    s32 f_0x4;
    s32 f_0x8;
    s32 f_0xC;
    s32 f_0x10;
    s32 f_0x14;
    s32 f_0x18;
    s32 f_0x1C;
    s32 f_0x20;
    s32 f_0x24;
} S_28;

extern void func_80025d80(S_28 *);
extern S_28 D_800c4f80[];
extern s32 D_800c7640;
extern s32 D_800c764c;
extern s32 D_800c7650;
extern s32 D_800c7654;
extern s32 D_800c7658;
extern s32 D_800c765c;
extern s32 D_800c7660;
extern s32 D_800c7664;
extern s32 D_800c7668;
extern s32 D_800c766c;
extern s32 D_800c7670;
void func_80025dbc(void) {
    S_28 *base = D_800c4f80;
    S_28 *temp_v0;

    temp_v0 = &base[D_800c7640];
    temp_v0->f_0x0 = D_800c764c;
    temp_v0->f_0x4 = D_800c7650;
    temp_v0->f_0x8 = D_800c7654;
    temp_v0->f_0xC = D_800c7658;
    temp_v0->f_0x10 = D_800c765c;
    temp_v0->f_0x14 = D_800c7660;
    temp_v0->f_0x18 = D_800c7664;
    temp_v0->f_0x1C = D_800c7668;
    temp_v0->f_0x20 = D_800c766c;
    temp_v0->f_0x24 = D_800c7670;
    func_80025d80(base);
}
