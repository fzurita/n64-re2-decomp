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
    u8 pad0[2];
    u16 f02;
    s32 f04[4];
    s32 f14[4];
    u8 f24[4];
    s8 f28;
    u8 pad1[0x3C - 0x29];
} S79194;

extern void func_800a1f84(s32);
extern u8 func_800a21a8(s32);
extern S79194 D_8011a37c[];

void func_80079194(s16 arg0) {
    s32 i = 0;

    if (D_8011a37c[arg0].f28 != 0) {
        do {
            if (D_8011a37c[arg0].f14[i] == 0) {
                return;
            }
            if (D_8011a37c[arg0].f28 == -2) {
                if (func_800a21a8(D_8011a37c[arg0].f04[i]) != 0) {
                    func_800a1f84(D_8011a37c[arg0].f04[i]);
                }
            }
            D_8011a37c[arg0].f28 = -1;
            i++;
        } while (i < 4);
    }
}
