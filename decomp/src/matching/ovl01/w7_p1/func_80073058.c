typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;

typedef struct {
    u8 pad0[0x19A5C];
    s32 f19A5C;
    u8 pad1[0x7F00];
    u16 f21960;
} S_800c76b0;

typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 f8;
    u8 pad1[0x1A1];
    u16 f1AA;
    u8 pad2[0x46];
    u16 f1F2;
    u8 pad3[0xA];
    s16 f1FE;
    u8 pad4[0x54];
    s32 *f254;
    u8 pad5[4];
    s8 f25C;
    u8 pad6[0x5B];
    u16 f2B8;
} Sub73058;

typedef struct {
    u8 pad0[0x1C];
    s32 f1C;
    u8 pad1[0x134];
    Sub73058 *f154;
} Arg73058;

extern S_800c76b0 D_800c76b0;
extern s32 D_800e1130;

s32 func_80073058(Arg73058 *arg0) {
    Sub73058 *p = arg0->f154;
    p->f4 = 0x01000000;
    p->f254 = &D_800e1130;
    p->f25C = 0;
    p->f1AA = (p->f1AA & 0xAFFF) | 0x400;
    D_800c76b0.f19A5C |= 0x10000000;
    p->f1F2 = D_800c76b0.f21960;
    p->f1FE = 0xC8;
    if (p->f8 == 0x45 || p->f8 == 0x4F) {
        p->f2B8 &= 0xDFFF;
    }
    arg0->f1C++;
    return 1;
}
