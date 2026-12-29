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
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1AA8];
        s32 f1AA8;
        s32 pad1AAC;
        s32 f1AB0;
        u8 pad1AB4[0x23B];
        u8 f1CEF;
    } s18000;
} GameState;

extern s32 func_80032b5c();
extern s32 func_80032dbc();
extern s32 func_80032e74();
extern s32 func_800334c8();
extern u32 func_80033604(void);
extern s32 func_80037780();
extern s32 func_80077d18();
extern s32 func_80089d54();
extern s32 ovl11_80167910();
extern s32 ovl11_80167abc();
extern GameState D_800c76b0;

void ovl11_8016738c(u8 *arg0, s32 arg1, s32 arg2) {
    s16 sp10[2] = { -450, 0 };
    SVECTOR sp18;
    u8 *p;

    switch (*(u8 *)(arg0 + 6)) {
    case 0: {
        u32 flg;
        s32 off;
        *(s16 *)(arg0 + 0x1F6) = 0xA;
        *(u8 *)(arg0 + 6) = 1;
        flg = *(u16 *)(arg0 + 0x26C) & 0x20;
        {
            s32 d = (flg != 0);
            *(s32 *)(arg0 + 0x1E8) = ((4 - d) << 24) + 0x300;
        }
        *(s16 *)(arg0 + 0x1E0) = sp10[(*(u16 *)(arg0 + 0x26C) >> 5) & 1];
        *(s16 *)(arg0 + 0x1E4) = 0;
        func_80032b5c(arg0, 0);
        func_80032dbc(arg0, *(s16 *)(arg0 + 0x260), *(s16 *)(arg0 + 0x262), 0x10);
        if (*(u8 *)(arg0 + 0x2D5) == 0) {
            func_80077d18((func_80033604() & 1) ? 0xC : 0xD, arg0);
            *(u8 *)(arg0 + 0x2D5) = 0x96;
        }
        off = 0;
        *(s8 *)(arg0 + 0x206) = 1;
        if (*(u16 *)(arg0 + 0x26C) & 0x20) {
            off = 0x800;
            *(s8 *)(arg0 + 0x206) = -1;
        }
        if ((u8)(*(u8 *)(arg0 + 0x26E) % 3U) != 0) {
            p = *(u8 **)(arg0 + 0x234) + 0xBC0;
            sp18.vx = *(u16 *)(p + 0x1E) - *(s8 *)(arg0 + 0x206) * 0x64;
            sp18.vy = *(u16 *)(p + 0x22) + 0x12C;
            sp18.vz = *(u16 *)(p + 0x26);
            p = *(u8 **)(arg0 + 0x234);
            func_80037780(0x17D0, (s16)(*(u16 *)(arg0 + 0x66) - off), p + 0x38, &sp18);
        } else {
            u8 *q = *(u8 **)(arg0 + 0x234);
            sp18.vx = 0;
            sp18.vy = 0x320;
            sp18.vz = 0;
            func_80037780(0x17D0, (s16)(*(u16 *)(arg0 + 0x66) - off), q + 0x1B0, &sp18);
            *(s8 *)(arg0 + 0x206) = 0;
        }
        if (*(u8 *)(arg0 + 5) == 0xA && !(*(u16 *)(arg0 + 0x1AA) & 0x80)) {
            ovl11_80167910(arg0);
            *(u16 *)(arg0 + 0x2B6) |= 0x800;
        }
        if (*(u8 *)(arg0 + 5) == 0xB) {
            if (!(*(u16 *)(arg0 + 0x2B6) & 0x1000) && !(func_80033604() & 1)) {
                s32 bit = ((s32)(func_80033604() & 0xFF) >> (func_80033604() & 3)) & 1;
                *(u16 *)(arg0 + 0x2B6) |= 0x20;
                if (bit != 0) {
                    *(u16 *)(arg0 + 0x2B6) = (*(u16 *)(arg0 + 0x2B6) & 0xFFDF) | 0x40;
                }
                p = *(u8 **)(arg0 + 0x234) + (bit * 0x468 + 0xEB0);
                *(s16 *)(p + 0x130) = 0;
                *(s16 *)(p + 0x132) = 0;
                *(s16 *)(p + 0x136) = -0x7FCE;
                *(s8 *)(p + 0x134) = 5;
                *(s8 *)(p + 0x135) = 5;
                *(s32 *)(p + 0x60) = 0x304040;
                *(u32 *)p |= 0x10;
                func_80037780(0x040F0BB8, *(s16 *)(arg0 + 0x66), p + 0x38, 0);
                p += 0x178;
                *(s16 *)(p + 0x130) = 0;
                *(s16 *)(p + 0x132) = 0;
                *(s16 *)(p + 0x136) = -0x7FCE;
                *(s8 *)(p + 0x134) = 5;
                *(s8 *)(p + 0x135) = 5;
                *(s32 *)(p + 0x60) = 0x304040;
                *(u32 *)p |= 0x10;
                func_80037780(0x040F07D0, *(s16 *)(arg0 + 0x66), p + 0x38, 0);
            }
            ovl11_80167abc(arg0);
        }
    }
    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        *(u8 *)(arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x400);
        func_80032b5c(arg0, 0);
        if (*(s16 *)(arg0 + 0x1F6) != 0 && *(s8 *)(arg0 + 0x206) != 0) {
            if (!(*(u16 *)(arg0 + 0x1F6) & 1)) {
                p = *(u8 **)(arg0 + 0x234);
                if (*(u8 *)(arg0 + 0x2BE) == 0) {
                    s32 r1 = func_80033604();
                    s32 r2 = func_80033604();
                    func_80037780(0x1F40, (s16)((*(u16 *)(arg0 + 0x66) + (r1 & 0xFF) * 0x10) - (r2 & 0xFF) * 0x10), p + 0x38, arg0 + 0x1E0);
                } else {
                    s32 r1, r2;
                    *(u16 *)(arg0 + 0x1E2) -= 0x1F4;
                    r1 = func_80033604();
                    r2 = func_80033604();
                    func_80037780(0x13E8, (s16)((*(u16 *)(arg0 + 0x66) + (r1 & 0xFF) * 0x10) - (r2 & 0xFF) * 0x10), p + 0x38, arg0 + 0x1E0);
                }
            }
            *(s16 *)(arg0 + 0x1F6) -= 1;
        }
        break;
    case 2: {
        s32 f1;
        *(s32 *)(arg0 + 4) = 0x01010000;
        if (*(s8 *)(arg0 + 0x2BF) <= 0) {
            *(s8 *)(arg0 + 0x2BF) = (func_80033604() & 0x10) + 0xF;
            *(u8 *)(arg0 + 0x2BE) = 0;
        }
        f1 = 0;
        if (func_80032e74(arg0, D_800c76b0.s18000.f1AA8, D_800c76b0.s18000.f1AB0, 0x200) == 0 &&
            *(u32 *)(arg0 + 0x28C) < 0xFA0U &&
            !(D_800c76b0.s18000.f1CEF & 0x80)) {
            u32 r = func_80033604() & 3;
            f1 = (r == 0);
        }
        if (f1 != 0) {
            *(s32 *)(arg0 + 4) = 0x010B0000;
        } else {
            s32 f2 = 0;
            if (*(u32 *)(arg0 + 0x28C) < 0xBB8U &&
                func_80032e74(arg0, D_800c76b0.s18000.f1AA8, D_800c76b0.s18000.f1AB0, 0x384) != 0) {
                f2 = func_80033604() & 1;
            }
            if (f2 != 0) {
                *(s32 *)(arg0 + 4) = 0x010C0000;
            } else if (func_80033604() & 1) {
                *(s32 *)(arg0 + 4) = 0x01020000;
            }
        }
        break;
    }
    }
}
