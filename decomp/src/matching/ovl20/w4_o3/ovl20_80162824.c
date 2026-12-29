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
    u8 pad[0x19AA8];
    s32 unk19AA8;
    s32 unk19AAC;
    s32 unk19AB0;
} S_800c76b0;

extern s32 func_80032e74();
extern S_800c76b0 D_800c76b0;
void ovl20_80162824(void *arg0) {
    func_80032e74(arg0, D_800c76b0.unk19AA8, D_800c76b0.unk19AB0, 0x400);
    func_80032e74(arg0, D_800c76b0.unk19AA8, D_800c76b0.unk19AB0, 0x320);
    (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
}
