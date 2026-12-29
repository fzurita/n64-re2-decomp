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
    u8 pad[0x48];
    s32 f48;
    s32 f4C;
} Sub;

typedef struct {
    u8 pad[0x1827C];
    Sub *f1827C;
} S_800c76b0;

typedef struct {
    u8 pad[0x145C];
    s32 f145C;
    u8 pad2[4];
    s8 f1464;
} S_80113ad0;

extern void func_8006d120(void);
extern void func_8006d284(void);
extern void func_8006d334(void);
extern void func_8006d458(void);
extern void func_8006d628(s32, s32);
extern void func_8006d718(void);
extern void func_8006d7a4(void);
extern void func_8006d7ac(void);
extern void func_8006da14(void);
extern S_800c76b0 D_800c76b0;
extern S_80113ad0 D_80113ad0;

void func_8006d8f0(void) {
    func_8006d284();
    func_8006d334();
    func_8006d458();
    D_80113ad0.f1464 = 0;
    D_80113ad0.f145C = D_800c76b0.f1827C->f48;
    func_8006d628(0, 0);
    D_80113ad0.f145C = D_800c76b0.f1827C->f4C;
    func_8006d628(1, 0);
    func_8006da14();
    func_8006d120();
    func_8006d718();
    func_8006d7a4();
    func_8006d7ac();
}
