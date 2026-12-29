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
        u8 pad0[0x19B8];
        u8 *f19B8;
        u8 pad19BC[0xEC];
        s32 f1AA8;
        u8 pad1AAC[4];
        s32 f1AB0;
        u8 pad1AB4[0x32];
        s16 f1AE6;
        u8 pad1AE8[0x18A];
        s16 f1C72;
        u8 pad1C74[0x40];
        u8 *f1CB4;
        u8 pad1CB8[0x18];
        u8 *f1CD0;
        u8 pad1CD4[0x1B];
        u8 f1CEF;
    } s18000;
} GameState;

extern s32 func_80032b5c();
extern s32 func_80032d14();
extern s32 func_80032dbc();
extern s32 func_80032e74();
extern s32 func_8003307c();
extern s32 func_800334c8();
extern u32 func_80033604(void);
extern s32 func_80037780(u32, s16, void *, SVECTOR *);
extern s32 func_80052bd0();
extern s32 func_80052c6c();
extern s32 func_80059e00();
extern s32 func_800667d4();
extern s32 func_80077d18();
extern s32 func_80089d54();
extern GameState D_800c76b0;
extern s32 D_800e1134;
extern s32 D_800e1158;
extern s16 ovl31_D_8016c31a;
extern s16 ovl31_D_8016c31c;
extern s16 ovl31_D_8016c31e;

void ovl31_80164204(u8 *arg0, s32 arg1, s32 arg2) {
    u8 tbl[8] = { 50, 206, 40, 216, 0, 0, 80, 176 };
    SVECTOR sp18;
    s32 sp20[3];
    s16 sx, sz;

    *(u16 *)(arg0 + 0x2B6) |= 0x40;
    switch (*(u8 *)(arg0 + 6)) {
    case 0: {
        u32 r;
        u8 v;
        *(s32 *)(arg0 + 0x1E8) = 0x700;
        *(u8 *)(arg0 + 6) = 1;
        *(u8 *)(arg0 + 0x206) = 0;
        *(u16 *)(arg0 + 0x1F4) = 0;
        *(s16 *)(arg0 + 0x1F6) = 0;
        func_80032dbc(arg0, *(s16 *)(arg0 + 0x260), *(s16 *)(arg0 + 0x262), 0x40);
        r = func_80033604();
        v = tbl[((s32)(r & 0xFF) >> (func_80033604() & 3)) & 7];
        *(u16 *)(arg0 + 0x2B6) &= ~2;
        *(u8 *)(arg0 + 0x207) = v;
        ovl31_D_8016c31e = 0;
        if (func_80033604() & 1) {
            func_80077d18(0xA, arg0);
        }
    }
    case 1:
        if (!(*(u16 *)(arg0 + 0x2B6) & 2)) {
            if (ovl31_D_8016c31e != 0) {
                ovl31_D_8016c31e--;
                func_80032dbc(arg0, ovl31_D_8016c31a, ovl31_D_8016c31c, -0x20);
            } else {
                func_80032dbc(arg0, *(s16 *)(arg0 + 0x260), *(s16 *)(arg0 + 0x262), 0x40);
            }
        }
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80032e74(arg0, *(s16 *)(arg0 + 0x260), *(s16 *)(arg0 + 0x262), 0x200) != 0 || (*(u8 *)(arg0 + 0x206) & 0x40)) {
            sx = (((s32)*(s16 *)(arg0 + 0x1E0) << 4) / 3) >> 4;
            sz = (((s32)*(s16 *)(arg0 + 0x1E4) << 4) / 3) >> 4;
            *(s16 *)(arg0 + 0x1E0) -= sx;
            *(s16 *)(arg0 + 0x1E4) -= sz;
        }
        if (func_80032e74(arg0, *(s16 *)(arg0 + 0x260), *(s16 *)(arg0 + 0x262), 0x400) != 0 || (*(u8 *)(arg0 + 0x206) & 0x40)) {
            *(s16 *)(arg0 + 0x1E0) -= sx;
            *(s16 *)(arg0 + 0x1E4) -= sz;
        }
        if (*(u16 *)(arg0 + 0x2B6) & 0x200) {
            *(s8 *)(arg0 + 0x206) = -0x40;
            func_80077d18(0xB, arg0);
        }
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            u32 r = func_80033604();
            *(u8 *)(arg0 + 0x207) = tbl[((s32)(r & 0xFF) >> (func_80033604() & 3)) & 7];
            if (*(s8 *)(arg0 + 0x206) & 0x80) {
                if (!(*(u8 *)(arg0 + 0x206) & 0xF)) {
                    *(s32 *)(arg0 + 4) = 0x01030000;
                    if (func_80033604() & 1) {
                        *(s32 *)(arg0 + 4) = 0x010B0000;
                        *(s8 *)(arg0 + 0x2C2) = 4;
                    }
                    *(s8 *)(arg0 + 0x2CE) = 0x5A;
                    if (*(u8 *)(arg0 + 0x206) & 0x40) {
                        *(s8 *)(arg0 + 0x2BA) = 0x1E;
                        if (D_800c76b0.s18000.f1C72 < 0x1E) {
                            *(s8 *)(arg0 + 0x2BA) = 0;
                        }
                    }
                }
                *(u8 *)(arg0 + 0x206) -= 1;
            }
        }
        *(s16 *)(arg0 + 0x1E0) += 0xA;
        if (*(u32 *)(arg0 + 0x1AC) & 1) {
            *(u16 *)(arg0 + 0x1F4) += 1;
            if (*(s16 *)(arg0 + 0x1F4) >= 0x5B) {
                sp20[0] = *(s32 *)(arg0 + 0x120);
                sp20[1] = *(s32 *)(arg0 + 0x124);
                sp20[2] = *(s32 *)(arg0 + 0x128);
                func_800667d4(sp20, 0x6A4, 1, 0x500);
                if (D_800c76b0.s18000.f19B8 != 0) {
                    u8 *hit = D_800c76b0.s18000.f19B8;
                    ovl31_D_8016c31e = 4;
                    ovl31_D_8016c31a = *(u16 *)(hit + 0) + (*(u16 *)(hit + 4) >> 1);
                    ovl31_D_8016c31c = *(u16 *)(hit + 2) + (*(u16 *)(hit + 6) >> 1);
                }
            }
        } else {
            *(u16 *)(arg0 + 0x1F4) = 0;
        }
        if (*(s16 *)(arg0 + 0x1E0) >= 0xC9 && !(*(u8 *)(arg0 + 0x206) & 0x40)) {
            u8 *p0 = *(u8 **)(arg0 + 0x234) + 0xEE8;
            sp18.vx = 0x578;
            sp18.vy = 0;
            sp18.vz = 0;
            if (func_8003307c(p0, &D_800e1158, 0x5DC, &sp18) != 0 && D_800c76b0.s18000.f1CEF == 0) {
                s32 side = (((D_800c76b0.s18000.f1AE6 - (s16)func_80032d14(*(s16 *)(arg0 + 0x2A), *(s16 *)(arg0 + 0x32), (s16)D_800c76b0.s18000.f1AA8, (s16)D_800c76b0.s18000.f1AB0)) + 0x400) & 0xFFF) < 0x800;
                func_80059e00(0x14, 1);
                D_800c76b0.s18000.f1CD0 = arg0;
                D_800c76b0.s18000.f1CEF |= 0x80;
                *(s16 *)(arg0 + 0x1F6) = 6;
                *(u16 *)(arg0 + 0x2B6) |= 2;
                D_800e1134 = ((side | 2) << 16) + 0x02000000;
                func_80032dbc(arg0, D_800c76b0.s18000.f1AA8, D_800c76b0.s18000.f1AB0, -0x80);
                func_80077d18(7, arg0);
                func_80052bd0(3, 0);
                func_80052c6c(0xF, 0xFA, 0);
            }
        }
        if (*(u32 *)(arg0 + 0x28C) < 0x1194U && !(*(s8 *)(arg0 + 0x206) & 0x80)) {
            *(s8 *)(arg0 + 0x206) = -0x7F;
        }
        func_80032b5c(arg0, 0);
        break;
    }
    if (*(s16 *)(arg0 + 0x1F6) != 0) {
        u8 *p1;
        u8 *p2;
        func_80032dbc(arg0, D_800c76b0.s18000.f1AA8, D_800c76b0.s18000.f1AB0, -0x10);
        *(s16 *)(arg0 + 0x1F6) -= 1;
        sp18.vx = 0x76C;
        sp18.vy = 0x100 - ((func_80033604() & 0xFF) * 2);
        sp18.vz = 0x100 - ((func_80033604() & 0xFF) * 2);
        p1 = *(u8 **)(arg0 + 0x234);
        p1 += 0xEE8;
        func_80037780(((func_80033604() & 0xFF) * 4) + 0xC18, *(s16 *)(arg0 + 0x66), p1, &sp18);
        sp18.vx = 0x7D0;
        func_80037780((((func_80033604() & 0xFF) * 4) + 0xC18) | 0x10000, *(s16 *)(arg0 + 0x66), p1, &sp18);
        p2 = D_800c76b0.s18000.f1CB4;
        sp18.vx = 0x100 - ((func_80033604() & 0xFF) * 2);
        sp18.vy = -0xC8;
        sp18.vz = 0x100 - ((func_80033604() & 0xFF) * 2);
        func_80037780(((func_80033604() & 0xFF) * 4) + 0xC18, 0, p2 + 0x38, &sp18);
    }
}
