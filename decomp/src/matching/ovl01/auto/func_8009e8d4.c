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

extern s16 D_80132738;
extern s32 D_80132740;
extern s32 D_80132748;
void func_8009e8d4(s8 arg0, u8 arg1) {
    s32 var_v1;
    u32 var_a2;

    var_v1 = D_80132748;
    var_a2 = 0;
    do {
        if (((u32) D_80132740 >> var_a2) & 1) {
            (*(s8 *)(var_v1)) = arg0;
        } else if (arg1) {
            (*(s8 *)(var_v1)) = 0;
        }
        if ((*(u8 *)((s8 *)(var_v1) + (1))) & 0x10) {
            (*(s8 *)(var_v1)) = 0;
        }
        var_a2 += 1;
        var_v1 += 0xC;
    } while (var_a2 < (u32) D_80132738);
}
