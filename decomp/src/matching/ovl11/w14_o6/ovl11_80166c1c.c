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
        u8 pad0[0x1AA8];
        s32 f1AA8;
        u8 pad1AAC[4];
        s32 f1AB0;
        u8 pad1AB4[0x16E];
        u8 f1C22;
        u8 pad1C23[0xCC];
        u8 f1CEF;
        u8 pad1CF0[0x4C];
        u32 *f1D3C;
    } s18000;
} GameState;

extern s32 func_80032b5c();
extern s32 func_80032dbc();
extern s32 func_80032e74();
extern s32 func_80032fac();
extern s32 func_800334c8();
extern u32 func_80033604(void);
extern s32 func_80037780();
extern s32 func_80040cf4();
extern s32 func_80040e58();
extern s32 func_80041fe0();
extern s32 func_80077d18();
extern s32 func_80089d54();
extern void ovl11_8016738c();
extern void ovl11_80167910();
extern void ovl11_80167c88();
extern GameState D_800c76b0;
extern s32 D_800e1158;
extern u8 ovl11_D_8016e554[];

void ovl11_80166c1c(u8 *arg0, s32 arg1, s32 arg2) {
    SVECTOR sp10;
    MATRIX sp18;
    s32 pad[4];
    u32 dist = *(u32 *)(arg0 + 0x28C);
    u8 *p;

    if (*(u8 *)(arg0 + 0x2BE) == 1) {
        ovl11_8016738c(arg0, arg1, arg2);
        return;
    }
    switch (*(u8 *)(arg0 + 6)) {
    case 0: {
        u8 saved;
        s32 off;
        u8 v;
        if (*(u8 *)(arg0 + 0x2B4) != *(u8 *)(arg0 + 0x1E8)) {
            *(s32 *)(arg0 + 0x1E8) = (*(u8 *)(arg0 + 0x2B4) << 24) + 0xF00;
        }
        if (*(u8 *)(arg0 + 0x2D5) == 0) {
            func_80077d18(!(func_80033604() & 1) ? 0xC : 0xB, arg0);
            *(u8 *)(arg0 + 0x2D5) = 0x96;
        }
        *(s8 *)(arg0 + 0x207) = 0x18;
        if (*(u8 *)(arg0 + 5) == 0x10) {
            if (!(*(u16 *)(arg0 + 0x1AA) & 0x80) && *(u8 *)(arg0 + 0x2D6) >= 9U) {
                ovl11_80167910(arg0);
                *(u16 *)(arg0 + 0x2B6) |= 0x800;
            }
            *(s8 *)(arg0 + 0x207) = 2;
            *(u8 *)(arg0 + 0x2D6) += 1;
        }
        saved = *(u8 *)(arg0 + 0x1E9);
        *(u8 *)(arg0 + 0x1E9) = 0;
        func_800334c8(arg0, *(s32 *)(arg0 + 0x1A4), *(s32 *)(arg0 + 0x218), 0);
        off = 0;
        *(u8 *)(arg0 + 0x1E9) = saved;
        func_800334c8(arg0, *(s32 *)(arg0 + 0x1A4), *(s32 *)(arg0 + 0x218), 0);
        *(u8 *)(arg0 + 6) = 1;
        *(s16 *)(arg0 + 0x1F6) = 1;
        *(s16 *)(arg0 + 0x1F4) = 0;
        v = *(u8 *)(arg0 + 0x2BF) - ovl11_D_8016e554[*(u8 *)(arg0 + 5) - 1];
        *(u8 *)(arg0 + 0x2BF) = v;
        if (!(*(u16 *)(arg0 + 0x1AA) & 0x40) && (s8)v <= 0 && *(s16 *)(arg0 + 0x1F2) >= 0x51) {
            *(u8 *)(arg0 + 0x2BF) = (func_80033604() & 0xF) + 0x10;
        }
        if (*(u16 *)(arg0 + 0x26C) & 0x20) {
            *(s16 *)(arg0 + 0x1F6) = -1;
            off = 0x800;
        }
        if (*(u8 *)(arg0 + 5) != 0x10) {
            if ((u8)(*(u8 *)(arg0 + 0x26E) % 3U) != 0) {
                p = *(u8 **)(arg0 + 0x234) + 0xBC0;
                sp10.vx = *(u16 *)(p + 0x1E) - (*(s16 *)(arg0 + 0x1F6) * 0x64);
                sp10.vy = *(u16 *)(p + 0x22) + 0x12C;
                sp10.vz = *(u16 *)(p + 0x26);
                p = *(u8 **)(arg0 + 0x234);
                func_80037780(0x17D0, (s16)(*(u16 *)(arg0 + 0x66) - off), p + 0x38, &sp10);
            } else {
                u8 *p2 = *(u8 **)(arg0 + 0x234);
                sp10.vx = 0;
                sp10.vy = 0x320;
                sp10.vz = 0;
                func_80037780(0x17D0, (s16)(*(u16 *)(arg0 + 0x66) - off), p2 + 0x1B0, &sp10);
            }
        }
        func_80032dbc(arg0, *(s16 *)(arg0 + 0x260), *(s16 *)(arg0 + 0x262), 0x10);
        if (*(u8 *)(arg0 + 5) == 0xE) {
            ovl11_80167c88(arg0);
        }
    }
    case 1:
        func_80032dbc(arg0, *(s16 *)(arg0 + 0x260), *(s16 *)(arg0 + 0x262), 0x10);
        func_800334c8(arg0, *(s32 *)(arg0 + 0x1A4), *(s32 *)(arg0 + 0x218), 0);
        *(s16 *)(arg0 + 0x1E0) >>= 1;
        *(s16 *)(arg0 + 0x1E4) >>= 1;
        func_80089d54(arg0, *(s32 *)(arg0 + 0x1A4), *(s32 *)(arg0 + 0x218), 0x100);
        p = *(u8 **)(arg0 + 0x234);
        sp10.vx = 0;
        sp10.vy = 0;
        sp10.vz = -(*(s16 *)(arg0 + 0x1F4) * *(s8 *)(arg0 + 0x207) * 8) * *(s16 *)(arg0 + 0x1F6);
        func_80040e58(&sp10, &sp18);
        func_80041fe0(p + 8, &sp18);
        sp10.vx = 0;
        sp10.vy = 0;
        {
            s32 k = *(s16 *)(arg0 + 0x1F6) * 8;
            sp10.vz = (*(s16 *)(arg0 + 0x1F4) * *(s8 *)(arg0 + 0x207)) * k;
        }
        p += 0x178;
        func_80040e58(&sp10, &sp18);
        func_80040cf4(&sp18, p + 8);
        if ((*(s16 *)(arg0 + 0x1F4))++ >= 3) {
            *(u8 *)(arg0 + 6) = 2;
            *(s16 *)(arg0 + 0x1F4) = 0x10;
            if (*(u8 *)(arg0 + 5) == 0xE) {
                ovl11_80167c88(arg0);
            }
        }
        break;
    case 2:
        func_80032dbc(arg0, *(s16 *)(arg0 + 0x260), *(s16 *)(arg0 + 0x262), 0x10);
        func_800334c8(arg0, *(s32 *)(arg0 + 0x1A4), *(s32 *)(arg0 + 0x218), 0);
        func_80089d54(arg0, *(s32 *)(arg0 + 0x1A4), *(s32 *)(arg0 + 0x218), 0x100);
        p = *(u8 **)(arg0 + 0x234);
        sp10.vx = 0;
        sp10.vy = 0;
        sp10.vz = -(*(s16 *)(arg0 + 0x1F4) * *(s8 *)(arg0 + 0x207)) * *(s16 *)(arg0 + 0x1F6);
        func_80040e58(&sp10, &sp18);
        func_80041fe0(p + 8, &sp18);
        sp10.vx = 0;
        sp10.vy = 0;
        sp10.vz = *(s16 *)(arg0 + 0x1F4) * *(s8 *)(arg0 + 0x207) * *(s16 *)(arg0 + 0x1F6);
        p += 0x178;
        func_80040e58(&sp10, &sp18);
        func_80040cf4(&sp18, p + 8);
        *(s16 *)(arg0 + 0x1F4) -= 1;
        if (*(s16 *)(arg0 + 0x1F4) == -1) {
            *(u8 *)(arg0 + 6) = 3;
        }
        if (dist < 0x514U && !(D_800c76b0.s18000.f1CEF & 0x80) && *(u8 *)(arg0 + 0x1A2) == D_800c76b0.s18000.f1C22 && !(*D_800c76b0.s18000.f1D3C & 1)) {
            if (!(*(u16 *)(arg0 + 0x2B6) & 0x20) && func_80032fac(arg0 + 0x28, &D_800e1158, (s16)(*(u16 *)(arg0 + 0x66) + 0x100), 0x120) == 0) {
                *(s32 *)(arg0 + 4) = 0x01030000;
            }
            if (!(*(u16 *)(arg0 + 0x2B6) & 0x40) && func_80032fac(arg0 + 0x28, &D_800e1158, (s16)(*(u16 *)(arg0 + 0x66) - 0x100), 0x120) == 0) {
                *(s32 *)(arg0 + 4) = 0x01030000;
            }
        }
        break;
    case 3: {
        s32 flag1, flag2;
        if (*(u8 *)(arg0 + 5) == 0xE) {
            ovl11_80167c88(arg0);
        }
        flag1 = 0;
        if (func_80032e74(arg0, D_800c76b0.s18000.f1AA8, D_800c76b0.s18000.f1AB0, 0x200) == 0 && *(u32 *)(arg0 + 0x28C) < 0xFA0U && !(D_800c76b0.s18000.f1CEF & 0x80)) {
            u32 r = func_80033604() & 0xF;
            flag1 = (r == 0);
        }
        if (flag1 != 0) {
            *(s32 *)(arg0 + 4) = 0x010B0000;
            return;
        }
        flag2 = 0;
        if (func_80032e74(arg0, D_800c76b0.s18000.f1AA8, D_800c76b0.s18000.f1AB0, 0x400) != 0) {
            flag2 = func_80033604() & 1;
        }
        if (flag2 != 0) {
            *(s32 *)(arg0 + 4) = 0x010C0000;
            return;
        }
        if (func_80033604() & 1) {
            *(s32 *)(arg0 + 4) = 0x01020000;
            return;
        }
        *(s32 *)(arg0 + 4) = 0x01010000;
        if (*(u8 *)(arg0 + 0x2B4) == *(u8 *)(arg0 + 0x1E8)) {
            *(s32 *)(arg0 + 4) = 0x01010100;
            *(s8 *)(arg0 + 0x207) = (func_80033604() & 0xF) * 2;
            *(s16 *)(arg0 + 0x1F4) = 0x1E;
            *(s8 *)(arg0 + 0x206) = (func_80033604() & 0x1F) + 0x1E;
            *(s16 *)(arg0 + 0x1F6) = (func_80033604() & 0xFF) + 0x12C;
            break;
        }
        return;
    }
    }
    if (*(u8 *)(arg0 + 0x2B4) == *(u8 *)(arg0 + 0x1E8)) {
        func_80032b5c(arg0, 0);
    }
}
