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
    s16 x, y, z;
} SVECTOR;

typedef struct Work Work;
struct Work {
    u8 pad00[0x2A];
    s16 f2A;
    u8 pad2C[6];
    s16 f32;
    u8 pad34[0x299];
    u8 f2CD;
    u8 pad2CE[2];
    void (*f2D0)(Work *);
};

typedef struct {
    u8 pad00[0x19AAA];
    u16 f19AAA;
    u16 pad19AAC;
    u16 f19AAE;
    u16 pad19AB0;
    u16 f19AB2;
} GState;

extern s32 func_80032d14(s32, s32, s32, s32);
extern s8 func_80033604(void);
extern void func_80037780(s32, s32, void *, SVECTOR *);
extern GState D_800c76b0;
extern Work D_800e1130;
extern s32 D_800e9028;

void ovl15_801656e4(Work *arg0) {
    Work *pl;
    SVECTOR vec;
    s32 ang;

    pl = &D_800e1130;
    switch (arg0->f2CD) {
    case 0:
        arg0->f2D0 = ovl15_801656e4;
        arg0->f2CD++;
        break;
    case 1:
    case 2:
    case 3:
        ang = func_80032d14(pl->f2A, pl->f32, arg0->f2A, arg0->f32);
        vec.x = D_800c76b0.f19AAA + func_80033604();
        {
            s32 r = func_80033604() - 0x320;
            vec.y = D_800c76b0.f19AAE + r;
        }
        vec.z = D_800c76b0.f19AB2 + func_80033604();
        func_80037780(0x12000, (s16)(ang + (func_80033604() << 4)), &D_800e9028, &vec);
        if (arg0->f2CD == 3) {
            arg0->f2D0 = NULL;
        }
        arg0->f2CD++;
        break;
    }
}
