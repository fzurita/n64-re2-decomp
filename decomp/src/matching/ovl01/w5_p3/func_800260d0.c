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
    u8 pad[0x1825C];
    s16 f1825c;
} S260d0;

extern void func_800274e4(s32, s32);
extern void func_80027874(void);
extern void func_8004c9d4(void);
extern void func_8004cca8(s32, s32);
extern void func_8004ce14(s32);
extern void func_8006bb0c(s32);
extern void func_8006bc40(s32);
extern void func_80075c78(void);
extern void func_80075c9c(void);
extern void func_8008456c(void);
extern volatile s32 D_80012820;
extern S260d0 D_800c76b0;
extern u8 D_800e923d;

void func_800260d0(void) {
    D_800c76b0.f1825c = 0;
    func_8006bc40(0);
    func_8006bb0c(0);
    func_800274e4(2, 1);
    func_8004ce14(0);
    func_8004ce14(1);
    func_80075c9c();
    func_80075c78();
    func_80027874();
    D_800e923d = 0;
    func_8004c9d4();
    func_8008456c();
    D_80012820 = 0;
    func_8004cca8(0, 1);
}
