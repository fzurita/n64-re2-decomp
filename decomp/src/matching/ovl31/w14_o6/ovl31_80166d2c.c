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
    s16 x;
    s16 z;
} Point2S;

typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1AA8];
        s32 f1AA8;
        s32 f1AAC;
        s32 f1AB0;
    } s18000;
} GameState;

extern s32 func_80032d14(s32, s32, s32, s32);
extern s32 func_80032dbc();
extern s32 func_800334c8();
extern u32 func_80033604(void);
extern u32 func_80040bb4(s32);
extern s32 func_8004dcb8();
extern void func_80052c6c(s32, s32, s32);
extern s32 func_80077d18();
extern s32 func_80089d54();
extern void ovl31_8016b9c8();
extern GameState D_800c76b0;
extern Point2S ovl31_D_8016c2b0[];
extern u8 ovl31_D_8016c2d0;
extern u8 ovl31_D_8016c2d4[];

void ovl31_80166d2c(u8 *arg0, s32 arg1, s32 arg2) {
    s32 pad1[4];
    SVECTOR sp20;
    s32 pad2[2];
    s16 tx;
    s16 tz;

    if (*(u8 *)(arg0 + 6) == 0) {
        *(u8 *)(arg0 + 0x206) = ovl31_D_8016c2d4[(func_80033604() & 0xFF) % ovl31_D_8016c2d0];
    }
    tx = ovl31_D_8016c2b0[*(s8 *)(arg0 + 0x206)].x;
    tz = ovl31_D_8016c2b0[*(s8 *)(arg0 + 0x206)].z;
    *(u16 *)(arg0 + 0x1F4) += 1;

    switch (*(u8 *)(arg0 + 6)) {
    case 0:
        *(s32 *)(arg0 + 0x1E8) = 0x06000700;
        *(u8 *)(arg0 + 6) = 1;
        *(s16 *)(arg0 + 0x2C0) = 0;
        *(s8 *)(arg0 + 0x207) = 0;
        *(s8 *)(arg0 + 0x2D7) = 0;
        *(s16 *)(arg0 + 0x2D4) = 0;
        *(u16 *)(arg0 + 0x2B6) &= ~2;
        func_80052c6c(8, 0x50, 0xF);
    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        func_80032dbc(arg0, tx, tz, 0x10);
        func_80089d54(arg0, arg1, arg2, 0x200);
        if (*(u8 *)(arg0 + 0x1E9) == 0x13) {
            *(u8 *)(arg0 + 6) = 2;
            *(s16 *)(arg0 + 0x1E2) = -0x44C;
            *(s8 *)(arg0 + 0x207) = 0x12;
            if (*(u8 *)(arg0 + 5) == 0x11) {
                *(s16 *)(arg0 + 0x1E2) = -0x320;
                *(s8 *)(arg0 + 0x207) = 0x10;
            }
            *(s16 *)(arg0 + 0x1E4) = 0;
            *(s16 *)(arg0 + 0x1F4) = 0;
            *(u16 *)(arg0 + 0x2B6) |= 4;
            func_80032dbc(arg0, tx, tz, 0x20);
            *(u16 *)(arg0 + 0x2B6) |= 0x80;
            func_80077d18(2, arg0);
        }
        break;
    case 2:
        func_80032dbc(arg0, tx, tz, 0x40);
        *(u8 *)(arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x200);
        *(s32 *)(arg0 + 0x2C) += *(s16 *)(arg0 + 0x1E2);
        *(s16 *)(arg0 + 0x1E2) = *(u16 *)(arg0 + 0x1E2) + 0x78 - *(u16 *)(arg0 + 0x2C0);
        *(s16 *)(arg0 + 0x2C0) += 2;
        break;
    case 3:
        *(s32 *)(arg0 + 0x1E8) = 0x0D000F00;
        *(u8 *)(arg0 + 6) = 4;
    case 4:
        func_80032dbc(arg0, D_800c76b0.s18000.f1AA8, D_800c76b0.s18000.f1AB0, 0x20);
        if (*(u16 *)(arg0 + 0x2B6) & 0x10) {
            func_80032dbc(arg0, D_800c76b0.s18000.f1AA8, D_800c76b0.s18000.f1AB0, 0x20);
        }
        func_80089d54(arg0, arg1, arg2, 0x100);
        *(s32 *)(arg0 + 0x2C) += *(s16 *)(arg0 + 0x1E2);
        *(s16 *)(arg0 + 0x1E2) = *(u16 *)(arg0 + 0x1E2) + 0x78 - *(u16 *)(arg0 + 0x2C0);
        *(s16 *)(arg0 + 0x2C0) += 2;
        if (*(s16 *)(arg0 + 0x1E2) > 0 && !(*(u16 *)(arg0 + 0x2B6) & 0x10)) {
            *(u16 *)(arg0 + 0x2B6) |= 0x10;
            *(s32 *)(arg0 + 0x1E8) = 0x0E000F00;
        }
        *(s32 *)(arg0 + 0x28) += *(s16 *)(arg0 + 0x1E0);
        *(s32 *)(arg0 + 0x30) += *(s16 *)(arg0 + 0x1E4);
        func_8004dcb8(arg0, 0x400);
        *(s32 *)(arg0 + 0x28) -= *(s16 *)(arg0 + 0x1E0);
        *(s32 *)(arg0 + 0x30) -= *(s16 *)(arg0 + 0x1E4);
        {
            s32 fy = *(s16 *)(arg0 + 0x25E);
            if (fy < *(s32 *)(arg0 + 0x2C)) {
                *(s32 *)(arg0 + 4) = 0x01060000;
                *(s32 *)(arg0 + 0x2C) = fy;
                *(s16 *)(arg0 + 0x1E2) = 0;
                if (*(s16 *)(arg0 + 0x25E) == -0xE10) {
                    *(u16 *)(arg0 + 0x2B6) |= 0x20;
                }
                func_80052c6c(8, 0x64, 0);
            }
        }
        if (*(s32 *)(arg0 + 0x2C) < -0xED8) {
            *(u8 *)(arg0 + 0x1A2) = 2;
        }
        if (*(s32 *)(arg0 + 0x2C) >= -0xE0F) {
            *(u8 *)(arg0 + 0x1A2) = 0;
        }
        break;
    }

    if (*(s8 *)(arg0 + 0x207) != 0) {
        s32 dx = tx - *(s32 *)(arg0 + 0x28);
        s32 dz = tz - *(s32 *)(arg0 + 0x30);
        sp20.vx = func_80040bb4(dx * dx + dz * dz) / *(s8 *)(arg0 + 0x207);
        sp20.vy = *(u16 *)(arg0 + 0x1E2);
        sp20.vz = 0;
        ovl31_8016b9c8(arg0, (s16)func_80032d14(*(s16 *)(arg0 + 0x2A), *(s16 *)(arg0 + 0x32), tx, tz), &sp20);
        *(s32 *)(arg0 + 0x28) += *(s16 *)(arg0 + 0x1E0);
        *(s32 *)(arg0 + 0x30) += *(s16 *)(arg0 + 0x1E4);
        *(s8 *)(arg0 + 0x207) -= 1;
    }
}
