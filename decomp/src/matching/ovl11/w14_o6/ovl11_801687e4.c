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
        s32 f1AAC;
        s32 f1AB0;
    } s18000;
} GameState;

extern s32 func_80032d14(s32, s32, s32, s32);
extern u32 func_80033604(void);
extern s32 func_80037780();
extern void func_80040e58(void *, void *);
extern s32 func_8004276c();
extern s32 func_80077d18();
extern s32 func_80089c3c();
extern s32 func_80089d54();
extern GameState D_800c76b0;
extern s32 D_800e9028;

void ovl11_801687e4(u8 *arg0) {
    MATRIX sp10;
    SVECTOR sp30;
    u8 *p;

    switch (*(u8 *)(arg0 + 6)) {
    case 0: {
        s32 ang;
        p = *(u8 **)(arg0 + 0x29C);
        *(u8 *)(arg0 + 0x206) = *(u8 *)(p + 0x131);
        if (*(u8 *)(p + 0x131) == 3 || *(u8 *)(p + 0x131) == 6) {
            *(u8 *)(arg0 + 0x26E) = 3;
            return;
        }
        *(u16 *)(arg0 + 0x1F4) = *(u16 *)(p + 0x132);
        p = *(u8 **)(arg0 + 0x234);
        *(u8 *)(arg0 + 6) = 1;
        *(s32 *)(arg0 + 0x1E8) = (*(u8 *)(arg0 + 0x2B4) << 24) + 0xF00;
        *(u32 *)p &= ~0x40;
        if (*(u8 *)(arg0 + 0x2D5) == 0) {
            func_80077d18((func_80033604() & 1) ? 0xC : 0xD, arg0);
            *(u8 *)(arg0 + 0x2D5) = 0x96;
        }
        *(s16 *)(arg0 + 0x1E0) = 0x12C;
        *(s8 *)(arg0 + 0x207) = 0x32;
        *(s16 *)(arg0 + 0x1E2) = 0;
        *(s16 *)(arg0 + 0x1E4) = 0;
        *(s16 *)(arg0 + 0x1F6) = 0;
        ang = func_80032d14(*(s16 *)(arg0 + 0x2A), *(s16 *)(arg0 + 0x32), (s16)D_800c76b0.s18000.f1AA8, (s16)D_800c76b0.s18000.f1AB0);
        p = *(u8 **)(arg0 + 0x234) + *(s8 *)(arg0 + 0x206) * 0x178;
        func_80037780(((func_80033604() & 0xFF) * 8) + 0x1770, (s16)ang, p + 0x38, 0);
    }
    case 1:
        sp30.vx = 0;
        sp30.vy = *(u16 *)(arg0 + 0x1F4);
        sp30.vz = 0;
        func_80040e58(&sp30, &sp10);
        func_8004276c(&sp10, arg0 + 0x1E0, &sp30);
        func_80089d54(arg0, *(s32 *)(arg0 + 0x1A4), *(s32 *)(arg0 + 0x218), 0x100);
        *(s32 *)(arg0 + 0x28) += sp30.vx;
        *(s32 *)(arg0 + 0x30) += sp30.vz;
        *(s16 *)(arg0 + 0x1E0) -= *(s16 *)(arg0 + 0x1F6);
        *(s16 *)(arg0 + 0x1F6) += *(s8 *)(arg0 + 0x207);
        if (*(s16 *)(arg0 + 0x1E0) < 0) {
            *(u8 *)(arg0 + 6) = 6;
        }
        break;
    case 2:
        p = *(u8 **)(arg0 + 0x234);
        *(u8 *)(arg0 + 6) = 3;
        *(u8 *)(arg0 + 0x207) = (func_80033604() & 0x3F) + 0x1E;
        *(u16 *)(arg0 + 0x1F6) = *(u16 *)(p + 0x22);
        *(s16 *)(arg0 + 0x1F4) = 0x1000;
    case 3:
        *(s8 *)(arg0 + 0x207) -= 1;
        if (*(s8 *)(arg0 + 0x207) == -1) {
            *(u8 *)(arg0 + 6) = 4;
        }
        func_80089d54(arg0, *(s32 *)(arg0 + 0x1A4), *(s32 *)(arg0 + 0x218), 0x100);
        p = *(u8 **)(arg0 + 0x234);
        sp10 = *(MATRIX *)(p + 8);
        func_80089c3c(&D_800e9028, &sp10, p + 8, *(s16 *)(arg0 + 0x1F4));
        *(s32 *)(p + 0x20) = *(s16 *)(arg0 + 0x1F6);
        if (*(s16 *)(arg0 + 0x1F4) >= 0x401) {
            *(s16 *)(arg0 + 0x1F4) -= 0x200;
        }
        break;
    case 4:
        *(u8 *)(arg0 + 6) = 5;
        *(u8 *)(arg0 + 0x207) = 0x14;
    case 5:
        *(s8 *)(arg0 + 0x207) -= 1;
        if (*(s8 *)(arg0 + 0x207) == -1) {
            *(u8 *)(arg0 + 6) = 6;
        }
        func_80089d54(arg0, *(s32 *)(arg0 + 0x1A4), *(s32 *)(arg0 + 0x218), 0x100);
        p = *(u8 **)(arg0 + 0x234);
        sp10 = *(MATRIX *)(p + 8);
        func_80089c3c(&D_800e9028, &sp10, p + 8, *(s16 *)(arg0 + 0x1F4));
        *(s32 *)(p + 0x20) = *(s16 *)(arg0 + 0x1F6);
        *(s16 *)(arg0 + 0x1F4) += 0x99;
        break;
    case 6:
        p = *(u8 **)(arg0 + 0x234);
        *(u32 *)p &= ~0x40;
        *(s32 *)(arg0 + 4) = 0x01010000;
        if (func_80033604() & 1) {
            *(s32 *)(arg0 + 4) = 0x01020000;
        }
        break;
    }
}
