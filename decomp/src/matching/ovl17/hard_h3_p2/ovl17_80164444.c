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

extern s32 func_80033648();
extern s32 func_80089d54();
extern s32 ovl17_80162c2c();
extern s16 ovl17_801645e8();
extern s32 ovl17_80166c70();
extern s32 ovl17_80166f84();
extern s32 ovl17_801671ec();
void ovl17_80164444(void *arg0, s32 arg1, s32 arg2) {
    s16 temp_v0;
    s32 var_s0;
    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case 0:
        *(u8 *)((s8 *)arg0 + 6) = 1;
        *(u16 *)((s8 *)arg0 + 0x1F4) = 0x10;
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x01000300;
    case 1:
        temp_v0 = ovl17_80166f84(arg0, 0x40);
        ovl17_80166c70(arg0, temp_v0);
        if (temp_v0 == 0 || --(*(s16 *)((s8 *)arg0 + 0x1F4)) == 0) {
            *(u8 *)((s8 *)arg0 + 6) = 2;
            *(s32 *)((s8 *)arg0 + 0x1E8) = 0x0B000300;
            if ((*(u8 *)((s8 *)arg0 + 0x2D3) != 0 ? (u32)(*(s32 *)((s8 *)arg0 + 0x290) & 0x3FFFFFFF) : *(u32 *)((s8 *)arg0 + 0x28C)) < 0xBB8U) {
                var_s0 = 0x89;
            } else {
                var_s0 = 0x88;
            }
            ovl17_801671ec(arg0, var_s0, ovl17_801645e8(arg0));
        }
        func_80089d54(arg0, arg1, arg2, 0x400);
        break;
    case 2:
        if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
            *(s8 *)((s8 *)arg0 + 5) = 4;
            *(s16 *)((s8 *)arg0 + 6) = 0;
            *(s8 *)((s8 *)arg0 + 0x2CD) = 0;
        }
        break;
    case 3:
        if (ovl17_80162c2c(arg0, arg1, arg2) != 0) {
            *(s8 *)((s8 *)arg0 + 5) = 4;
            *(s16 *)((s8 *)arg0 + 6) = 0;
            *(s8 *)((s8 *)arg0 + 0x2CD) = 0;
        }
        break;
    }
    func_80033648(arg0);
}
