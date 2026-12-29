typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    s32 vx, vy, vz, pad;
} VECTOR;

typedef union {
    s32 w;
    struct { s16 hi, lo; } h;
} WordHalf;

typedef struct {
    u8 pad0[0x19A84];
    u8 f19A84;
    u8 f19A85;
    u8 pad19A86[0x22];
    WordHalf f19AA8;
    s32 f19AAC;
    WordHalf f19AB0;
    u8 pad19AB4[0x102];
    u16 f19BB6;
    u8 pad19BB8[0x6A];
    u8 f19C22;
    u8 pad19C23[0x4F];
    s16 f19C72;
} GlobalC76B0;

static inline s32 iabs(s32 x) {
    return x < 0 ? -x : x;
}

extern s32 func_80032d14();
extern s32 func_80032dbc();
extern u32 func_80033604(void);
extern s32 func_800667d4();
extern s32 func_800837d0();
extern s32 ovl22_801621c4();
extern GlobalC76B0 D_800c76b0;

void ovl22_801633bc(u8 *arg0) {
    SVECTOR sp10;
    VECTOR sp18;
    s16 dir;
    s16 ang;

    if (D_800c76b0.f19A84 == 5) {
        if (D_800c76b0.f19A85 == 1) {
            return;
        }
    }
    if (D_800c76b0.f19C72 < 0) {
        return;
    }
    dir = func_80032d14(*(s16 *)(arg0 + 0x2A), *(s16 *)(arg0 + 0x32), D_800c76b0.f19AA8.h.lo, D_800c76b0.f19AB0.h.lo);
    ang = ovl22_801621c4(arg0);
    if (iabs(ang) < 0x2AA && *(u32 *)(arg0 + 0x28C) < 0x7D0U && D_800c76b0.f19C72 < 0x47) {
        sp10.vz = 0;
        sp10.vx = D_800c76b0.f19BB6 + 0x12C;
        func_800837d0(dir, &sp10, &sp10);
        sp18.vx = sp10.vx + D_800c76b0.f19AA8.w;
        sp18.vz = sp10.vz + D_800c76b0.f19AB0.w;
        if (func_800667d4(&sp18, 0, 1 << D_800c76b0.f19C22, 0x8000) != 0) {
            *(s32 *)(arg0 + 4) = 0x01060000;
            return;
        }
    }
    if (D_800c76b0.f19C72 < 0x33 && *(u8 *)(arg0 + 0x2C9) == 0 && iabs(ang) < 0x2AA && *(u32 *)(arg0 + 0x28C) < 0x898U) {
        *(s32 *)(arg0 + 4) = 0x01030000;
        return;
    }
    if (*(u8 *)(arg0 + 0x2C6) != 0 && *(u8 *)(arg0 + 0x2C8) == 0 && iabs(ang) < 0x2AA && *(u32 *)(arg0 + 0x28C) < 0x898U) {
        *(s32 *)(arg0 + 4) = 0x01060000;
        return;
    }
    if (D_800c76b0.f19C72 >= 0x29) {
        if (*(u8 *)(arg0 + 0x2C6) == 0 && *(u32 *)(arg0 + 0x28C) < 0x898U) {
            s32 ok = 0;
            if (iabs(ang) < 0x320) {
                if (iabs(ang) >= 0x24 || *(u32 *)(arg0 + 0x28C) < 0x640U) {
                    ok = 1;
                }
            }
            if (ok) {
                if ((*(u16 *)(arg0 + 0x2C0) & 0x40) && (func_80033604() & 2)) {
                    *(u16 *)(arg0 + 0x2C0) &= 0xFFDF;
                } else {
                    *(u16 *)(arg0 + 0x2C0) |= 0x20;
                }
                *(s32 *)(arg0 + 4) = (ang > 0) ? 0x01040000 : 0x01050000;
                return;
            }
            func_80032dbc(arg0, *(s16 *)(arg0 + 0x260), *(s16 *)(arg0 + 0x262), 0x20);
        }
    } else if (*(u8 *)(arg0 + 0x2C6) == 0 && *(u32 *)(arg0 + 0x28C) < 0x7D0U) {
        if (iabs(ang) < 0x1F4) {
            *(u16 *)(arg0 + 0x2C0) |= 0x20;
            *(s32 *)(arg0 + 4) = (ang > 0) ? 0x01040000 : 0x01050000;
            return;
        }
        func_80032dbc(arg0, *(s16 *)(arg0 + 0x260), *(s16 *)(arg0 + 0x262), 0x20);
    }
    if (*(u8 *)(arg0 + 0x2C7) == 0 &&
        (*(u16 *)(arg0 + 0x1AA) & 0x300) != 0x100 &&
        *(u8 *)(arg0 + 5) != 2 &&
        D_800c76b0.f19C72 >= 0x51 &&
        (func_80033604() & 0x1F) == 8 &&
        (*(u32 *)(arg0 + 0x28C) > 0xC80U && *(u32 *)(arg0 + 0x28C) < 0xE74U) &&
        iabs(ang) < 0xC8) {
        *(s32 *)(arg0 + 4) = 0x01080000;
    }
}
