typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct {
    u8 pad0[0x1060];
    u8 f1060[0x18];
    s32 f1078;
    u8 pad107C[0x44C];
    u8 f14C8[0x18];
    s32 f14E0;
} Sub5CB40;

typedef struct Actor5CB40 {
    u8 pad0[0x6];
    s16 f06;
    u8 pad08[0x5E];
    s16 f66;
    u8 pad68[0xB8];
    s32 f120;
    s32 f124;
    s32 f128;
    u8 pad12C[0x7C];
    s16 f1A8;
    u16 f1AA;
    u8 pad1AC[0x34];
    s16 f1E0;
    u8 pad1E2[0x6];
    s32 f1E8;
    u8 pad1EC[0x4];
    u16 f1F0;
    u8 pad1F2[0x15];
    s8 f207;
    u8 pad208[0x2C];
    Sub5CB40 *f234;
    u8 pad238[0x18];
    struct Actor5CB40 *f250;
    u8 pad254[0x8];
    u8 f25C;
    u8 pad25D;
    s16 f25E;
} Actor5CB40;

typedef struct {
    u8 pad0[0x18210];
    s8 f18210;
    s8 f18211;
    u8 pad18212[0x56];
    s32 f18268;
    u8 pad1826C[0x923C];
    s32 f214A8;
    u8 pad214AC[0x14C];
    s32 f215F8;
} Sys5CB40;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
} Entry5CB40;

extern void func_80032dbc(Actor5CB40 *, s32, s32, s32);
extern s32 func_80033604(void);
extern void func_80037780(s32, s16, void *, Vec3s *);
extern void func_8005bc04(Actor5CB40 *, s32);
extern void func_8005c3e8(Actor5CB40 *);
extern s32 func_80089d54(Actor5CB40 *, s32, s32, s32);

extern Sys5CB40 D_800c76b0;
extern s8 D_8010dc05;
extern s8 D_8010dc06;
extern s8 D_8010dc07;
extern s8 D_8010dc08;
extern Entry5CB40 D_80110e24[];

void func_8005cb40(Actor5CB40 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    Vec3s sp10;
    s32 sx;
    s32 sy;
    s32 wep;

    switch (((u8 *)arg0)[7]) {
    case 0:
        arg0->f1E8 = 0x09000700;
        ((u8 *)arg0)[7] = 1;
        arg0->f1F0 = (arg0->f1F0 & 0x1FFF) | 0x4000;
        if ((arg0->f1AA & 0xFFF) == 1) {
            if ((D_800c76b0.f215F8 == 0x3000A) || (D_800c76b0.f215F8 == 0x60004)) {
                func_8005bc04(arg0, 0x7530);
            } else {
                func_8005bc04(arg0, 0x1388);
            }
        } else {
            func_8005bc04(arg0, 0);
        }
        arg0->f207 = 0;
        arg0->f1E0 = 0;
        arg0->f25C |= 0x12;

    case 1:
        if (arg0->f1A8 != 0) {
            if (arg0->f1A8 < arg0->f25E) {
                u8 st = ((u8 *)arg0)[0x1E9];
                if ((st < 6) && (st & 1)) {
                    func_8005c3e8(arg0);
                }
            }
            {
                Sub5CB40 *sub = arg0->f234;
                sp10.x = 0;
                sp10.y = 0x12C;
                sp10.z = 0;
                if (arg0->f1A8 < (sub->f1078 + 0x12C)) {
                    func_80037780((((func_80033604() & 0xFF) * 4) + 0x60C) | 0x1A000000, arg0->f66, sub->f1060, &sp10);
                }
                sub = arg0->f234;
                if (arg0->f1A8 < (sub->f14E0 + 0x12C)) {
                    func_80037780((((func_80033604() & 0xFF) * 4) + 0x60C) | 0x1A000000, arg0->f66, sub->f14C8, &sp10);
                }
            }
        }
        if (!(D_800c76b0.f214A8 & 1)) {
            Actor5CB40 *tgt = arg0->f250;
            if (tgt != arg0) {
                if ((arg0->f1AA & 0xFFF) != 0xD) {
                    func_80032dbc(arg0, tgt->f120, tgt->f128, 0xD8);
                } else {
                    func_80032dbc(arg0, tgt->f120, tgt->f128, 0x120);
                }
            }
        }
        if ((D_800c76b0.f18268 & 0x20) && (arg0->f207 == 0)) {
            func_8005bc04(arg0, 0xBB8);
            arg0->f207 = 1;
        }
        sx = D_800c76b0.f18210;
        if ((arg3 & 8) || (sx < D_8010dc06)) {
            arg0->f66 -= 0x20;
        }
        if ((arg3 & 2) || (D_8010dc05 < sx)) {
            arg0->f66 += 0x20;
        }
        ((u8 *)arg0)[7] += func_80089d54(arg0, arg1, arg2, 0x200);
        wep = arg0->f1AA & 0xFFF;
        if ((wep != 0xE) && (wep != 0x11)) {
            sy = D_800c76b0.f18211;
            if ((u32)(D_80110e24[wep - 1].f0 & 0x7F) < ((u8 *)arg0)[0x1E9]) {
                if ((arg3 & 0x20) || (sy < D_8010dc08)) {
                    arg0->f06 = 0x100;
                    arg0->f1F0 = (arg0->f1F0 & 0x1FFF) | 0x2000;
                    return;
                }
            }
            if (((u32)(D_80110e24[(arg0->f1AA & 0xFFF) - 1].f1 & 0x7F) < ((u8 *)arg0)[0x1E9]) &&
                ((arg3 & 0x10) || (D_8010dc07 < sy))) {
                arg0->f06 = 0x100;
                arg0->f1F0 = (arg0->f1F0 & 0x1FFF) | 0x8000;
                return;
            }
        }
        break;

    case 2:
        arg0->f06 = 0x100;
        break;
    }
}
