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
    u8 pad0[0x2A];
    s16 f2A;
    u8 pad2C[6];
    s16 f32;
    u8 pad34[0x200];
    u8 *f234;
    u8 pad238[0x7C];
    u8 f2B4;
} Work;

typedef struct {
    u8 pad[0x19D3C];
    Work *f19D3C;
} S_800c76b0;

typedef struct {
    u8 pad0[0x38];
    u8 f38[0x16];
    s16 f4E;
    u8 pad50[2];
    s16 f52;
    u8 pad54[2];
    s16 f56;
    u8 pad58[0x120];
} Part;

typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
    u16 f4;
} Entry6;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} SVec;

extern s16 func_80032d14(s32, s32, s32, s32);
extern void func_80037780(u32, s32, void *, SVec *);
extern S_800c76b0 D_800c76b0;
extern Work D_800e1130;
extern s32 D_800e9028;
extern Entry6 ovl26_D_801673b4[];

void ovl26_80166b98(Work *arg0, u8 arg1, u8 arg2) {
    SVec vec;
    Work *pl;
    Work *w;
    s32 ang;
    Part *part;
    Entry6 *ent;
    u8 flags;
    u32 type;

    ent = &ovl26_D_801673b4[arg2];
    w = (Work *)((u32)arg0 | (((u32)arg0 << 1) & 1U));
    if (w->f2B4 != 0) {
        pl = D_800c76b0.f19D3C;
    } else {
        pl = &D_800e1130;
    }
    ang = func_80032d14(arg0->f2A, arg0->f32, pl->f2A, pl->f32);
    part = (Part *)(w->f234 + arg1 * 0x178);
    flags = ent->f0;
    type = flags & 0x7F;
    if (!(flags & 0x80)) {
        vec.x = part->f4E;
        vec.y = part->f52;
        vec.z = part->f56;
        func_80037780((type << 24) | ((ent->f1 + ent->f2) << 16) | ent->f4, ang, &D_800e9028, &vec);
    } else {
        vec.z = 0;
        vec.y = 0;
        vec.x = 0;
        func_80037780((type << 24) | ((ent->f1 + ent->f2) << 16) | ent->f4, ang, part->f38, &vec);
    }
}
