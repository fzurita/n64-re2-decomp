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

extern s32 func_800068d0();
extern s32 func_80007f50();
extern s32 func_800082d0();
extern s32 D_80129e90;
extern s32 D_80129e94;
extern s32 D_8013a2f0;
extern s32 D_8013a340;
void func_80087cf8(s32 arg0) {
    void *temp_s0;

    func_800068d0(&D_8013a2f0, &D_80129e90, &D_8013a340);
    temp_s0 = (s32 *)((unsigned char *)&D_80129e94 + (arg0 * 0x68));
    if (func_800082d0(&D_8013a2f0, temp_s0, arg0) == 0) {
        func_80007f50(temp_s0);
        func_80007f50(temp_s0);
        func_80007f50(temp_s0);
    }
}
