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
    u8 pad0[7];
    u8 f7;
} SubWork;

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
    u8 pad0[0x66];
    s16 f66;
    u8 pad68[0x1CC];
    u8 *f234;
    u8 pad238[0x7C];
    SubWork sub;
} Work;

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

extern u32 func_80033604(void);
extern void func_80037780(u32, s16, void *, SVec *);
extern Work D_800e1130;
extern s32 D_800e9028;
extern Entry6 ovl12_D_80166f7c[];

void ovl12_80166980(Work *arg0, u8 arg1, u8 arg2) {
    SVec vec;
    SubWork *sub = &arg0->sub;
    Entry6 *ent;
    Work *p;
    Part *part;
    s32 ang;
    u8 r;
    u8 flags;
    u32 type;

    if (sub->f7 != 0) {
        ent = &ovl12_D_80166f7c[arg2];
        if (arg2 == 4) {
            p = &D_800e1130;
        } else {
            p = arg0;
        }
        r = func_80033604();
        part = (Part *)p->f234;
        part += (arg1 & 0x7F);
        ang = p->f66 + (r & ((ent->f2 << 1) - 1)) - ent->f2;
        flags = ent->f0;
        type = flags & 0x7F;
        if (flags & 0x80) {
            vec.x = 0;
            vec.y = 0;
            vec.z = 0;
            func_80037780((type << 24) | (ent->f1 << 16) | ent->f4, ang, part->f38, &vec);
        } else {
            vec.x = part->f4E;
            vec.y = part->f52;
            vec.z = part->f56;
            func_80037780((type << 24) | (ent->f1 << 16) | ent->f4, ang, &D_800e9028, &vec);
        }
        sub->f7--;
    }
}
