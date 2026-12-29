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
    u8 pad0[8];
    u16 f8;
    u16 fA;
    u8 padC[0x112 - 0xC];
} S_80134510;

typedef struct {
    s32 w[20];
} Copy80;

extern void func_8000e980();
extern s32 func_8000e9d0();
extern s32 ovl02_80180a20();
extern Copy80 D_80112978;
extern Copy80 D_801129c8;
extern volatile s32 D_801344b0;
extern S_80134510 D_80134510[];
void ovl02_80180b10(void) {
    ovl02_80180a20(D_80134510[D_801344b0].f8, D_80134510[D_801344b0].fA);
    D_80112978 = D_801129c8;
    func_8000e980(&D_80112978);
    func_8000e9d0(2);
    func_8000e9d0(8);
    func_8000e9d0(0x20);
    func_8000e9d0(0x40);
}
