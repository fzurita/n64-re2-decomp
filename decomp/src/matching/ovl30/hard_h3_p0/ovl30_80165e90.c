typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

#define ABS(x) ((x) < 0 ? -(x) : (x))
extern s32 func_80032b5c(void *, s32);
extern void func_80032bd8(void *, s32, s32);
extern s32 func_800334c8();
extern u32 func_80033604(void);
extern s32 func_80033648(void *);
extern void func_80035b84(void *);
extern s32 func_8006568c();
extern s32 func_80077d18();
extern s32 func_80089d54();
extern s32 ovl30_80165e14(void *, s16);
extern s32 ovl30_80167374(void *, s32, u8);
extern void ovl30_80167c1c(void *);
extern u16 ovl30_D_80167d80[];
extern u8 ovl30_D_80167dac[];
extern void (*ovl30_D_80167f4c[])(u8 *, s32, s32);

void ovl30_80165e90(u8 *arg0, s32 arg1, s32 arg2) {
    switch (*(u8 *)(arg0 + 6)) {
    case 0: {
        s32 idx;
        u16 val;
        *(u8 *)(arg0 + 6) = 1;
        *(s32 *)(arg0 + 0x1E8) = 0x04000F00;
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x100);
        idx = func_8006568c(*(s16 *)(arg0 + 0x2A), *(s16 *)(arg0 + 0x32));
        val = ovl30_D_80167d80[idx & 0xFF];
        *(s16 *)(arg0 + 0x1F4) = 0x2D;
        *(u8 *)(arg0 + 0x207) = 2;
        *(u16 *)(arg0 + 0x2B6) = val;
        *(s8 *)(arg0 + 0x206) = (val & 0x3FF) != 0;
        ovl30_D_80167f4c[(s32)*(u8 *)(arg0 + 5) - 1](arg0, arg1, arg2);
        *(u8 *)(arg0 + 0x2BD) = 0;
        func_80077d18(0xA, arg0);
        *(u8 *)(arg0 + 0x25C) |= 1;
        break;
    }
    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            *(u8 *)(arg0 + 6) = 2;
            *(s32 *)(arg0 + 0x1E8) = 0x02000F00;
            func_800334c8(arg0, arg1, arg2, 0);
            func_80089d54(arg0, arg1, arg2, 0x100);
            *(u32 *)arg0 |= 4;
        } else {
            func_80032b5c(arg0, 0);
        }
        break;
    case 2: {
        s32 diff, ad;
        ovl30_80165e14(arg0, 0x10);
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x100);
        diff = *(s16 *)(arg0 + 0x2B6) - (*(u16 *)(arg0 + 0x66) & 0xFFF);
        if ((*(u32 *)(arg0 + 0x1AC) & 1) && (({ if (diff < 0) { if (((u32)diff << 1) & 1U) { s32 t0 = *(s32 *)(arg0 + 4); s32 t1 = *(s32 *)(arg0 + 8); s32 t2 = *(s32 *)(arg0 + 12); s32 t3 = *(s32 *)(arg0 + 16); *(s32 *)(arg0 + 0x1E8) = diff + (t0 ^ t1) + (t2 ^ t3); } ad = -diff; } else { ad = diff; } ad; }) < 0x400)) {
            *(u8 *)(arg0 + 6) = 3;
            *(s32 *)(arg0 + 0x1E8) = 0x11000F00;
            func_800334c8(arg0, arg1, arg2, 0);
            func_80089d54(arg0, arg1, arg2, 0x100);
            func_80077d18(0xC, arg0);
        } else {
            func_80033648(arg0);
            func_80032b5c(arg0, 0);
        }
        break;
    }
    case 3:
        ovl30_80165e14(arg0, 0x18);
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x100);
        func_80032b5c(arg0, 0);
        if (**(u32 **)(arg0 + 0x214) & 0x10000) {
            *(u8 *)(arg0 + 6) = 4;
            *(s32 *)(arg0 + 0x1E8) = 0x12000F00;
        }
        break;
    case 4:
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            *(s8 *)(arg0 + 0x1EA) = 0xF;
        }
        if (**(u32 **)(arg0 + 0x214) & 0x10000) {
            if (--*(s8 *)(arg0 + 0x207) == 0) {
                *(u8 *)(arg0 + 6) = 5;
                *(s32 *)(arg0 + 0x1E8) = 0x13000F00;
                *(u32 *)arg0 |= 0x4A;
            }
        }
        break;
    case 5:
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x100);
        if (**(u32 **)(arg0 + 0x214) & 0x10000) {
            *(u8 *)(arg0 + 6) = 6;
            *(s16 *)(arg0 + 0x1E0) = 0xDC;
            *(s16 *)(arg0 + 0x1E2) = -0x3E8;
            *(u8 *)(arg0 + 0x207) = 0;
            *(u8 *)(arg0 + 0x2BD) = 1;
            *(u32 *)arg0 |= 0x400;
        }
        break;
    case 6: {
        s32 lim;
        if (*(s8 *)(arg0 + 0x207) == 0) {
            if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
                *(u8 *)(arg0 + 0x207) = 1;
            }
        }
        func_80032bd8(arg0, 0, 0);
        *(s16 *)(arg0 + 0x1E2) += 0xA0;
        lim = (*(s8 *)(arg0 + 0x206) != 0) ? -0x5DC : -0x640;
        if (*(s16 *)(arg0 + 0x1E2) > 0 && lim < *(s32 *)(arg0 + 0x2C)) {
            *(u8 *)(arg0 + 6) = 7;
            *(s32 *)(arg0 + 0x2C) = lim;
            *(s32 *)(arg0 + 0x1E8) = 0x0F000100;
            func_80077d18((*(s8 *)(arg0 + 0x206) != 0) ? 9 : 8, arg0);
        }
        break;
    }
    case 7:
        if (func_80089d54(arg0, arg1, arg2, 0x800) != 0) {
            *(u8 *)(arg0 + 6) = 8;
            *(s16 *)(arg0 + 0x1E2) = -0x384;
            *(s32 *)(arg0 + 0x1E8) = 0x14000300;
            func_80077d18(6, arg0);
            func_80035b84(arg0);
        }
        break;
    case 8:
        func_80089d54(arg0, arg1, arg2, 0x400);
        func_80032bd8(arg0, 0, 0);
        *(s16 *)(arg0 + 0x1E2) += 0xA0;
        if (*(s16 *)(arg0 + 0x1E2) >= 0) {
            *(u8 *)(arg0 + 6) = 9;
            func_80077d18(0xE, arg0);
        }
        break;
    case 9:
        if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
            *(u8 *)(arg0 + 6) = 0xA;
        }
        break;
    case 10:
        *(s32 *)(arg0 + 0x2C) -= 0xB4;
        if (*(s32 *)(arg0 + 0x2C) < -0x32C8) {
            *(u8 *)(arg0 + 6) = 0xB;
        }
        break;
    case 11:
        *(u8 *)(arg0 + 6) = 0xC;
        break;
    }
    if (*(u8 *)(arg0 + 6) < 0xCU) {
        if (*(u8 *)(arg0 + 0x2BD) == 0) {
            if ((0x8000 >> (func_80033604() & 0xF)) & 1) {
                ovl30_80167374(arg0, ovl30_D_80167dac[*(u8 *)(arg0 + 0x26E) % 3U], 0);
            }
        } else if (*(s32 *)(arg0 + 0x2C) >= -0x270F && ((0x17E4 >> (func_80033604() & 0xF)) & 1)) {
            ovl30_80167374(arg0, 1, 9);
            if ((0x17E4 >> (func_80033604() & 0xF)) & 1) {
                ovl30_80167374(arg0, 2, 9);
            }
        }
    }
    ovl30_80167c1c(arg0);
}
