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
    s32 f0;
    s16 f4;
    s16 f6;
    s16 f8;
    u16 fA;
} Entry12;

typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x5E];
    u16 f66;
    u8 pad68[0x178];
    u16 f1E0;
    u8 pad1E2[2];
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u16 f1F6;
    u8 pad1F8[0x94];
    u32 f28C;
    u32 f290;
    u8 pad294[0x22];
    s16 f2B6;
    u8 pad2B8[6];
    u8 f2BE;
    u8 pad2BF[0x14];
    u8 f2D3;
} Work;

extern void func_80032b5c(void *, s32);
extern u32 func_80033604(void);
extern void func_80089d54(void *, s32, s32, s32);
extern void ovl17_801669f8(void *, s32);
extern s32 ovl17_80166b04(void *, s32);
extern void ovl17_80167938(void *);
extern Entry12 ovl17_D_80167de8[];

void ovl17_80162454(Work *arg0, s32 arg1, s32 arg2) {
    switch (*((u8 *)arg0 + 6)) {
    case 0:
        {
            s32 mot = ovl17_D_80167de8[*((u8 *)arg0 + 5) - 1].f0;
            *((u8 *)arg0 + 6) = 1;
            arg0->f1E4 = 0;
            arg0->f1E8 = (mot << 24) + 0x300;
        }
        arg0->f1F4 = func_80033604() & 0x2E;
    case 1:
        arg0->f66 += ovl17_80166b04(arg0, ovl17_D_80167de8[*((u8 *)arg0 + 5) - 1].f6);
        func_80089d54(arg0, arg1, arg2, 0x400);
        ovl17_80167938(arg0);
        ovl17_801669f8(arg0, 1);
        arg0->f1F6 = arg0->f1E0;
        arg0->f1E0 += ovl17_D_80167de8[*((u8 *)arg0 + 5) - 1].fA;
        if (--arg0->f1F4 == -1 || (arg0->f2BE == 0 && (arg0->f2D3 ? (arg0->f290 & 0x3FFFFFFF) < 1500 : arg0->f28C < 1500))) {
            arg0->f4 = 0x01000000;
        }
        break;
    }
    func_80032b5c(arg0, arg0->f2B6);
}
