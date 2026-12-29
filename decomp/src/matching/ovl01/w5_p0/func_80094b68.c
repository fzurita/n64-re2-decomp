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
    u8 f0;
    u8 f1;
    u8 pad2[0x17];
    u8 f19;
} S_8012bf98;

extern s32 func_8008c3a0(void);
extern void func_80095c34(void);
extern void func_800969a4(void);
extern void func_80096d90(void);
extern void func_80096f68(s32);
extern void func_80097174(void);
extern void func_800978a4(void);
extern void func_80097c4c(void);
extern void func_800981d8(s32);
extern void func_800988a4(s32);
extern S_8012bf98 D_8012bf98;
extern void (*D_8012fe08[])(void);

void func_80094b68(void) {
    D_8012fe08[D_8012bf98.f1]();
    if (D_8012bf98.f19 == 0) {
        func_80096d90();
        func_800978a4();
        func_80097c4c();
        func_800981d8(func_8008c3a0());
        func_800969a4();
        func_80096f68(0);
        func_80097174();
        func_80095c34();
        func_800988a4(1);
    }
}
