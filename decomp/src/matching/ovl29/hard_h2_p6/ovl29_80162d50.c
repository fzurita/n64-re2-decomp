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
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1A5C];
        u32 f1A5C;
        u8 pad1A60[0x48];
        s32 f1AA8;
        u8 pad1AAC[4];
        s32 f1AB0;
        u8 pad1AB4[0x32];
        s16 f1AE6;
        u8 pad1AE8[0x18A];
        s16 f1C72;
        u8 pad1C74[0x30];
        s32 f1CA4;
        s32 f1CA8;
        u8 pad1CAC[8];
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
extern s32 func_80037780();
extern s32 func_8004276c();
extern s32 func_80052bd0();
extern s32 func_80052c6c();
extern s32 func_80059e00();
extern s32 func_80069f1c();
extern s32 func_80077d18();
extern s32 func_80089d54();
extern s32 ovl29_80166c64();
extern s32 ovl29_80169528();
extern GameState D_800c76b0;
extern s32 D_800e1134;
extern s32 D_800e1158;
extern s32 D_8011270c;

void ovl29_80162d50(u8 *arg0, s32 arg1, s32 arg2) {
    SVECTOR sp10;
    SVECTOR sp18;
    MATRIX sp20;
    s32 r;

    switch (*(u8 *)(arg0 + 6)) {
    case 0:
        *(s32 *)(arg0 + 0x1E8) = 0x06000F00;
        *(u8 *)(arg0 + 6) = 1;
        func_800334c8(arg0, arg1, arg2, 0);
        *(s8 *)(arg0 + 0x207) = 0;
        *(s8 *)(arg0 + 0x206) = 0;
        *(s16 *)(arg0 + 0x1F6) = 0;
        if (D_800c76b0.s18000.f1C72 >= 0x3D) {
            *(u8 *)(arg0 + 0x1E9) = 0xF;
            func_800334c8(arg0, arg1, arg2, 0);
        }
    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        if (*(u8 *)(arg0 + 0x1EA) != 0) {
            *(s16 *)(arg0 + 0x1E0) >>= 1;
            *(s16 *)(arg0 + 0x1E4) >>= 1;
        }
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            *(s32 *)(arg0 + 4) = 0x01010000;
            *(s8 *)(arg0 + 0x2B6) = 0x14;
            *(u16 *)(arg0 + 0x2B8) &= 0xFF7F;
        }
        func_80032b5c(arg0, 0);
        if ((u32)(*(u8 *)(arg0 + 0x1E9) - 6) < 0xDU && *(s8 *)(arg0 + 0x207) == 0) {
            func_80032dbc(arg0, D_800c76b0.s18000.f1AA8, D_800c76b0.s18000.f1AB0, 8);
            if (*(u32 *)(arg0 + 0x28C) >= 0xED9U || func_80032e74(arg0, D_800c76b0.s18000.f1AA8, D_800c76b0.s18000.f1AB0, 0x590) != 0) {
                *(s32 *)(arg0 + 4) = 0x01010000;
                *(s8 *)(arg0 + 0x2B6) = 0xA;
            }
        }
        if (*(u8 *)(arg0 + 0x1E9) == 0x28 && *(u32 *)(arg0 + 0x28C) < 0xBB8U && *(s8 *)(arg0 + 0x207) == 0) {
            *(s32 *)(arg0 + 0x1E8) = 0x07000F00;
            *(s8 *)(arg0 + 0x207) = 1;
            if ((D_800c76b0.s18000.f1CEF & 0x80) && D_800c76b0.s18000.f1C72 > 0) {
                D_800c76b0.s18000.f1CEF = 0;
            }
        }
        if (**(u32 **)(arg0 + 0x214) & 0x30000) {
            s32 hit;
            *(u16 *)(arg0 + 0x2B8) |= 0x80;
            func_80032dbc(arg0, D_800c76b0.s18000.f1AA8, D_800c76b0.s18000.f1AB0, 0x20);
            if (*(s8 *)(arg0 + 0x207) != 0) {
                if (func_80032e74(arg0, D_800c76b0.s18000.f1AA8, D_800c76b0.s18000.f1AB0, 0x400) != 0) {
                    *(u16 *)(arg0 + 0x66) += 0x80;
                }
            }
            sp10.vy = -0x12C;
            sp10.vx = 0;
            sp10.vz = 0;
            sp18.vx = 0;
            sp18.vy = 0x190;
            sp18.vz = 0;
            ovl29_80169528(arg0, &sp20);
            hit = 0;
            if (func_8003307c(&sp20, &D_800e1158, 0x4B0, &sp10) != 0 || func_8003307c(&sp20, &D_800e1158, 0x4B0, &sp18) != 0) {
                hit = 1;
            }
            if (hit != 0 && D_800c76b0.s18000.f1CEF == 0) {
                s32 ang;
                s32 cond;
                s32 side;
                do {
                    do {
                        ang = ((D_800c76b0.s18000.f1AE6 - (s16)(func_80032d14(*(s16 *)(arg0 + 0x2A), *(s16 *)(arg0 + 0x32), (s16)D_800c76b0.s18000.f1AA8, (s16)D_800c76b0.s18000.f1AB0) - 0x400)) + 0x400) & 0xFFF;
                    } while (0);
                } while (0);
                cond = (ang < 0x800);
                side = cond;
                if ((((u32)side) << 1) & 1U) {
                    side = 0;
                }
                if (*(s8 *)(arg0 + 0x207) != 0) {
                    side = cond ^ 1;
                }
                func_80059e00(0x14, 1);
                D_800c76b0.s18000.f1CD0 = arg0;
                D_800c76b0.s18000.f1CEF |= 0x80;
                D_800c76b0.s18000.f1CA4 = *(s32 *)(arg0 + 0x224);
                D_800c76b0.s18000.f1CA8 = *(s32 *)(arg0 + 0x228);
                D_800e1134 = ((side | 2) << 16) + 0x02000000;
                *(s8 *)(arg0 + 0x206) = 6;
                *(u16 *)(arg0 + 0x2B8) &= ~1;
                func_80077d18(3, arg0);
                ovl29_80166c64(arg0);
                func_80052bd0(8, 0);
                func_80052c6c(8, 0xFA, 4);
            }
            sp10.vx = 0;
            sp10.vy = 0x3E8;
            sp10.vz = 0;
            func_8004276c(&sp20, &sp10, &sp10);
            sp20.t[0] += sp10.vx;
            sp20.t[1] += sp10.vy;
            sp20.t[2] += sp10.vz;
            func_80069f1c(sp20.t, 0x258, 0x8000, 1);
            if (D_8011270c != 0) {
                u8 *p0 = *(u8 **)(arg0 + 0x234);
                u8 *p0b;
                sp10.vx = 0;
                sp10.vy = 0x3E8;
                sp10.vz = 0;
                *(MATRIX *)(p0 + 0x908) = sp20;
                p0b = p0 + 0x908;
                func_80037780(0x01061FA0, *(s16 *)(arg0 + 0x66), p0b, &sp10);
                sp10.vx = (u16)sp10.vx - ((func_80033604() & 0x7F) - 0x40U);
                func_80037780(0x01061FA0, *(s16 *)(arg0 + 0x66), p0b, &sp10);
                sp10.vy = (u16)sp10.vy - ((func_80033604() & 0xFF) - 0x80U);
                func_80037780(0x01061FA0, *(s16 *)(arg0 + 0x66), p0b, &sp10);
                sp10.vz = (u16)sp10.vz - ((func_80033604() & 0x7F) - 0x40U);
                func_80037780(0x01061FA0, *(s16 *)(arg0 + 0x66), p0b, &sp10);
                if (*(s16 *)(arg0 + 0x1F6) == 0) {
                    func_80077d18(7, arg0);
                    *(s16 *)(arg0 + 0x1F6) = 7;
                }
            }
        }
        D_800c76b0.s18000.f1A5C &= ~8;
        if (*(s16 *)(arg0 + 0x1F6) != 0) {
            *(s16 *)(arg0 + 0x1F6) -= 1;
            D_800c76b0.s18000.f1A5C |= 8;
        }
        if (*(s8 *)(arg0 + 0x206) != 0) {
            u8 *p1;
            u8 *p1b;
            u8 *p2;
            *(s8 *)(arg0 + 0x206) -= 1;
            ovl29_80169528(arg0, &sp20);
            sp10.vx = 0x100 - ((func_80033604() & 0xFF) * 2);
            sp10.vy = 0x4E8 - ((func_80033604() & 0xFF) * 2);
            sp10.vz = 0x100 - ((func_80033604() & 0xFF) * 2);
            p1 = *(u8 **)(arg0 + 0x234);
            *(MATRIX *)(p1 + 0x908) = sp20;
            p1b = p1 + 0x908;
            func_80037780(((func_80033604() & 0xFF) * 4) | 0x1000, *(s16 *)(arg0 + 0x66), p1b, &sp10);
            p2 = D_800c76b0.s18000.f1CB4;
            sp10.vx = 0x100 - ((func_80033604() & 0xFF) * 2);
            sp10.vy = 0;
            sp10.vz = 0x100 - ((func_80033604() & 0xFF) * 2);
            func_80037780(((func_80033604() & 0xFF) * 4) | 0x1000, 0, p2 + 0x38, &sp10);
        }
        break;
    }
}
