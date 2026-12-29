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

extern u32 func_80033604(void);
extern s32 func_80037780();
extern s32 func_80040cf4();
extern s32 func_80040e58();
extern s32 func_800416bc();
extern s32 func_80041fe0();
extern s32 func_80077d18();
extern s32 func_80089d54();
extern s32 ovl11_80167910();
extern s32 ovl11_80167abc();
extern s32 ovl11_80167c88();

void ovl11_8016922c(u8 *arg0, s32 arg1, s32 arg2) {
    SVECTOR sp10;
    MATRIX sp18;
    MATRIX sp38;
    s32 pad[4];
    u8 *p;

    sp10.vx = 0;
    sp10.vy = 0;
    sp10.vz = 0;
    switch (*(u8 *)(arg0 + 6)) {
    case 0:
        *(u8 *)(arg0 + 6) = 1;
        *(s16 *)(arg0 + 0x1F4) = 0;
        *(s16 *)(arg0 + 0x1F6) = 1;
        *(s8 *)(arg0 + 0x206) = 0;
        if (*(u16 *)(arg0 + 0x26C) & 0x20) {
            *(s16 *)(arg0 + 0x1F6) = -1;
        }
        {
            u8 *q = *(u8 **)(arg0 + 0x234);
            sp10.vy = 0x12C;
            func_80037780(0x17D0, *(s16 *)(arg0 + 0x66), q + 0xBF8, &sp10);
        }
        *(s8 *)(arg0 + 0x1EA) = 0xF;
        if ((*(u32 *)(arg0 + 0x2C4) & 0xFF000000) == 0x01000000) {
            *(u32 *)(arg0 + 0x2C8) = *(u32 *)(arg0 + 0x2C4);
        }
        if (*(s16 *)(arg0 + 0x1F2) < 0) {
            u8 *p = *(u8 **)(arg0 + 0x234);
            *(s16 *)(arg0 + 0x1F2) = 0;
            *(s8 *)(arg0 + 0x206) = 1;
            func_80037780(0x31F40, (func_80033604() & 0xFF) * 0x10, p + 0xBF8, &sp10);
            *(s8 *)(arg0 + 0x1EA) = 0xF;
        }
        if (*(u8 *)(arg0 + 0x2D5) == 0) {
            func_80077d18(0xC, arg0);
            *(u8 *)(arg0 + 0x2D5) = 0x96;
        }
        if (*(u8 *)(arg0 + 5) == 0xA && !(*(u16 *)(arg0 + 0x1AA) & 0x80) && *(u8 *)(arg0 + 0x26E) < 3) {
            ovl11_80167910(arg0);
            *(u16 *)(arg0 + 0x2B6) |= 0x800;
        }
        *(s8 *)(arg0 + 0x207) = 0x18;
        if (*(u8 *)(arg0 + 5) == 0x10) {
            if (!(*(u16 *)(arg0 + 0x1AA) & 0x80) && *(u8 *)(arg0 + 0x2D6) >= 9) {
                ovl11_80167910(arg0);
                *(u16 *)(arg0 + 0x2B6) |= 0x800;
            }
            *(s8 *)(arg0 + 0x207) = 2;
            *(u8 *)(arg0 + 0x2D6) += 1;
        }
        if (*(u8 *)(arg0 + 5) == 0xF || *(u8 *)(arg0 + 5) == 0x12) {
            *(s8 *)(arg0 + 0x207) = 2;
        }
        if (*(u8 *)(arg0 + 5) == 0xB && *(u8 *)(arg0 + 0x26E) < 3) {
            ovl11_80167abc(arg0);
        }
        if (*(u8 *)(arg0 + 5) == 0xE) {
            ovl11_80167c88(arg0);
        }
    case 1:
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            goto done;
        }
        p = *(u8 **)(arg0 + 0x234);
        sp10.vz = -(*(s16 *)(arg0 + 0x1F4) * *(s8 *)(arg0 + 0x207) * 8) * *(s16 *)(arg0 + 0x1F6);
        func_80040e58(&sp10, &sp18);
        func_80041fe0(p + 8, &sp18);
        p += 0x178;
        func_800416bc(&sp18, &sp38);
        func_80040cf4(&sp38, p + 8);
        if ((*(s16 *)(arg0 + 0x1F4))++ >= 3) {
            *(u8 *)(arg0 + 6) = 2;
            *(s16 *)(arg0 + 0x1F4) = 0x10;
        }
        break;
    case 2:
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            goto done;
        }
        p = *(u8 **)(arg0 + 0x234);
        sp10.vz = -(*(s16 *)(arg0 + 0x1F4) * *(s8 *)(arg0 + 0x207)) * *(s16 *)(arg0 + 0x1F6);
        func_80040e58(&sp10, &sp18);
        func_80041fe0(p + 8, &sp18);
        p += 0x178;
        func_800416bc(&sp18, &sp38);
        func_80040cf4(&sp38, p + 8);
        if (--(*(s16 *)(arg0 + 0x1F4)) == -1) {
            *(u8 *)(arg0 + 6) = 3;
        }
        break;
    case 3:
        if (func_80089d54(arg0, arg1, arg2, 0x100) == 0) {
            break;
        }
    done:
        *(u32 *)(arg0 + 4) = *(u32 *)(arg0 + 0x2C8);
        *(s16 *)(arg0 + 0x136) = 0x1F4;
        *(s16 *)(arg0 + 0x138) = 0x1F4;
        *(s16 *)(arg0 + 0x12C) = 0x1F4;
        *(s16 *)(arg0 + 0x12E) = 0x1F4;
        *(s16 *)(arg0 + 0x134) = -0x5DC;
        *(s16 *)(arg0 + 0x13A) = 0x5DC;
        *(u16 *)(arg0 + 0x2B6) &= 0xFFED;
        *(u32 *)arg0 |= 0x0C000000;
        *(u16 *)(arg0 + 0x1AA) &= 0xDFFF;
        *(u8 *)(arg0 + 6) += 1;
        break;
    }
}
