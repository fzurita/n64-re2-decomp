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
    u32 w0;
    u32 w1;
} Gfx;

typedef struct {
    u8 pad0[0x19A3C];
    s32 f19A3C;
} S_c76b0;

typedef struct {
    u8 pad0[0x200];
    Gfx *gdl;
} S_df6b0;

typedef struct {
    u8 pad0[0x15E6];
    s16 f15E6;
} S_e76b0;

typedef struct {
    u8 pad0[0xE89];
    u8 fE89;
} S_113ad0;

typedef struct {
    u8 pad0[0x1E0];
    u16 f1E0;
} S_2118;

typedef struct {
    u8 pad0[0x22A];
    u16 f22A;
} S_a430;

extern void func_80042ad8(void);
extern void func_80042af4(s32);
extern void func_8004c21c(s32, s32, void *, s32);
extern void func_8004cd88(s32);
extern void func_8007898c(void);
extern void func_8009b880(void);
extern void func_8009ba38(void);
extern S_c76b0 D_800c76b0;
extern S_df6b0 D_800df6b0;
extern S_e76b0 D_800e76b0;
extern S_113ad0 D_80113ad0;
extern u8 D_80131f20[];
extern u16 D_80131f5c[];
extern s32 D_8013210c;
extern s32 D_80132110;
extern S_2118 *D_80132118;
extern S_a430 *D_8013a430;

void func_8009b670(void) {
    s32 tmp;
    s32 flag;

    while (D_800c76b0.f19A3C & 0x10000) {
        func_8004cd88(1);
    }
    func_8007898c();
    D_80132110 = 1;
    tmp = D_80132118->f1E0 & 0x8000;
    flag = (tmp == 0);
    while (1) {
        if (D_80113ad0.fE89 == 0) {
            break;
        }
        if (D_8013210c != 0) {
            func_8009b880();
            if (flag) {
                func_8009b880();
            }
        }
        func_80042af4(0);
        {
            Gfx *_g = D_800df6b0.gdl++;
            _g->w0 = 0xE3001801;
            _g->w1 = 0;
        }
        {
            Gfx *_g = D_800df6b0.gdl++;
            _g->w0 = 0xE3001A01;
            _g->w1 = 0x10;
        }
        func_8009ba38();
        if (D_8013a430->f22A > 40 && D_8013a430->f22A < 260) {
            if (D_800e76b0.f15E6 == 50) {
                func_8004c21c(32, 200, &D_80131f20[D_80131f5c[0]], 0x4000);
            }
            if (D_800e76b0.f15E6 == 52) {
                func_8004c21c(32, 184, &D_80131f20[D_80131f5c[1]], 0x4000);
                func_8004c21c(32, 200, &D_80131f20[D_80131f5c[2]], 0x4000);
            }
        }
        func_80042ad8();
        D_8013a430->f22A++;
        func_8004cd88(1);
    }
    D_80132110 = 0;
}
