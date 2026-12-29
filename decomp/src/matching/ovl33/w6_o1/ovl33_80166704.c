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
extern s32 func_80032d14(s32, s32, s32, s32);
typedef struct { u8 pad0[0x2E]; s16 f2E; u8 pad30[2]; u16 f32; u8 pad34[0x30]; u16 f64; } Obj;
void ovl33_80166704(Obj *arg0, s16 arg1, s32 arg2, s32 arg3) {
    s32 target;
    s32 diff;
    u16 cur;

    target = func_80032d14(arg0->f2E, (s16)(-arg0->f32), arg1, (s16)(-arg2));
    cur = arg0->f64;
    diff = (arg3 + (target - cur)) & 0xFFF;
    if (diff < ((s16)arg3 * 2)) {
        arg0->f64 = target;
    } else {
        arg0->f64 = cur - arg3;
        if ((u32)diff < 0x801U) {
            s32 d = arg3 * 2;
            arg0->f64 = (cur - arg3) + d;
            if (d & 1) {
                arg0->f64 = (u16)(arg3 ^ (arg3 >> 1) ^ (arg3 >> 2));
            }
        }
    }
}
