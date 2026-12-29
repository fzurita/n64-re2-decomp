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
extern void func_80037780();
extern void func_80082200();
void ovl21_801636e4(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s16 sp10[4];
    s32 temp_s3;

    temp_s3 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80082200(sp10, 0, 8);
    func_80037780((arg1 << 0x18) | (arg2 << 0x10) | arg3, (s32) (func_80033604() << 0x18) >> 0x14, temp_s3 + 0x38, sp10);
}
