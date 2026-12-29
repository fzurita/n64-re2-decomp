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
    u8 pad0[0x18538];
    u8 unk18538;
    u8 pad1[0x1571];
    s16 unk19AAA;
    u8 pad2[6];
    s16 unk19AB2;
} S_800c76b0;

extern s32 func_80032d14();
extern s32 func_80032ef4();
extern s32 func_80036c68();
extern S_800c76b0 D_800c76b0;
void ovl23_80164568(s32 arg0) {
    s32 var_v0;

    var_v0 = func_80032d14((s32) D_800c76b0.unk19AAA, (s32) D_800c76b0.unk19AB2, (s32) (*(s16 *)((s8 *)(arg0) + (0x2A))), (s32) (*(s16 *)((s8 *)(arg0) + (0x32))));
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        if (D_800c76b0.unk18538 != 0) {
            func_80036c68(arg0, 1, 3, 0);
        }
        func_80032ef4(arg0, (s16) var_v0, 8);
    }
}
