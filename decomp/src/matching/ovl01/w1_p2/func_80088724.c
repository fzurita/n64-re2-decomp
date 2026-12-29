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
    u8 f0;
    u8 pad1;
    s16 f2;
    s16 f4;
    u16 pad6;
    s32 f8;
    s32 fc;
} Unk88724;
extern void func_800885c0(void);
extern Unk88724 D_8012bcb0;
s32 func_80088724(s32 arg0, s32 arg1, s32 arg2) {
    if (arg1 != 0) {
        D_8012bcb0.f8 = arg0;
        D_8012bcb0.f2 = arg1;
        D_8012bcb0.fc = arg2;
        D_8012bcb0.f4 = 0;
        D_8012bcb0.f0 = 1;
        func_800885c0();
    }
    return 1;
}
