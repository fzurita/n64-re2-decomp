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

extern void func_8004c910(void);
extern void func_8004c9d4(void);
extern s32 D_800fe288[];

void func_8004c94c(void) {
    s32 *var_v0_2;
    s32 *var_v1;
    s32 var_a0;
    s32 var_a1;
    s32 var_v0;

    var_v0 = 0x10;
    do {
        var_v0 -= 1;
    } while (var_v0 != 0);
    var_v0_2 = D_800fe288;
    var_v1 = D_800fe288 + 0xA00;
    var_a0 = 0x200;
    var_a1 = 0x800;
    do {
        var_v0_2[0] = 0x04000000;
        var_v0_2[1] = 0x64808080;
        var_v0_2 += 5;
        var_a0 -= 1;
    } while (var_a0 != 0);
    do {
        var_v1[0] = 0x03000000;
        var_v1[1] = 0x74808080;
        var_v1 += 4;
        var_a1 -= 1;
    } while (var_a1 != 0);
    func_8004c910();
    func_8004c9d4();
}
