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
    u8 pad[0x19E80];
    void (*f19e80[28])(void);
} S7a754G;

extern void func_80079470(void);
extern S7a754G D_800c76b0;

void func_8007a754(void) {
    D_800c76b0.f19e80[0] = func_80079470;
    D_800c76b0.f19e80[1] = func_80079470;
    D_800c76b0.f19e80[2] = func_80079470;
    D_800c76b0.f19e80[3] = func_80079470;
    D_800c76b0.f19e80[4] = func_80079470;
    D_800c76b0.f19e80[5] = func_80079470;
    D_800c76b0.f19e80[6] = func_80079470;
    D_800c76b0.f19e80[7] = func_80079470;
    D_800c76b0.f19e80[8] = func_80079470;
    D_800c76b0.f19e80[9] = func_80079470;
    D_800c76b0.f19e80[10] = func_80079470;
    D_800c76b0.f19e80[11] = func_80079470;
    D_800c76b0.f19e80[12] = func_80079470;
    D_800c76b0.f19e80[13] = func_80079470;
    D_800c76b0.f19e80[14] = func_80079470;
    D_800c76b0.f19e80[15] = func_80079470;
    D_800c76b0.f19e80[16] = func_80079470;
    D_800c76b0.f19e80[17] = func_80079470;
    D_800c76b0.f19e80[18] = func_80079470;
    D_800c76b0.f19e80[19] = func_80079470;
    D_800c76b0.f19e80[20] = func_80079470;
    D_800c76b0.f19e80[21] = func_80079470;
    D_800c76b0.f19e80[22] = func_80079470;
    D_800c76b0.f19e80[23] = func_80079470;
    D_800c76b0.f19e80[24] = func_80079470;
    D_800c76b0.f19e80[25] = func_80079470;
    D_800c76b0.f19e80[26] = func_80079470;
    D_800c76b0.f19e80[27] = func_80079470;
}
