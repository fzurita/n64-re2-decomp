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
extern s32 func_80033648();
extern s32 func_80089d54();
extern s32 ovl27_80163a30();
void ovl27_80162a14(void *arg0, s32 arg1, s32 arg2) {
    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x04000700;
        (*(s16 *)((s8 *)(arg0) + (0x66))) = 0x400;
        (*(u8 *)((s8 *)(arg0) + (0x2C5))) = 0U;
    }
    if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        (*(s8 *)((s8 *)(arg0) + (0x2BE))) = (s8) ((func_80033604() & 0xF) + 0x1E);
        (*(s16 *)((s8 *)(arg0) + (0x66))) = 0x800;
    }
    func_80033648(arg0);
    if ((*(*(s32 **)((s8 *)(arg0) + (0x214))) & 0x20000) && ((*(u8 *)((s8 *)(arg0) + (0x2C5))) == 0)) {
        (*(u8 *)((s8 *)(arg0) + (0x2C5))) = ovl27_80163a30(arg0, 1);
    }
}
