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
    u8 pad[4];
    u8 f04;
} S80112968;

extern void func_8000c9e0(void *, s32, s32);
extern void func_8006b3dc(s32, s32, s32);
extern void func_8006b6b4(void);
extern void func_8006b8a0(void);
extern u8 D_80112781;
extern void (*D_801127d8)(void);
extern S80112968 D_80112968;
extern s32 D_80112a24;
extern volatile s32 D_801137d4;

void func_8006ba24(void) {
    func_8000c9e0(&D_80112a24, 0, 1);
    if (D_80112968.f04 == 0) {
        D_801137d4 = 0;
        func_8006b3dc(4, 0, 1);
        D_80112781 = 4;
        D_80112968.f04 = 1;
        if (D_801127d8 != NULL) {
            D_801127d8();
        }
        D_80112968.f04 = 4;
        if (D_801137d4 == 0) {
            D_80112968.f04 = 8;
        }
        D_80112781 = 0xA;
        func_8006b6b4();
        func_8006b8a0();
        func_8006b3dc(4, 0, 2);
    }
}
