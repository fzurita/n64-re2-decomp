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
    u8 pad00[4];
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fA;
    u8 pad0C[0x106];
} S_80134510;

typedef struct {
    s32 f0;
    s32 f4;
} Pair;

typedef struct {
    s32 f0;
    s32 f4;
} LayerBase;

extern void func_8009e9b0(u16, u16, u16, u16, s32);
extern void func_8009ec98(u16, u16, u16, u16, s32);
extern void ovl02_8017b410(void);
extern s32 ovl02_8017b4d4(s32);
extern void ovl02_801800f0(void);
extern s32 D_8010b6e0;
extern s32 D_8010b6e4;
extern volatile s32 D_801344b0;
extern S_80134510 D_80134510[];
extern Pair ovl02_D_80184b30;
extern LayerBase ovl02_D_80185824;
extern LayerBase *ovl02_D_80186c94;

void ovl02_8017b60c(s32 arg0) {
    ovl02_801800f0();
    ovl02_8017b410();
    ovl02_D_80186c94 = &ovl02_D_80185824;
    ovl02_D_80184b30.f0 = D_8010b6e0;
    ovl02_D_80184b30.f4 = D_8010b6e4;
    ovl02_D_80185824.f4 = ovl02_8017b4d4(arg0);
    func_8009e9b0(
        D_80134510[D_801344b0].f4,
        D_80134510[D_801344b0].f6,
        D_80134510[D_801344b0].f8,
        D_80134510[D_801344b0].fA,
        1
    );
    func_8009ec98(
        D_80134510[D_801344b0].f4,
        D_80134510[D_801344b0].f6,
        D_80134510[D_801344b0].f8,
        D_80134510[D_801344b0].fA,
        1
    );
}
