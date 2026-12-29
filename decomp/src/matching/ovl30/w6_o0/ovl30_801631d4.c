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
    u8 pad0[0x19AA8];
    s32 unk19AA8;
    s32 unk19AAC;
    s32 unk19AB0;
    u8 pad1[0x1BE];
    s16 unk19C72;
} S_800c76b0;

extern s32 func_80032e74();
extern s32 func_80033604();
extern S_800c76b0 D_800c76b0;
void ovl30_801631d4(void *arg0) {
    if (((u32) (*(u32 *)((s8 *)(arg0) + (0x28C))) < 0x1194U) && (D_800c76b0.unk19C72 >= 0) && (func_80032e74(arg0, D_800c76b0.unk19AA8, D_800c76b0.unk19AB0, 0x400) != 0) && (((0x1558 >> (func_80033604() & 0xF)) & 1) || ((*(u8 *)((s8 *)(arg0) + (0x2C0))) != 0))) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 3;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
    }
}
