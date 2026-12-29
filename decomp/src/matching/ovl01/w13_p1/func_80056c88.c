typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u8 pad19A60[0x1A];
    u16 f19A7A;
} GlobalC76B0;

typedef struct {
    u8 pad0[0x38];
    u8 f38[0x1028];
    u8 f1060[0x18];
    s32 f1078;
    u8 pad107C[0x44C];
    u8 f14C8[0x18];
    s32 f14E0;
} Sub234;

typedef struct {
    u8 pad0[6];
    u8 f06;
    u8 f07;
    u8 f08;
    u8 pad09[0x5D];
    s16 f66;
    u8 pad68[0x140];
    s16 f1A8;
    u8 pad1AA[0x36];
    s16 f1E0;
    u8 pad1E2[6];
    s32 f1E8;
    u8 pad1EC;
    s8 f1ED;
    u8 pad1EE[0x26];
    u32 *f214;
    u8 pad218[4];
    s32 f21C;
    s32 f220;
    u8 pad224[0x10];
    Sub234 *f234;
    u8 pad238[0x26];
    s16 f25E;
} Obj56c88;

extern void func_80032b5c(Obj56c88 *, s32);
extern void func_800334c8(Obj56c88 *, s32, s32, s32);
extern u8 func_80033604(void);
extern void func_80037780(u32, s32, void *, SVECTOR *);
extern void func_80077f30(s32, s32, Obj56c88 *);
extern void func_80089d54(Obj56c88 *, s32, s32, s32);

extern GlobalC76B0 D_800c76b0;
extern u8 D_8010dca8[];

void func_80056c88(Obj56c88 *arg0) {
    SVECTOR sv;
    u32 tmp;
    Sub234 *sub2;

    switch (arg0->f06) {
        case 0:
            {
                u8 b = D_8010dca8[arg0->f1ED];
                arg0->f06 = 1;
                arg0->f1E8 = (b << 24) + 0x700;
            }
            *((s8 *)&arg0->f1E8 + 2) = 7;
            D_800c76b0.f19A5C &= ~0x80;
            D_800c76b0.f19A5C &= ~0x40;
            D_800c76b0.f19A7A |= 4;
        case 1:
            func_800334c8(arg0, arg0->f21C, arg0->f220, 0);
            func_80089d54(arg0, arg0->f21C, arg0->f220, 0x200);
            tmp = *arg0->f214;
            if (tmp & 0x4000) {
                func_80077f30(1, (((tmp & 0x2000) >> 13) * 3) + 4, arg0);
                D_800c76b0.f19A7A |= 4;
            }
            if (arg0->f1A8 != 0 && (*((u8 *)&arg0->f1E8 + 1) & 1)) {
                Sub234 *sub = arg0->f234;
                sv.vx = 0;
                sv.vy = 0x12C;
                sv.vz = 0;
                if (arg0->f1A8 < sub->f1078 + 0x12C) {
                    func_80037780(((func_80033604() * 4) + 0x60C) | 0x1A000000, arg0->f66, sub->f1060, &sv);
                }
                sub = arg0->f234;
                if (arg0->f1A8 < sub->f14E0 + 0x12C) {
                    func_80037780(((func_80033604() * 4) + 0x60C) | 0x1A000000, arg0->f66, sub->f14C8, &sv);
                }
            }
            if (arg0->f08 == 0xD && (*((u8 *)&arg0->f1E8 + 1) & 7) == 7) {
                s32 ang;
                sub2 = arg0->f234;
                sv.vx = 0x100 - func_80033604() * 2;
                sv.vy = -0x2E8 - func_80033604() * 2;
                sv.vz = 0x100 - func_80033604() * 2;
                ang = func_80033604() * 2 - 0x900;
                func_80037780(0x01262000, (s16)(arg0->f66 - ang), sub2->f38, &sv);
                {
                    u32 p0 = (u32)arg0;
                    if ((p0 << 1) & 1U) {
                        sub2 = (Sub234 *)((u8 *)sub2 + p0);
                        arg0->f1E0 = (s16)(u32)sub2;
                    }
                }
            }
            break;
    }

    if (arg0->f1ED < 2) {
        arg0->f1E0 -= 0x11;
    }
    if (arg0->f1A8 < arg0->f25E - 0x1F4) {
        arg0->f1E0 -= arg0->f1E0 / 3;
    }
    func_80032b5c(arg0, 0);
}
