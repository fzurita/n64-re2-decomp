typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct Work Work;
struct Work {
    u32 flags;
    u32 f04;
    u8 pad08[0x5C];
    s16 f64;
    u8 pad66[0x17A];
    s16 f1E0;
    u8 pad1E2[6];
    u32 f1E8;
    u8 pad1EC[0x38];
    s32 f224;
    s32 f228;
    u8 pad22C[0x24];
    Work *f250;
    u8 pad254[0x1B];
    u8 f26F;
    u8 pad270[0x1C];
    s32 f28C;
    s32 f290;
    u8 pad294[0x20];
    u8 f2B4;
    u8 pad2B5[0x29];
    u8 f2DE;
};

extern u8 func_80033144(Work *, Work *);
extern Work D_800e1130;

void ovl35_80162914(Work *arg0) {
    s32 dist;
    s32 sub;

    *(s16 *)((u8 *)arg0 + 6) = 0x100;
    arg0->flags |= 2;
    arg0->f26F |= 0x80;
    D_800e1130.f250 = arg0;
    D_800e1130.f224 = arg0->f224;
    D_800e1130.f04 = 0x05000000;
    D_800e1130.f228 = arg0->f228;
    D_800e1130.f26F |= 0x80;
    arg0->f1E8 = 0x09000F00;
    if (arg0->f2B4 != 0) {
        dist = arg0->f290 & 0x3FFFFFFF;
    } else {
        dist = arg0->f28C;
    }
    if (func_80033144(arg0, &D_800e1130)) {
        sub = 500;
    } else {
        sub = 1000;
    }
    arg0->f64 = 0;
    arg0->f2DE = 0;
    arg0->f1E0 = (dist - sub) / 26;
}
