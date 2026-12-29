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
    u8 pad[0x215F8];
    s16 unk215F8;
    s16 unk215FA;
} S_800c76b0;

extern void func_80083758(void *, s32);
extern s32 func_80091738(s32, s32);
extern S_800c76b0 D_800c76b0;
extern s32 D_800e8d94;
extern s32 D_800e8d98;
void func_8008c194(void) {
    s32 var_a2;

    var_a2 = 0;
    switch (D_800c76b0.unk215F8) {
    case 0:
        break;
    case 1:
        var_a2 = 0x1E;
        break;
    case 2:
        var_a2 = 0x3A;
        break;
    case 3:
        var_a2 = 0x48;
        break;
    case 4:
        var_a2 = 0x59;
        break;
    case 5:
        var_a2 = 0x63;
        break;
    case 6:
        var_a2 = 0x7B;
        break;
    }
    var_a2 += D_800c76b0.unk215FA;
    func_80083758(&D_800e8d98, var_a2);
    func_80083758(&D_800e8d94, func_80091738(D_800c76b0.unk215F8, D_800c76b0.unk215FA));
}
