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
        u8 pad0[0x1AAA];
        s16 f1AAA;
        u8 pad1AAC[6];
        s16 f1AB2;
    } s18000;
} GameState;

extern s32 func_80032b5c();
extern s32 func_80032d14();
extern s32 func_800334c8();
extern u32 func_80033604(void);
extern s32 func_80035b84();
extern s32 func_80037780();
extern s32 func_80040e58();
extern s32 func_8004276c();
extern s32 func_80077d18();
extern s32 func_80089d54();
extern s32 ovl29_8016724c();
extern s32 ovl29_801673b4();
extern s32 ovl29_801674ec();
extern s32 ovl29_8016767c();
extern s32 ovl29_8016780c();
extern GameState D_800c76b0;
extern s32 D_800e9028;

void ovl29_801683f4(u8 *arg0, s32 arg1, s32 arg2) {
    s32 pad[4];
    MATRIX sp20;
    SVECTOR sp40;
    u8 *p208 = *(u8 **)(arg0 + 0x208);

    switch (*(u8 *)(arg0 + 6)) {
    case 0: {
        u8 *p = *(u8 **)(arg0 + 0x234) + 0x178;
        s16 ang = func_80032d14(*(s16 *)(arg0 + 0x2A), *(s16 *)(arg0 + 0x32), D_800c76b0.s18000.f1AAA, D_800c76b0.s18000.f1AB2) & 0xFF;
        sp40.vx = 0;
        sp40.vy = ang;
        sp40.vz = 0;
        func_80040e58(&sp40, &sp20);
        {
            s16 vx = 0x64;
            sp40.vx = vx;
            sp40.vy = 0;
            if ((u8)(*(u8 *)(arg0 + 0x26E) % 3U) == 0) {
                sp40.vy = 0x2BC;
            }
            if (((u32)arg0 << 1) & 1U) {
                *(s16 *)(arg0 + 0x2A) = vx;
            }
        }
        func_8004276c(&sp20, &sp40, &sp40);
        sp40.vx += *(u16 *)(p + 0x4E);
        sp40.vy += *(u16 *)(p + 0x52);
        sp40.vz += *(u16 *)(p + 0x56);
        if (*(u8 *)(arg0 + 5) != 0x10) {
            u8 r;
            func_80037780((((func_80033604() & 0xFF) * 8) + 0x17D0) | 0x10000, ang, &D_800e9028, &sp40);
            r = func_80033604() & 0x3F;
            sp40.vy -= (s32)r - 0x40;
            func_80037780(((func_80033604() & 0xFF) * 8) + 0x17D0, ang, &D_800e9028, &sp40);
        }
        if ((u32)(*(u8 *)(arg0 + 5) - 5) < 2U) {
            *(s8 *)(arg0 + 0x2C5) = 1;
        }
        if (*(u8 *)(arg0 + 0x26E) < 3U) {
            if (*(u8 *)(arg0 + 5) == 9) {
                ovl29_801674ec(arg0);
            }
            if (*(u8 *)(arg0 + 5) == 0x11) {
                ovl29_8016767c(arg0);
            }
            if (*(u8 *)(arg0 + 5) == 0xA) {
                ovl29_8016724c(arg0);
            }
            if (*(u8 *)(arg0 + 5) == 0xB) {
                ovl29_801673b4(arg0);
            }
        }
        if (*(u8 *)(arg0 + 5) == 0xE) {
            ovl29_8016780c(arg0);
        }
        if (*(u8 *)(arg0 + 5) == 0x10) {
            ovl29_8016724c(arg0);
        }
        if (!(*(u16 *)(arg0 + 0x2B8) & 0x100)) {
            *(s16 *)(arg0 + 0x1F2) = 0xA;
            *(s32 *)(arg0 + 4) = *(s32 *)(arg0 + 0x298);
            break;
        }
        *(s32 *)(arg0 + 0x1E8) = 0x0A000300;
        *(u8 *)(arg0 + 6) = 1;
        *(s8 *)(arg0 + 0x2BC) = 2;
        *(s8 *)(arg0 + 0x2BD) = 0;
        *(u8 *)(arg0 + 0x26F) |= 0x80;
        *(u16 *)(arg0 + 0x2B8) |= 0x11;
        func_80035b84(arg0);
        *(u8 *)(arg0 + 0x25C) |= 2;
    }
    case 1:
        if (*(u8 *)(arg0 + 0x1E9) < 0xFU) {
            u8 *p = *(u8 **)(arg0 + 0x234);
            sp40.vx = 0x40 - ((func_80033604() & 0xFF) >> 1);
            sp40.vy = 0;
            sp40.vz = 0x40 - ((func_80033604() & 0xFF) >> 1);
            func_80037780(((func_80033604() & 1) << 16) | 0xC00, (func_80033604() & 0xFF) * 0x10, p + 0x4A0, &sp40);
        }
        if ((u32)(*(u8 *)(arg0 + 0x1E9) - 0x51) < 0x1CU) {
            if (*(u8 *)(arg0 + 0x1E9) == 0x51) {
                func_80077d18(9, arg0);
            }
            {
                u8 *p1 = *(u8 **)(arg0 + 0x234);
                sp40.vx = 0x40 - ((func_80033604() & 0xFF) >> 1);
                sp40.vy = -0xC8;
                sp40.vz = 0x40 - ((func_80033604() & 0xFF) >> 1);
                func_80037780(((func_80033604() & 1) << 16) | 0xC00, (func_80033604() & 0xFF) * 0x10, p1 + 0x4A0, &sp40);
            }
            {
                u8 *p2 = *(u8 **)(arg0 + 0x234);
                sp40.vx = 0x100 - ((func_80033604() & 0xFF) * 2);
                sp40.vy = 0xD4 - ((func_80033604() & 0xFF) * 4);
                sp40.vz = 0x100 - ((func_80033604() & 0xFF) * 2);
                func_80037780(((func_80033604() & 1) << 16) | 0x17B8, (func_80033604() & 0xFF) * 0x10, p2 + 0x328, &sp40);
            }
        }
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
            *(u8 *)(arg0 + 6) = 2;
            *(s16 *)(arg0 + 0x1F4) = 0xD2;
            *(s8 *)(arg0 + 0x2BC) = 0;
            *(s8 *)(arg0 + 0x2BD) = 0;
            *(u16 *)(arg0 + 0x2B8) &= 0xFFDF;
            *(u32 *)arg0 |= 2;
        }
        func_80032b5c(arg0, 0);
        break;
    case 2:
        if (*(u8 *)(p208 + 0x18) != 0x10) {
            *(u8 *)(p208 + 0x18) -= 1;
            *(u8 *)(p208 + 0x40) -= 1;
        }
        if (*(u32 *)(p208 + 0x40) & 1) {
            *(u32 *)(p208 + 0x18) += 0x10100;
            *(u32 *)(p208 + 0x40) += 0x10100;
            *(s8 *)(p208 + 0x1B) = 1;
        }
        if (*(s16 *)(arg0 + 0x1F4) != 0) {
            *(u16 *)(p208 + 4) += 5;
            *(u16 *)(p208 + 6) += 5;
            *(s16 *)(arg0 + 0x1F4) -= 1;
        }
        break;
    }
}
