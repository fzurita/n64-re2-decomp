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
    u8 pad0[0x30];
    u32 f30;
    u8 pad34[0x10];
    u32 f44;
} S_arg0;

void func_8006cccc(S_arg0 *arg0, s32 arg1) {
    u32 tmp;

    tmp = arg0->f30;
    arg0->f30 = ((((s32)(tmp >> 16) + arg1) % 65535) << 16) | (((s32)(tmp & 0xFFFF) + arg1) % 65535);
    tmp = arg0->f44;
    arg0->f44 = ((((s32)(tmp >> 16) + arg1) % 65535) << 16) | (((s32)(tmp & 0xFFFF) + arg1) % 65535);
}
