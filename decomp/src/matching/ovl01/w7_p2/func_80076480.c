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
    u8 pad[0x20F6F];
    u8 f20f6f;
} S76480C76b0;

extern void func_80004cfc(u32, s32, s32, void *);
extern void func_8004cd88(s32);
extern s8 func_800752dc(u32, s32, s32);
extern void func_80075608(s32, s32);
extern s32 D_800b9a44;
extern s32 D_800c52dc;
extern S76480C76b0 D_800c76b0;
extern u16 D_80116ed8[];
extern u16 D_80116f68[];
extern s32 D_80116ff8[];
extern s8 D_80119ea8[];
extern s32 D_80119ed8[1];
extern s32 D_8011a294[];

void func_80076480(void) {
    u8 idx = D_800c76b0.f20f6f;

    if (idx != 0xFF) {
        D_80119ed8[0] = (D_800c52dc + 0x3310) & ~0xF;
        func_80004cfc(D_80116f68[idx], D_80119ed8[0], 1, &D_800b9a44);
        func_8004cd88(1);
        if (D_80119ea8[3] >= 0) {
            func_80075608(7, 1);
            D_80119ea8[3] = -1;
        }
        do {
            D_80119ea8[3] = func_800752dc(D_80116ed8[idx], 7, 1);
            D_8011a294[3] = D_80116ff8[idx];
        } while (D_80119ea8[3] == -1);
    }
}
