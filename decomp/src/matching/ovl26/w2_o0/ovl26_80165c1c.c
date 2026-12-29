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

extern s32 func_80033604();
extern s32 ovl26_8016561c();
extern s32 ovl26_801656c0();
extern s32 ovl26_80166b98();
extern u8 ovl26_D_80167230[];
void ovl26_80165c1c(void *arg0) {
    u32 var_a0;
    void *temp_s2;
    u8 *p;

    temp_s2 = (unsigned char *)(arg0) + 0x2B4;
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        ovl26_8016561c();
        ovl26_80166b98(arg0, ovl26_D_80167230[func_80033604() & 0xF], 0xA);
        ovl26_80166b98(arg0, ovl26_D_80167230[func_80033604() & 0xF], 0xA);
        ovl26_80166b98(arg0, ovl26_D_80167230[func_80033604() & 0xF], 0xA);
        (*(s8 *)((s8 *)(arg0) + (0x25D))) = 0;
        (*(s8 *)((s8 *)(temp_s2) + (0x24))) = 0x2D;
        (*(s8 *)((s8 *)(temp_s2) + (0xD))) = 7;
        (*(s8 *)((s8 *)(temp_s2) + (0xF))) = 3;
        for (var_a0 = 0; var_a0 < 0x1AU; var_a0++) {
            p = (*(u8 **)((s8 *)(arg0) + (0x234))) + var_a0 * 0x178;
            (*(s32 *)(p + 0x60)) = 0x3F3F3F;
        }
    } else {
        ovl26_801656c0(arg0);
    }
    (*(s16 *)((s8 *)(temp_s2) + (0x20))) = 1;
}
