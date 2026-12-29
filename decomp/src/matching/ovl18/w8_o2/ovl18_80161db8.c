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
    u32 flags;
    u32 f04;
    u8 pad08[0x20];
    s32 f28;
    s32 pad2C;
    s32 f30;
    u8 pad34[0x30];
    s16 f64;
    s16 f66;
    s16 f68;
    u8 pad6A[0xC2];
    s16 f12C;
    s16 f12E;
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0x6E];
    u16 f1AA;
    u8 pad1AC[0x34];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    s16 f1F4;
    u8 pad1F6[0x12];
    u8 f208[0x5C];
    s16 f264;
    s16 pad266;
    s16 f268;
    s16 pad26A;
    s16 f26C;
    u8 pad26E;
    u8 f26F;
    u8 pad270[0x14];
    s32 f284;
    u8 pad288[2];
    s16 f28A;
    u8 pad28C[0x28];
    s32 f2B4[12];
} Work;

extern s32 func_80033604(void);
extern void func_800339dc(void *, s32, s32, s32, void *);
extern s32 func_80074d64(s32, s32);
extern s32 D_800e1130;
extern u8 ovl18_D_80162d30[];

void ovl18_80161db8(Work *arg0) {
    u32 i;

    arg0->f1F2 = 1;
    arg0->f26C = 0;
    arg0->f268 = 0;
    arg0->f264 = 0;
    for (i = 0; i < 12; i++) {
        arg0->f2B4[i] = 0;
    }
    arg0->f1E8 = 0xF00;
    ((u8 *)arg0)[0x2BA] = 120;
    arg0->flags |= 0x04C00000;
    *(s16 *)((u8 *)arg0 + 0x2B8) = func_80033604() & 0x1F;
    arg0->f2B4[0] = (s32)&D_800e1130;
    arg0->f284 = 1;
    arg0->f134 = -10;
    arg0->f136 = 10;
    arg0->f13A = 10;
    arg0->f138 = 10;
    arg0->f12C = 10;
    arg0->f12E = 10;
    arg0->f28A = 20;
    arg0->f26F = 6;
    arg0->f130 = 0;
    arg0->f132 = 0;
    arg0->f1E0 = 0;
    arg0->f1E2 = 0;
    arg0->f1E4 = 0;
    arg0->f64 = 0;
    arg0->f68 = 0;
    arg0->f1F4 = 0;
    arg0->f04 = (ovl18_D_80162d30[((u8 *)arg0)[0x1AB]] << 16) + 0x01000000;
    switch (((u8 *)arg0)[0x1AB]) {
    case 0:
        arg0->f1F2 = -1;
        arg0->flags |= 0x8044A;
        arg0->f1AA |= 0x4000;
        break;
    case 1:
    case 2:
    case 3:
        break;
    case 4:
    case 5:
        arg0->f1E0 = 200;
        arg0->flags = (arg0->flags & 0xE3FFFFFF) | 2;
        break;
    }
    func_800339dc(arg0->f208, 0, 0xC800C8, 0, &arg0->f28);
    if (func_80074d64(arg0->f28, arg0->f30) != 0) {
        arg0->flags |= 0x400;
    }
}
