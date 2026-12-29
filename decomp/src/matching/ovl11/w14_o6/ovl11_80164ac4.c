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

extern u32 func_80033604(void);
extern s32 func_80033680();
extern s32 func_80037780();
extern s32 func_80077d18();
extern s32 func_80089d54();

void ovl11_80164ac4(u8 *arg0, s32 arg1, s32 arg2) {
    u8 sp10[3][2] = { { 1, 2 }, { 23, 22 }, { 8, 9 } };
    SVECTOR sp18;
    u16 sp20[16] = {
        90, 30, 170, 160, 10, 40, 100, 50,
        110, 20, 35, 70, 30, 180, 30, 60
    };

    switch (*(u8 *)(arg0 + 6)) {
    case 0:
        *(u8 *)(arg0 + 0x206) = func_80033604() & 1;
        *(u16 *)(arg0 + 0x2B6) &= ~4;
        if (*(s8 *)(arg0 + 0x206) != 0) {
            *(u16 *)(arg0 + 0x2B6) |= 4;
        }
        *(s32 *)(arg0 + 0x1E8) = (sp10[0][*(s8 *)(arg0 + 0x206)] << 24) + ((*(s8 *)(arg0 + 0x206) * 5 + 10) << 16) + 0xF00;
        *(u8 *)(arg0 + 6) = 1;
        *(u8 *)(arg0 + 0x2BE) = 0;
        *(u8 *)(arg0 + 0x207) = 0;
        *(u16 *)(arg0 + 0x2B6) |= 0x202;
        *(u32 *)arg0 = (*(u32 *)arg0 & ~0x0C000000U) | 0x04000000U;
        *(u8 *)(arg0 + 0x26F) |= 0x80;
        *(u16 *)(arg0 + 0x1AA) |= 0x2000;
        if (*(u8 *)(arg0 + 0x2D5) == 0) {
            func_80077d18((func_80033604() & 1) ? 0xC : 0xD, arg0);
            *(u8 *)(arg0 + 0x2D5) = 0x96;
        }
        *(s16 *)(arg0 + 0x1F4) = 0;
        *(s16 *)(arg0 + 0x1E0) = 0xB;
    case 1:
        *(u8 *)(arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x100);
        if (*(u16 *)(arg0 + 0x136) >= 0x15U) {
            *(u16 *)(arg0 + 0x136) -= 10;
            *(u16 *)(arg0 + 0x138) -= 10;
            if (*(u16 *)(arg0 + 0x12C) >= 0xC9U) {
                *(u16 *)(arg0 + 0x12C) -= 10;
                *(u16 *)(arg0 + 0x12E) -= 10;
            }
        }
        if (*(u8 *)(arg0 + 0x1EA) == 0 || *(s16 *)(arg0 + 0x1F4) != 0) {
            func_80033680(arg0, 0, 1);
        }
        break;
    case 2:
        *(u8 *)(arg0 + 6) = 3;
        *(s32 *)(arg0 + 0x1E8) = (sp10[1][*(s8 *)(arg0 + 0x206)] << 24) + 0xF00;
        {
            u32 r0 = func_80033604();
            u32 r1 = func_80033604();
            u32 r2 = func_80033604();
            u16 v = sp20[((s32)(r0 & 0xFF) >> (r1 & 3)) & 0xF];
            *(s16 *)(arg0 + 0x12C) = 200;
            *(s16 *)(arg0 + 0x12E) = 200;
            *(s16 *)(arg0 + 0x134) = -350;
            *(s16 *)(arg0 + 0x13A) = 350;
            *(s16 *)(arg0 + 0x136) = 0;
            *(s16 *)(arg0 + 0x138) = 0;
            *(u16 *)(arg0 + 0x1F6) = v + (r2 & 0xF);
            *(u8 *)(arg0 + 0x26F) &= 0x7F;
        }
        *(s16 *)(arg0 + 0x1E0) = func_80033604() & 3;
        if (*(u16 *)(arg0 + 0x1AA) & 0x80) {
            *(s16 *)(arg0 + 0x1E0) = 0;
            *(u16 *)(arg0 + 0x1F6) = sp20[((s32)(func_80033604() & 0xFF) >> (func_80033604() & 3)) & 0xF] >> 1;
        }
    case 3:
        if (*(s16 *)(arg0 + 0x1E0) == 0) {
            *(u8 *)(arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x100);
        }
        *(s16 *)(arg0 + 0x1F6) -= 1;
        if (*(s16 *)(arg0 + 0x1F6) == -1) {
            *(u8 *)(arg0 + 6) = 6;
        }
        break;
    case 4:
        *(u16 *)(arg0 + 0x1F4) = (func_80033604() & 0xF) + 3;
        *(u8 *)(arg0 + 6) = 5;
    case 5:
        *(s16 *)(arg0 + 0x1F4) -= 1;
        if (*(s16 *)(arg0 + 0x1F4) == -1) {
            *(u8 *)(arg0 + 6) = 3;
        }
        *(s16 *)(arg0 + 0x1F6) -= 1;
        if (*(s16 *)(arg0 + 0x1F6) == -1) {
            *(u8 *)(arg0 + 6) = 6;
        }
        break;
    case 6:
        *(s32 *)(arg0 + 0x1E8) = (sp10[2][*(s8 *)(arg0 + 0x206)] << 24) + 0xF00;
        *(u8 *)(arg0 + 6) = 7;
        *(u16 *)(arg0 + 0x2B6) |= 0x10;
        *(u8 *)(arg0 + 0x2D0) = 1;
        if (*(u16 *)(arg0 + 0x2B6) & 4) {
            *(u8 *)(arg0 + 0x2D0) = 0;
        }
        if (*(s8 *)(arg0 + 0x207) == 1) {
            u8 *p = *(u8 **)(arg0 + 0x234);
            sp18.vx = 0;
            sp18.vy = 0;
            sp18.vz = 0;
            func_80037780(0x1F40, *(s16 *)(arg0 + 0x66), p + 0x38, &sp18);
        }
        if (*(u8 *)(arg0 + 0x2D5) == 0 && !(func_80033604() & 3)) {
            func_80077d18(0xB, arg0);
            *(u8 *)(arg0 + 0x2D5) = 0x96;
        }
        *(s16 *)(arg0 + 0x1E0) = 0xB;
        *(u16 *)(arg0 + 0x2B6) &= ~0x200;
    case 7:
        if (*(u16 *)(arg0 + 0x136) < 0x1F4U) {
            *(u16 *)(arg0 + 0x136) += 10;
            *(u16 *)(arg0 + 0x138) += 10;
            if (*(u16 *)(arg0 + 0x12C) < 0x1F4U) {
                *(u16 *)(arg0 + 0x12C) += 10;
                *(u16 *)(arg0 + 0x12E) += 10;
            }
        }
        if (*(s16 *)(arg0 + 0x134) >= -0x5DB) {
            *(u16 *)(arg0 + 0x134) -= 10;
            *(u16 *)(arg0 + 0x13A) += 10;
        }
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            *(u16 *)(arg0 + 0x2B6) &= ~0x10;
            *(u8 *)(arg0 + 6) = 8;
            *(u16 *)(arg0 + 0x2B6) &= ~2;
        }
        if (*(u8 *)(arg0 + 0x1E9) == 0x37) {
            *(u32 *)arg0 |= 0x0C000000U;
        }
        break;
    case 8:
        *(s32 *)(arg0 + 4) = 0x01010000;
        *(s16 *)(arg0 + 0x136) = 500;
        *(s16 *)(arg0 + 0x138) = 500;
        *(s16 *)(arg0 + 0x12C) = 500;
        *(s16 *)(arg0 + 0x12E) = 500;
        *(s16 *)(arg0 + 0x134) = -1500;
        *(s16 *)(arg0 + 0x13A) = 1500;
        *(u8 *)(arg0 + 0x26F) &= 0x7F;
        *(u32 *)arg0 |= 0x0C000000U;
        *(u16 *)(arg0 + 0x1AA) &= ~0x2000;
        *(u16 *)(arg0 + 0x2B6) &= ~0x12;
        break;
    }
}
