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
    u8 pad0[0x19A5C];
    u32 f19A5C;
} S_800c76b0;

typedef struct {
    u8 pad0[0x10];
    s16 f10;
    u8 pad12[0x82];
    s16 f94;
    s16 f96;
} S_800e9174;

extern void func_80004b5c(void);
extern void func_80026040(void);
extern void func_80026980(s32);
extern void func_800274e4(s32, s32);
extern s32 func_8002767c(s32);
extern void func_8004cd88(s32);
extern void func_8004cdd4(void);
extern void func_8004cec4(s32);
extern void func_8006c070(s32);
extern void func_80075da0(void);
extern void func_80076c84(void);
extern void func_800777d8(s32);
extern s32 D_80012820;
extern u8 D_80012888;
extern S_800c76b0 D_800c76b0;
extern s32 D_800e90f8;
extern S_800e9174 D_800e9174;
extern s32 D_8010b6f8;
extern u16 *D_80119ea0;

void func_8009cce4(void) {
    u16 sp10;
    s32 flag;

    D_80012820 = D_8010b6f8;
    while (1) {
        flag = 0;
        if (func_8002767c(0) == 0 && D_800e9174.f10 != 0x7FFF) {
            flag = (func_8002767c(3) == 0);
        }
        if (flag == 0) {
            break;
        }
        func_8004cd88(1);
    }
    func_8006c070(0);
    func_8004cd88(1);
    if (D_800c76b0.f19A5C & 0x20) {
        func_80004b5c();
    }
    sp10 = 0xFFFF;
    D_80119ea0 = &sp10;
    func_80076c84();
    func_80075da0();
    D_800e90f8 = 1;
    D_800c76b0.f19A5C &= ~0x10;
    func_800274e4(2, 1);
    func_80026040();
    func_80026980(12);
    D_800e9174.f96 = 0;
    D_800e9174.f94 = -1;
    func_800777d8(0x01007800);
    D_80012888 = 120;
    func_8004cec4(0);
    func_8004cdd4();
}
