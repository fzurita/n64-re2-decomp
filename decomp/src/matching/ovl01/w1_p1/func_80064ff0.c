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
    u8 pad[0x18280];
    s32 unk18280;
} S_800c76b0;
extern void func_8004cd88(s32);
extern void func_8009be80(void);
extern s32 D_800c52d8;
extern S_800c76b0 D_800c76b0;
void func_80064ff0(void) {
    func_8009be80();
    D_800c76b0.unk18280 = D_800c52d8;
    func_8004cd88(1);
}
