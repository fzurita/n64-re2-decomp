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
    u8 f18538;
    u8 pad18539[0x19A3C - 0x18539];
    u32 f19A3C;
} GlobalC76B0;

typedef struct {
    u8 pad0[0xE];
    u8 f0E;
    u8 f0F;
} S_e9174;

extern s32 os_disable_interrupts(void);
extern void os_enable_interrupts(s32);
extern void func_8000cb60(void *, s32, s32);
extern void func_8000e350(s32);
extern void func_80025130(void);
extern void func_80025350(void);
extern void func_80025600(void);
extern void func_800267a4(s32, void (*)(void), s32);
extern void func_80026820(void);
extern void func_80026834(s32, s32);
extern void func_80026a88(void);
extern void func_800270a8(void);
extern void func_800276a8(void);
extern void func_8004cc5c(s32);
extern void func_8006b3dc(s32, s32, s32);
extern void func_8006b6b4(void);
extern void func_8006bb0c(s32);
extern void func_8006bbbc(void);
extern void func_8006bc40(s32);
extern void func_8006bccc(s32);
extern void func_8006bd38(s32);
extern void func_8007849c(void);

extern s32 D_800c4f60;
extern u8 D_800c56f4;
extern GlobalC76B0 D_800c76b0;
extern s32 D_800e9100;
extern s32 D_800e9104;
extern S_e9174 D_800e9174;
extern s32 D_800e9254;
extern s32 D_8010b6e4;
extern volatile u8 D_80112780;
extern s32 D_80112788;
extern volatile s32 D_801127e0;
extern u8 D_80112968[2];
extern s32 D_80112a1c;
extern s32 D_80112a24;
extern volatile s32 D_801344c0;

void func_800271d4(void) {
    S_e9174 *p1 = &D_800e9174;
    GlobalC76B0 *g = &D_800c76b0;
    s32 mask;

    if (D_80112968[0] == 1) {
        func_800270a8();
    }
    { s32 z = 0; if (z) { func_80025130(); } else { mask = 0; } }
    if (!(g->f19A3C & 0x10000)) {
        func_800276a8();
    }
    func_8006b3dc(1, 0, 2);
    func_80025130();
    if (!(g->f19A3C & 0x200)) {
        p1->f0F = 0;
    }
    func_80026820();
    if (D_801127e0 != 0) {
        func_8006bccc(0);
        func_8006bd38(0);
    }
    mask = os_disable_interrupts();
    D_801127e0++;
    os_enable_interrupts(mask);
    func_80026834(1, 4);
    func_8006b6b4();
    func_8006b3dc(2, 0, 1);
    func_800267a4(2, func_80025350, 4);
    func_8006b3dc(2, 0, 2);
    func_8006b6b4();
    func_8006b3dc(3, 0, 1);
    func_800267a4(3, func_80025600, 3);
    func_8006b3dc(3, 0, 2);
    func_80026820();
    func_8006bc40(0);
    if (D_80112788 != 0) {
        func_8000cb60(&D_80112a24, 0, 0);
        D_80112788--;
    }
    func_8006bb0c(p1->f0E);
    func_8006bbbc();
    if (D_801344c0 == 1) {
        D_801344c0 = 2;
    }
    mask = os_disable_interrupts();
    if (D_801127e0 == 2) {
        func_8000e350(0);
    }
    D_800c56f4 = (D_800c56f4 == 0);
    os_enable_interrupts(mask);
    if (D_801344c0 == 2) {
        func_8004cc5c(0);
        func_80026a88();
        D_800c4f60 = 1;
        D_801344c0 = 0;
        D_800c56f4 = (D_800e9254 == D_8010b6e4);
    }
    func_80026834(3, 4);
    func_8006b6b4();
    func_8007849c();
    func_80026834(5, 8);
    func_80026834(6, 8);
    D_800e9104 = D_80112a1c - D_800e9100;
    D_800e9100 = D_80112a1c;
    mask = os_disable_interrupts();
    D_80112780 = 0;
    func_8006b3dc(0, 0, 1);
    D_80112968[D_80112780] = 1;
    D_80112968[1] = 1;
    os_enable_interrupts(mask);
    g->f18538 ^= 1;
}
