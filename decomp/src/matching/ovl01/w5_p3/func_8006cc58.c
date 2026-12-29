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
    u8 pad[0x1C];
    u32 f1c;
} S6cc58;

void func_8006cc58(S6cc58 *arg0, s32 arg1) {
    u32 v = arg0->f1c;

    arg0->f1c = ((((s32)(v >> 16) + arg1) % 65535) << 16) | (((s32)(v & 0xFFFF) + arg1) % 65535);
}
