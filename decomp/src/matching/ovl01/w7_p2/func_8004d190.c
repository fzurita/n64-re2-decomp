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

extern void func_80000518(void);
extern void func_8006cb94(void);
extern void func_80088910(void);
extern void func_8008af6c(void);
extern u32 D_80000318;
extern u32 D_8010b6e0;
extern u32 D_8010b6e4;
extern u32 D_8010b6e8;
extern u32 D_8010b6ec;
extern u32 D_8010b6f0;
extern u32 D_8010b6f4;
extern u32 D_8010b6f8;
extern u32 D_8010b6fc;
extern s32 D_801137f0;
extern s32 D_801137f4;
extern u8 D_801899f0[];

void func_8004d190(void) {
    u32 sz;

    if (D_80000318 > 0x400000U) {
        D_801137f0 = 640;
        D_801137f4 = 480;
        D_8010b6e0 = 0x8076A000;
        D_8010b6f8 = 0x806D4000;
        D_8010b6e4 = 0x8063E000;
        D_8010b6f0 = 0x8063E000;
        D_8010b6fc = (u32)D_801899f0;
        if (D_8010b6fc & 0x3F) {
            D_8010b6fc = (D_8010b6fc + 0x3F) & ~0x3F;
        }
        D_8010b6e8 = D_8010b6fc + 0x96000;
        D_8010b6ec = D_8010b6e8 + 0x96000;
        D_8010b6f4 = D_8010b6ec + 0x96000;
    } else {
        sz = 0x25800;
        D_801137f0 = 320;
        D_801137f4 = 240;
        D_8010b6e0 = 0x803DA800;
        D_8010b6f8 = 0x803B5000;
        D_8010b6e4 = 0x8038F800;
        D_8010b6f0 = 0x8038F800;
        D_8010b6fc = (u32)D_801899f0;
        if (D_8010b6fc & 0x3F) {
            D_8010b6fc = (D_8010b6fc + 0x3F) & ~0x3F;
        }
        D_8010b6ec = 0;
        D_8010b6e8 = D_8010b6fc + sz;
        D_8010b6f4 = D_8010b6e8 + sz;
    }
    func_8008af6c();
    func_80088910();
    func_8006cb94();
    func_80000518();
}
