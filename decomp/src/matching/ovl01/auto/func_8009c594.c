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

extern s32 func_8002767c();
extern s32 func_8009e8d4();
extern s16 D_800e9184;
extern u8 D_80119e70;
extern u8 D_8013272c;
extern s16 D_80132738;
extern u16 D_8013273a;
extern u16 D_8013273c;
extern u16 D_8013273e;
extern s32 D_80132740;
extern s32 D_80132744;
extern s32 D_80132748;
void func_8009c594(void) {
    s32 var_v1;
    u32 var_a0;

    var_v1 = D_80132748;
    var_a0 = 0;
    do {
        if ((*(u8 *)((s8 *)(var_v1) + (1))) & 0x10) {
            (*(s8 *)(var_v1)) = 0;
        }
        var_a0 += 1;
        var_v1 += 0xC;
    } while (var_a0 < (u32) D_80132738);
    if (D_8013272c == 1) {
        D_80132744 = 0;
        if ((D_80119e70 == 0) && ((func_8002767c(0) != 0) || (D_800e9184 == 0x7FFF))) {
            D_80132740 = 0;
            func_8009e8d4(0, 1);
            D_8013272c = 2;
            D_8013273a = 0x5A;
            D_8013273c = D_8013273e;
        }
    }
}
