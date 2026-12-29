typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 pad0[6];
    s16 f06;
    u8 pad08[0x20];
    s32 f28;
    u8 pad2C[0x3A];
    u16 f66;
    u8 pad68[0x142];
    u16 f1AA;
    u8 pad1AC[0x3C];
    s32 f1E8;
    u8 pad1EC[4];
    u16 f1F0;
} Player5cf60;

typedef struct {
    u8 pad0[0x18210];
    s8 f18210;
    s8 f18211;
    u8 pad18212[0x4C];
    u16 f1825E;
    u8 pad18260[8];
    s32 f18268;
    u8 pad1826C[0x17F0];
    s32 f19A5C;
    u8 pad19A60[0x1A];
    u16 f19A7A;
    u8 pad19A7C[0x7A2C];
    s32 f214A8;
} G800c76b0;

typedef struct {
    s16 v[5];
} Tbl10;

extern void func_80077adc(s32, void *);
extern void func_80089d54(Player5cf60 *, s32, s32, s32);
extern s32 func_8008cce4(s32);
extern u8 func_8008d00c(void);
extern Tbl10 D_800b90c0;
extern G800c76b0 D_800c76b0;
extern s8 D_8010dc05;
extern s8 D_8010dc06;
extern s8 D_8010dc07;
extern s8 D_8010dc08;

void func_8005cf60(Player5cf60 *arg0, s32 arg1, s32 arg2, u32 arg3) {
    Tbl10 tbl = D_800b90c0;
    u16 idx = arg0->f1F0 >> 13;
    s32 joy_x;

    if (((u8 *)arg0)[7] == 0) {
        if (((u32)arg0 << 1) & 1U) {
            idx = arg3;
        }
        ((u8 *)arg0)[7] = 1;
        arg0->f1E8 = (tbl.v[idx] << 24) + 0x700;
        D_800c76b0.f19A7A |= 0x18;
        if ((arg0->f1AA & 0xFFF) == 1) {
            D_800c76b0.f19A7A &= ~0x10;
        }
    }
    if (!(arg3 & 0x100)) {
        arg0->f06 = 0x300;
        return;
    }
    if ((arg0->f1AA & 0xFFF) != 0x11) {
        s32 joy_y = D_800c76b0.f18211;
        if ((arg3 & 0x10) || (D_8010dc07 < joy_y)) {
            if (!(arg0->f1F0 & 0x8000)) {
                ((u8 *)arg0)[7] = 0;
                arg0->f1F0 = (arg0->f1F0 & 0x1FFF) | 0x8000;
                return;
            }
        }
        if ((arg3 & 0x20) || (joy_y < D_8010dc08)) {
            if (!(arg0->f1F0 & 0x2000)) {
                ((u8 *)arg0)[7] = 0;
                arg0->f1F0 = (arg0->f1F0 & 0x1FFF) | 0x2000;
                return;
            }
        }
        if (!(arg3 & 0x30) && (D_8010dc07 >= joy_y) && (joy_y >= D_8010dc08)) {
            if (!(arg0->f1F0 & 0x4000)) {
                ((u8 *)arg0)[7] = 0;
                arg0->f1F0 = (arg0->f1F0 & 0x1FFF) | 0x4000;
                return;
            }
        }
    } else {
        D_800c76b0.f19A5C |= 0x40000;
    }
    if (!(D_800c76b0.f214A8 & 1)) {
        if (D_800c76b0.f1825E & 4) {
            arg0->f06 = 0x500;
        }
    }
    if (arg3 & 0x40) {
        if (func_8008cce4(arg0->f1AA & 0xFFF) != 0) {
            arg0->f06 = 0x200;
            return;
        }
        if (D_800c76b0.f18268 & 0x40) {
            if (func_8008d00c() != 0 && ((u32)((arg0->f1AA & 0xFFF) - 9) >= 3U)) {
                arg0->f06 = 0x400;
            } else {
                func_80077adc(0x01010001, &arg0->f28);
            }
        }
    }
    joy_x = D_800c76b0.f18210;
    if ((arg3 & 8) || (joy_x < D_8010dc06)) {
        arg0->f66 -= 0x40;
    }
    if ((arg3 & 2) || (D_8010dc05 < joy_x)) {
        arg0->f66 += 0x40;
    }
    func_80089d54(arg0, arg1, arg2, 0x200);
}
