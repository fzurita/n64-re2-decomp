typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    s16 x, y, z;
} S16x3;

typedef struct {
    u8 pad0[0x1060];
    u8 f1060[0x18];
    s32 f1078;
    u8 pad107C[0x44C];
    u8 f14C8[0x18];
    s32 f14E0;
} Parts57220;

typedef struct {
    u8 pad0[6];
    u8 f06;
    u8 pad07[0x5F];
    s16 f66;
    u8 pad68[0x140];
    s16 f1A8;
    u8 pad1AA[0x36];
    s16 f1E0;
    u8 pad1E2[6];
    union {
        s32 word;
        struct {
            u8 f1E8;
            u8 f1E9;
            s8 f1EA;
            u8 f1EB;
        } b;
    } u1E8;
    u8 pad1EC[1];
    s8 f1ED;
    u8 pad1EE[0x18];
    s8 f206;
    s8 f207;
    u8 pad208[0xC];
    s32 *f214;
    u8 pad218[0x1C];
    Parts57220 *f234;
    u8 pad238[0x26];
    s16 f25E;
} Obj57220;

typedef struct {
    u8 pad0[0x19A5C];
    s32 f19A5C;
    u8 pad19A60[0x1A];
    u16 f19A7A;
} Global57220;

extern void func_80032b5c(Obj57220 *, s32);
extern void func_800334c8(Obj57220 *, s32, s32, s32);
extern s32 func_80033604(void);
extern void func_80037780(u32, s32, void *, S16x3 *);
extern s32 func_80057554(Obj57220 *, s32, s32);
extern void func_80077f30(s32, s32, Obj57220 *);
extern void func_80089d54(Obj57220 *, s32, s32, s32);
extern Global57220 D_800c76b0;
extern u8 D_8010dcac[];

void func_80057220(Obj57220 *arg0, s32 arg1, s32 arg2) {
    u8 s0;
    s32 v1;

    switch (arg0->f06) {
    case 0:
        arg0->u1E8.word = (D_8010dcac[arg0->f1ED] << 24) + 0x700;
        arg0->f06 = 1;
        D_800c76b0.f19A5C &= ~0x80;
        D_800c76b0.f19A5C &= ~0x40;
        arg0->f206 = 0;
        arg0->f207 = 0;
        D_800c76b0.f19A7A |= 2;
    case 1:
        if (arg0->f207 == 0) {
            if (arg0->f1ED == 0) {
                if (func_80057554(arg0, 0x1388, 0x320) != 0) {
                    if (arg0->f206 == 0) {
                        s0 = arg0->u1E8.b.f1E9;
                        arg0->u1E8.b.f1E8 = 1;
                        arg0->f206 = 1;
                        arg0->u1E8.b.f1EA = 7;
                        arg0->u1E8.b.f1E9 = 0;
                        func_800334c8(arg0, arg1, arg2, 0);
                        arg0->u1E8.b.f1E9 = s0;
                        func_800334c8(arg0, arg1, arg2, 0);
                    }
                } else if (arg0->f206 != 0) {
                    arg0->u1E8.b.f1E8 = 0;
                    arg0->f206 = 0;
                    arg0->u1E8.b.f1E9 /= 7;
                    s0 = arg0->u1E8.b.f1E9 * 7;
                    arg0->u1E8.b.f1EA = 7;
                    arg0->u1E8.b.f1E9 = 0;
                    func_800334c8(arg0, arg1, arg2, 0);
                    arg0->u1E8.b.f1E9 = s0;
                    func_800334c8(arg0, arg1, arg2, 0);
                }
                arg0->f207 = 0xF;
            }
        }
        arg0->f207--;
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x200);
        v1 = *arg0->f214;
        if (v1 & 0x4000) {
            func_80077f30(0, (((u32)(v1 & 0x2000) >> 13) * 3) + 4, arg0);
            D_800c76b0.f19A7A |= 2;
        }
        if ((arg0->f1A8 != 0) && (arg0->u1E8.b.f1E9 & 1)) {
            S16x3 sv;
            Parts57220 *p;
            p = arg0->f234;
            sv.x = 0;
            sv.y = 0x12C;
            sv.z = 0;
            if (arg0->f1A8 < p->f1078 + 0x12C) {
                func_80037780((((func_80033604() & 0xFF) * 4) + 0x60C) | 0x1A000000, arg0->f66, p->f1060, &sv);
            }
            p = arg0->f234;
            if (arg0->f1A8 < p->f14E0 + 0x12C) {
                func_80037780((((func_80033604() & 0xFF) * 4) + 0x60C) | 0x1A000000, arg0->f66, p->f14C8, &sv);
            }
        }
        break;
    }
    if (arg0->f1A8 < arg0->f25E - 0x1F4) {
        arg0->f1E0 -= arg0->f1E0 / 3;
    }
    func_80032b5c(arg0, 0);
}
