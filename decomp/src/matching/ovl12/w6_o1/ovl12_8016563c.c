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
    u8 pad0[5];
    u8 f5;
    u8 pad6;
    u8 f7;
    u8 pad8[0x5E];
    u16 f66;
    u8 pad68[0x178];
    s16 f1E0;
    u8 pad1E2[0x12];
    s16 f1F4;
    u8 pad1F6[0x10];
    s8 f206;
    u8 pad207[0xB8];
    u8 f2BF;
} Obj_ovl12_8016563c;

extern void func_80032b5c(void *, s32);
extern s32 func_80033604(void);
extern void ovl12_80165030(void *, s32, s32);

void ovl12_8016563c(Obj_ovl12_8016563c *arg0, s32 arg1, s32 arg2) {
    if (arg0->f206 == 0) {
        arg0->f206 = 1;
        if (arg0->f5 != 0xC) {
            arg0->f1E0 = 0x28;
            func_80032b5c(arg0, arg0->f1F4);
            { u32 c = 0xFF80; arg0->f66 += (func_80033604() & 0xFF) + c; }
        }
    }
    ovl12_80165030(arg0, arg1, arg2);
    if (arg0->f7 >= 2) {
        arg0->f2BF &= 0xBF;
    }
}
