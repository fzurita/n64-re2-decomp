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
    s8 f2;
    u8 f3;
    s16 f4;
    s16 f6;
} Entry8;

extern void func_80078fc0(s8);
extern void func_80079194(s8);
extern void func_80079344(s8, s16, s16);
extern s16 func_80079418(s8, s32);
extern s32 D_80119d84;
extern Entry8 D_80119ee4[3];

void func_800788ac(s32 arg0) {
    s32 i = 3;

    do {
        i--;
        if (arg0 != 0) {
            if (D_80119ee4[i].f0 == 5) {
                func_80079344(D_80119ee4[i].f2, D_80119ee4[i].f4, D_80119ee4[i].f4);
                if (D_80119d84 != 0) {
                    func_80078fc0(D_80119ee4[i].f2);
                }
                D_80119ee4[i].f0 = 1;
            }
        } else {
            if (D_80119ee4[i].f0 == 1 && func_80079418(D_80119ee4[i].f2, 0) != 0) {
                func_80079344(D_80119ee4[i].f2, 0, 0);
                func_80079194(D_80119ee4[i].f2);
                D_80119ee4[i].f0 = 5;
            }
        }
    } while (i != 0);
}
