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

extern u8 func_80081d1c(void *, s32, s32);
extern void func_80083758(void *, u8);
typedef struct { s16 a[3]; } S6;
extern const S6 D_800b9cf0;
extern u8 D_800e8d00[];
typedef struct {
    u8 pad0[5]; s8 f5; u8 f6; u8 pad7[0x1E1];
    s32 f1E8; u8 pad1EC[0x30];
    s32 f21C; s32 f220; u8 pad224[0x43];
    u8 f267; u16 f268;
} Obj_815e4;
void func_800815e4(Obj_815e4 *arg0) {
    S6 s = D_800b9cf0;
    switch (arg0->f6) {
    case 0:
        arg0->f1E8 = (s.a[0] << 24) + 0x700;
        arg0->f6 = 1;
    case 1:
        if (func_80081d1c(arg0, arg0->f21C, arg0->f220)) {
            func_80083758(D_800e8d00, arg0->f267);
            arg0->f5 = 6;
            arg0->f6 = 0;
            if (arg0->f268 & 4) {
                arg0->f5 = 9;
                arg0->f6 = 2;
            }
        }
        break;
    }
}
