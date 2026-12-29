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
        u8 pad0[0x1A80];
        s32 f1A80;
    } s18000;
    u8 pad_gap[0x8000 - 0x1A84];
    struct {
        u8 pad0[0x1962];
        u8 f1962;
    } s20000;
} GameState;

extern s32 func_80032b5c();
extern s32 func_80032dbc();
extern s32 func_800334c8();
extern u32 func_80033604(void);
extern s32 func_80033680();
extern s32 func_80035b84();
extern s32 func_80037780();
extern s32 func_80038e98();
extern s32 func_80077d18();
extern s32 func_80089d54();
extern void ovl11_80167ba4(void *);
extern void ovl11_8016ae0c(void *, s32, s32);
extern GameState D_800c76b0;

void ovl11_8016a2ec(u8 *arg0, s32 arg1, s32 arg2) {
    s16 sp10[2] = { -450, 250 };
    SVECTOR sp18;
    u8 sp20[2] = { 2, 1 };

    if (*(u8 *)(arg0 + 0x2CD) == 1) {
        ovl11_8016ae0c(arg0, arg1, arg2);
        return;
    }

    switch (*(u8 *)(arg0 + 6)) {
    case 0: {
        u8 *p;
        if ((func_80033604() & 3) != 0 && D_800c76b0.s18000.f1A80 >= 0 && *(u8 *)(arg0 + 5) != 9 && *(u8 *)(arg0 + 5) != 0x11) {
            *(u8 *)(arg0 + 0x2CD) = 1;
            ovl11_8016ae0c(arg0, arg1, arg2);
            return;
        }
        if ((*(u8 *)(arg0 + 5) == 9 || *(u8 *)(arg0 + 5) == 0x11) && !(*(u16 *)(arg0 + 0x1AA) & 0x80)) {
            ovl11_80167ba4(arg0);
        }
        if ((((s32)(func_80033604() & 0xFF) >> (func_80033604() & 7)) & 3) != 0 && *(u8 *)(arg0 + 5) == 9) {
            *(u8 *)(arg0 + 0x2CD) = 1;
            ovl11_8016ae0c(arg0, arg1, arg2);
            return;
        }
        *(u8 *)(arg0 + 0x207) = (*(u16 *)(arg0 + 0x26C) & 0x20) >> 5;
        *(u16 *)(arg0 + 0x2B6) &= ~4;
        if (*(s8 *)(arg0 + 0x207) == 0) {
            *(u16 *)(arg0 + 0x2B6) |= 4;
        }
        *(u8 *)(arg0 + 6) = 1;
        *(s16 *)(arg0 + 0x1F6) = 10;
        *(s32 *)(arg0 + 0x1E8) = ((4 - *(s8 *)(arg0 + 0x207)) << 24) + 0x300;
        *(s16 *)(arg0 + 0x1E0) = sp10[*(s8 *)(arg0 + 0x207)];
        *(s16 *)(arg0 + 0x1E4) = 0;
        func_80032b5c(arg0, 0);
        *(u8 *)(arg0 + 0x25C) = 1;
        {
            u8 *base = *(u8 **)(arg0 + 0x234);
            *(u8 *)(arg0 + 0x26F) |= 0x80;
            p = base + 0xBC0;
            *(u32 *)(base + 0xBC0) |= (D_800c76b0.s20000.f1962 & 8) ? 0x4A : 0;
            *(u16 *)(p + 0x130) = *(u16 *)(arg0 + 0x66) + 0x800;
            *(s16 *)(p + 0x134) = 400;
            *(s16 *)(p + 0x132) = -100;
            *(s16 *)(p + 0x138) = 0;
            *(s16 *)(p + 0x136) = 10;
            *(s16 *)(p + 0x13C) = -50;
            *(s32 *)(p + 0x60) = 0x00101030;
            func_80037780(0xBB8, (func_80033604() & 0xFF) * 0x10, base + 0xBF8, 0);
            func_80038e98(5, 3, base + 0xBF8);
        }

        {
            u8 *base = *(u8 **)(arg0 + 0x234);
            p = base + 0xD38;
            if (!(*(u16 *)(arg0 + 0x2B6) & 0x20)) {
                u8 *b2;
                *(u32 *)(base + 0xD38) |= (D_800c76b0.s20000.f1962 & 8) ? 0x1062 : 0;
                *(u16 *)(p + 0x28) = *(u16 *)(arg0 + 0x66) + 0x800;
                *(s16 *)(p + 0x2C) = 100;
                *(s16 *)(p + 0x11E) = 0;
                *(s16 *)(p + 0x2A) = 0;
                *(u8 *)(p + 0x111) = 30;
                *(s16 *)(p + 0x2E) = 0;
                *(u16 *)(p + 0x30) = *(u16 *)(arg0 + 0x66);
                *(s16 *)(p + 0x32) = 0x400;
                b2 = *(u8 **)(arg0 + 0x234);
                *(u32 *)(b2 + 0xEB0) |= 0x80;
                p = b2 + 0xEB0;
                *(s32 *)(p + 0x130) = 0x40;
                *(s32 *)(p + 0x134) = 0x00101010;
            } else {
                *(u32 *)(base + 0xD38) = 0;
                *(u32 *)(p + 0x178) = 0;
                func_80038e98(5, 3, base + 0xEE8);
                *(u32 *)(p + 0x2F0) = 0;
                func_80038e98(5, 3, base + 0x1060);
            }
        }

        {
            u8 *base = *(u8 **)(arg0 + 0x234);
            p = base + 0x11A0;
            if (!(*(u16 *)(arg0 + 0x2B6) & 0x40) && !(func_80033604() & 1)) {
                *(u32 *)(base + 0x11A0) |= (D_800c76b0.s20000.f1962 & 8) ? 0x1062 : 0;
                *(u16 *)(p + 0x28) = *(u16 *)(arg0 + 0x66) + 0x800;
                *(s16 *)(p + 0x2C) = 100;
                *(s16 *)(p + 0x11E) = 0;
                *(s16 *)(p + 0x2A) = 0;
                *(u8 *)(p + 0x111) = 30;
                *(s16 *)(p + 0x2E) = 0;
                *(u16 *)(p + 0x30) = *(u16 *)(arg0 + 0x66);
                *(s16 *)(p + 0x32) = 0x400;
                *(u32 *)(base + 0x1318) |= 0x80;
                p = base + 0x1318;
                *(s32 *)(p + 0x130) = 0x40;
                *(s32 *)(p + 0x134) = 0x00101010;
            }
        }
        {
            u8 *b2 = *(u8 **)(arg0 + 0x234);
            *(u32 *)(b2 + 0x1028) |= 0x80;
            p = b2 + 0x1028;
            *(s32 *)(p + 0x130) = 0x40;
            *(s32 *)(p + 0x134) = 0x00101010;
        }

        p = *(u8 **)(arg0 + 0x234);
        *(s32 *)(p + 0x130) = 0x20;
        *(s32 *)(p + 0x134) = 0x20;
        *(u32 *)p |= 0x80;
        if (D_800c76b0.s20000.f1962 & 8) {
            u8 *b2 = *(u8 **)(arg0 + 0x234);
            p = b2 + 0x1780;
            *(s32 *)(b2 + 0xA8) = *(s32 *)(p + 0xA8);
            *(s32 *)(b2 + 0xAC) = *(s32 *)(p + 0xAC);
            *(s32 *)(b2 + 0xB0) = *(s32 *)(p + 0xB0);
            *(s32 *)(b2 + 0xB4) = *(s32 *)(p + 0xB4);
            *(u16 *)(b2 + 0xC4) = *(u16 *)(p + 0xC4);
            *(u16 *)(b2 + 0xC6) = *(u16 *)(p + 0xC6);
            *(s32 *)(b2 + 0xCC) = *(s32 *)(p + 0xCC);
            *(s32 *)(b2 + 0xC8) = *(s32 *)(p + 0xC8);
        }

        p = *(u8 **)(arg0 + 0x234);
        sp18.vx = 0;
        sp18.vy = -500;
        sp18.vz = 0;
        func_80037780(0x1F40, (s16)(*(u16 *)(arg0 + 0x66) + ((func_80033604() & 0xFF) * 0x10) - ((func_80033604() & 0xFF) * 0x10)), p + 0x38, &sp18);
        func_80037780((((func_80033604() & 0xFF) + 0xFA0) * 4) | 0x08000000U, (func_80033604() & 0xFF) * 0x10, p + 0x38, &sp18);
        func_80077d18(2, arg0);
        func_80035b84(arg0);
        *(s16 *)(arg0 + 0x1E0) = 0xB;
    }
    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        *(u8 *)(arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x400);
        func_80032b5c(arg0, 0);
        if (*(s16 *)(arg0 + 0x1F6) != 0) {
            if (!(*(u16 *)(arg0 + 0x1F6) & 1)) {
                u8 *p = *(u8 **)(arg0 + 0x234);
                func_80037780(0x1F40, (s16)(*(u16 *)(arg0 + 0x66) + ((func_80033604() & 0xFF) * 0x10) - ((func_80033604() & 0xFF) * 0x10)), p + 0x38, arg0 + 0x1E0);
                func_80037780(0x1F40, (s16)(*(u16 *)(arg0 + 0x66) + ((func_80033604() & 0xFF) * 0x10) - ((func_80033604() & 0xFF) * 0x10)), p + 0x38, arg0 + 0x1E0);
            }
            *(s16 *)(arg0 + 0x1F6) -= 1;
        }
        break;
    case 2:
        if (func_80033604() & 1) {
            *(u8 *)(arg0 + 6) = 5;
            return;
        }
        *(s32 *)(arg0 + 0x1E8) = (sp20[*(s8 *)(arg0 + 0x207)] << 24) + ((*(s8 *)(arg0 + 0x207) * 15 + 10) << 16) + 0x700;
        *(u8 *)(arg0 + 6) = 3;
    case 3:
        *(u8 *)(arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x200);
        if (*(u8 *)(arg0 + 0x1EA) == 0) {
            func_80033680(arg0, 0, 1);
        }
        break;
    case 4:
        *(s32 *)(arg0 + 4) = 0x07000000;
        break;
    case 5:
        *(u8 *)(arg0 + 6) = 6;
        *(s32 *)(arg0 + 0x1E8) = (*(u8 *)(arg0 + 0x2B4) << 24) + 0xF00;
        *(s16 *)(arg0 + 0x1F4) = (func_80033604() & 0x1F) + 0xF;
    case 6:
        *(s16 *)(arg0 + 0x1F4) -= 1;
        if (*(s16 *)(arg0 + 0x1F4) == -1) {
            *(u8 *)(arg0 + 6) = 3;
            *(s32 *)(arg0 + 0x1E8) = 0x01000700;
            *(u16 *)(arg0 + 0x2B6) &= ~4;
        }
        func_80032dbc(arg0, *(s16 *)(arg0 + 0x260), *(s16 *)(arg0 + 0x262), 8);
        func_800334c8(arg0, *(s32 *)(arg0 + 0x1A4), *(s32 *)(arg0 + 0x218), 0);
        func_80089d54(arg0, *(s32 *)(arg0 + 0x1A4), *(s32 *)(arg0 + 0x218), 0x100);
        func_80032b5c(arg0, 0);
        break;
    }
}
