typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

extern void func_80032b5c(void *, s32);
extern void func_800334c8(void *, s32, s32, s32);
extern u32 func_80033604(void);
extern void func_80037780(s32, s32, void *, void *);
extern void func_80066288(void *, void *);
extern void func_80077d18(s32, void *);
extern s32 func_80089d54(void *, s32, s32, s32);

extern u8 ovl29_D_801697a0[];
extern s8 ovl29_D_801697ea;
extern s8 ovl29_D_801697eb;

void ovl29_80165700(u8 *arg0, s32 arg1, s32 arg2) {
    SVECTOR sv;
    u8 *p;
    u8 *part;

    switch (*(u8 *)(arg0 + 6)) {
    case 0:
        *(s32 *)(arg0 + 0x1E8) = 0x13000000;
        *(u8 *)(arg0 + 6) = 1;
        *(u8 *)(arg0 + 0x207) = 0;
        *(u8 *)(arg0 + 0x25C) |= 2;
        {
            part = *(u8 **)(arg0 + 0x234) + 0x2F0;
            *(u32 *)(part) |= 0xC00;
            *(s16 *)(part + 0x124) = 0x1000;
            *(s16 *)(part + 0x126) = 0x1000;
            *(s16 *)(part + 0x128) = 0x1000;
            *(u32 *)(*(u8 **)(arg0 + 0x234) + 0x5E0) |= 0x800;
            *(u32 *)(*(u8 **)(arg0 + 0x234) + 0x468) |= 0x4800;
            *(u32 *)(*(u8 **)(arg0 + 0x234) + 0xD38) |= 0x800;
            part = *(u8 **)(arg0 + 0x234) + 0x178;
            *(u32 *)(part) |= 0xC00;
            *(s16 *)(part + 0x124) = 0x1000;
            *(s16 *)(part + 0x126) = 0x1000;
            *(s16 *)(part + 0x128) = 0x1000;
            part = *(u8 **)(arg0 + 0x234);
            *(s16 *)(part + 0x124) = 0x1000;
            *(s16 *)(part + 0x126) = 0x1000;
            *(s16 *)(part + 0x128) = 0x1000;
            *(u32 *)(part) |= 0x400;
        }
        *(s16 *)(arg0 + 0x1F4) = 0x96;
        *(s8 *)(arg0 + 0x206) = 0;
        /* fallthrough */
    case 1:
        if (*(u16 *)(arg0 + 0x270) & 1) {
            *(u8 *)(arg0 + 6) = 2;
        }
        break;
    case 2:
        part = *(u8 **)(arg0 + 0x234) + 0x2F0;
        if (*(u8 *)(arg0 + 0x1E9) >= 6 && *(u8 *)(arg0 + 0x1E9) < 0x23) {
            *(u16 *)(*(u8 **)(part + 0x120) + 0xC) -= (*(u8 *)(arg0 + 0x1E9) - 0xA) * 8;
            *(u16 *)(*(u8 **)(part + 0x120) + 0x10) += (*(u8 *)(arg0 + 0x1E9) - 0xA) * 8;
        }
        if (*(u8 *)(arg0 + 0x1E9) >= 0x24 && *(u8 *)(arg0 + 0x1E9) < 0x3C) {
            *(u16 *)(*(u8 **)(part + 0x120) + 0xC) += (*(u8 *)(arg0 + 0x1E9) - 0x23) * 4;
            *(u16 *)(*(u8 **)(part + 0x120) + 0x10) -= (*(u8 *)(arg0 + 0x1E9) - 0x23) * 4;
        }
        if (*(u8 *)(arg0 + 0x1E9) >= 0x3D && *(u8 *)(arg0 + 0x1E9) < 0x4B) {
            *(u16 *)(*(u8 **)(part + 0x120) + 0xC) -= (*(u8 *)(arg0 + 0x1E9) - 0x3C) * 8;
            *(u16 *)(*(u8 **)(part + 0x120) + 0x10) += (*(u8 *)(arg0 + 0x1E9) - 0x3C) * 8;
        }
        if (*(u8 *)(arg0 + 0x1E9) >= 0x4C) {
            *(u16 *)(*(u8 **)(part + 0x120) + 0xC) += (*(u8 *)(arg0 + 0x1E9) - 0x4B) * 2;
            *(u16 *)(*(u8 **)(part + 0x120) + 0x10) -= (*(u8 *)(arg0 + 0x1E9) - 0x4B) * 2;
        }
        *(u16 *)(*(u8 **)(part + 0x120) + 0xC) -= (((*(u8 *)(arg0 + 0x1E9) & 1) * 2) - 1) * 0x3C;
        *(u16 *)(*(u8 **)(part + 0x120) + 0x10) += (((*(u8 *)(arg0 + 0x1E9) & 1) * 2) - 1) * 0x3C;
        func_80066288(arg0, part);
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            *(s32 *)(arg0 + 0x1E8) = 0x14000F00;
            *(u8 *)(arg0 + 6) = 3;
            *(u8 *)(arg0 + 0x207) = 0;
            *(s16 *)(arg0 + 0x1F4) = 0;
        }
        func_80032b5c(arg0, 0);
        break;
    case 3:
        func_800334c8(arg0, arg1, arg2, 0);
        if (*(u8 *)(arg0 + 0x1E9) == 0) {
            (*(u8 *)(arg0 + 0x1E9))++;
            func_800334c8(arg0, arg1, arg2, 0);
            *(s8 *)(arg0 + 0x1EA) = 0xF;
            (*(u8 *)(arg0 + 0x1E9))--;
        }
        func_80089d54(arg0, arg1, arg2, 0x100);
        func_80032b5c(arg0, 0);
        part = *(u8 **)(arg0 + 0x234) + 0x2F0;
        if (*(s16 *)(arg0 + 0x1F4) >= 0x1F && !(*(u8 *)(arg0 + 0x207) & 1)) {
            *(u16 *)(*(u8 **)(part + 0x120) + 0xC) -= (*(s16 *)(arg0 + 0x1F4) - 0x1E) * 4;
            *(u16 *)(*(u8 **)(part + 0x120) + 0x10) += (*(s16 *)(arg0 + 0x1F4) - 0x1E) * 4;
            if (*(s16 *)(*(u8 **)(part + 0x120) + 0x10) > 0x1000) {
                *(u16 *)(*(u8 **)(part + 0x120) + 0x10) = 0x1000;
                *(u16 *)(*(u8 **)(part + 0x120) + 0xC) = 0;
                *(u8 *)(arg0 + 0x207) |= 1;
            }
        }
        if ((*(u8 *)(arg0 + 0x207) & 1) && !(*(u8 *)(arg0 + 0x207) & 4)) {
            *(u16 *)(*(u8 **)(part + 0x120) + 0x10) -= 0x80;
            if (*(s16 *)(*(u8 **)(part + 0x120) + 0x10) < 0) {
                *(u16 *)(*(u8 **)(part + 0x120) + 0x10) = 0;
                *(u8 *)(arg0 + 0x207) |= 4;
            }
        }
        *(u16 *)(*(u8 **)(part + 0x120) + 0xC) += (((*(u8 *)(arg0 + 0x1E9) & 1) * 2) - 1) * 0x78;
        *(u16 *)(*(u8 **)(part + 0x120) + 0x10) -= (((*(u8 *)(arg0 + 0x1E9) & 1) * 2) - 1) * 0x78;
        func_80066288(arg0, part);
        if (*(s16 *)(arg0 + 0x1F4) == 0x29) {
            func_80037780(0x31FA0, *(s16 *)(arg0 + 0x66), *(u8 **)(arg0 + 0x234) + 0x4A0, NULL);
        }
        if (*(s16 *)(arg0 + 0x1F4) >= 0x2E) {
            u8 *q = *(u8 **)(arg0 + 0x234);
            part = q + 0x468;
            if (*(u32 *)(q + 0x468) & 0x400) {
                *(u32 *)(q + 0x468) &= ~0x4000;
                *(s16 *)(part + 0x126) += (*(s16 *)(arg0 + 0x1F4) - 0x2D) * 2;
                if (*(s16 *)(part + 0x126) >= 0x1000) {
                    *(u32 *)(q + 0x468) &= ~0x400;
                    *(s32 *)(arg0 + 0x1E8) = 0x15000F00;
                    *(u8 *)(arg0 + 6) = 4;
                    *(u8 *)(arg0 + 0x207) = 0;
                }
            }
        }
        (*(s16 *)(arg0 + 0x1F4))++;
        break;
    case 4:
        func_800334c8(arg0, arg1, arg2, 0);
        if (*(u8 *)(arg0 + 0x1E9) == 0) {
            (*(u8 *)(arg0 + 0x1E9))++;
            func_800334c8(arg0, arg1, arg2, 0);
            (*(u8 *)(arg0 + 0x1E9))--;
        }
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            *(s32 *)(arg0 + 0x1E8) = 0x16000F00;
            *(u8 *)(arg0 + 6) = 5;
            *(u8 *)(arg0 + 0x207) = 0;
            *(s16 *)(arg0 + 0x1F4) = 0;
            *(u8 *)(arg0 + 0x25C) &= ~2;
        }
        func_80032b5c(arg0, 0);
        break;
    case 5:
        if (++(*(s16 *)(arg0 + 0x1F4)) == 0x2E) {
            *(u8 *)(arg0 + 0x207) = 0;
            *(u8 *)(arg0 + 6) = 6;
            *(u8 *)(arg0 + 0x25C) |= 2;
            ovl29_D_801697ea = 0;
            ovl29_D_801697eb = 0;
        }
        if (*(s16 *)(arg0 + 0x1F4) == 0x14) {
            ovl29_D_801697ea = -7;
            ovl29_D_801697eb = 0;
        }
        if (*(s16 *)(arg0 + 0x1F4) == 0x1E) {
            ovl29_D_801697ea = -7;
            ovl29_D_801697eb = 7;
        }
        part = *(u8 **)(arg0 + 0x234) + 0x5E0;
        if (*(s16 *)(arg0 + 0x1F4) > 0 && !(*(u8 *)(arg0 + 0x207) & 1)) {
            *(u16 *)(*(u8 **)(part + 0x120) + 0xC) -= *(s16 *)(arg0 + 0x1F4) * 0x10;
            if (*(s16 *)(*(u8 **)(part + 0x120) + 0xC) < 0) {
                *(u16 *)(*(u8 **)(part + 0x120) + 0xC) = 0;
                *(u8 *)(arg0 + 0x207) |= 1;
            }
        }
        func_80066288(arg0, part);
        break;
    case 6:
        sv.vx = -0x64;
        sv.vy = 0x64;
        sv.vz = 0;
        p = *(u8 **)(arg0 + 0x234);
        part = p + 0xBC0;
        if (*(u8 *)(arg0 + 0x1E9) >= 0x10 && (*(u32 *)(p + 0xBC0) & 0x400)) {
            *(s16 *)(part + 0x126) += (*(u8 *)(arg0 + 0x1E9) - 0xF) << 5;
            if (*(s16 *)(part + 0x126) >= 0x1000) {
                *(u32 *)(p + 0xBC0) &= ~0x400;
            }
            *(s16 *)(part + 0x124) += (*(u8 *)(arg0 + 0x1E9) - 0xF) << 5;
            *(s16 *)(part + 0x128) += (*(u8 *)(arg0 + 0x1E9) - 0xF) << 5;
            if (*(s16 *)(part + 0x126) >= 0x1000) {
                *(s16 *)(part + 0x124) = 0x1000;
                *(s16 *)(part + 0x128) = 0x1000;
            }
            if (*(u8 *)(arg0 + 0x1E9) & 1) {
                func_80037780(((func_80033604() & 0xFF) * 8) | 0x140800, 0, p + 0xBF8, &sv);
            }
        }
        p = *(u8 **)(arg0 + 0x234);
        part = p + 0x8D0;
        if (*(u8 *)(arg0 + 0x1E9) >= 0x15 && (*(u32 *)(p + 0x8D0) & 0x400)) {
            *(s16 *)(part + 0x126) += (*(u8 *)(arg0 + 0x1E9) - 0x14) << 5;
            if (*(s16 *)(part + 0x126) >= 0x1000) {
                *(u32 *)(p + 0x8D0) &= ~0x400;
            }
            *(s16 *)(part + 0x124) += (*(u8 *)(arg0 + 0x1E9) - 0x14) << 5;
            *(s16 *)(part + 0x128) += (*(u8 *)(arg0 + 0x1E9) - 0x14) << 5;
            if (*(s16 *)(part + 0x126) >= 0x1000) {
                *(s16 *)(part + 0x124) = 0x1000;
                *(s16 *)(part + 0x128) = 0x1000;
            }
            if (*(u8 *)(arg0 + 0x1E9) & 1) {
                func_80037780(((func_80033604() & 0xFF) * 8) | 0x140800, 0, p + 0x908, &sv);
            }
        }
        p = *(u8 **)(arg0 + 0x234);
        part = p + 0xA48;
        if (*(u8 *)(arg0 + 0x1E9) >= 0x29 && (*(u32 *)(p + 0xA48) & 0x400)) {
            *(s16 *)(part + 0x126) += (*(u8 *)(arg0 + 0x1E9) - 0x28) << 5;
            if (*(s16 *)(part + 0x126) >= 0x1000) {
                *(u32 *)(p + 0xA48) &= ~0x400;
            }
            *(s16 *)(part + 0x124) += (*(u8 *)(arg0 + 0x1E9) - 0x28) << 5;
            *(s16 *)(part + 0x128) += (*(u8 *)(arg0 + 0x1E9) - 0x28) << 5;
            if (*(s16 *)(part + 0x126) >= 0x1000) {
                *(s16 *)(part + 0x124) = 0x1000;
                *(s16 *)(part + 0x128) = 0x1000;
            }
            if (*(u8 *)(arg0 + 0x1E9) & 1) {
                func_80037780(((func_80033604() & 0xFF) * 8) | 0x140800, 0, p + 0xA80, &sv);
            }
        }
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            *(u8 *)(arg0 + 6) = 7;
            *(s16 *)(arg0 + 0x1F4) = 0;
            *(s32 *)(arg0 + 0x1E8) = 0xFF00;
            *(u16 *)(arg0 + 0x270) |= 2;
        }
        func_80032b5c(arg0, 0);
        break;
    case 7:
        if (*(s16 *)(arg0 + 0x1F4) >= 0x1F) {
            func_80089d54(arg0, arg1, arg2, 0x10);
        }
        (*(s16 *)(arg0 + 0x1F4))++;
        if (*(u16 *)(arg0 + 0x270) & 4) {
            *(u8 *)(arg0 + 6) = 8;
            *(s16 *)(arg0 + 0x1E0) = 0xC8;
            *(s16 *)(arg0 + 0x1E2) = 0;
            *(s16 *)(arg0 + 0x1E4) = 0;
            *(s16 *)(arg0 + 0x1F4) = 0;
            *(s32 *)(arg0 + 0x1E8) = 0x0F000000;
            func_80089d54(arg0, arg1, arg2, 0x100);
            *(u32 *)(*(u8 **)(arg0 + 0x234) + 0x2F0) &= ~0xC00;
            *(u32 *)(*(u8 **)(arg0 + 0x234) + 0x5E0) &= ~0x800;
            *(u32 *)(*(u8 **)(arg0 + 0x234) + 0x468) &= ~0x4800;
            *(u32 *)(*(u8 **)(arg0 + 0x234) + 0xD38) &= ~0x800;
            *(u32 *)(*(u8 **)(arg0 + 0x234) + 0x178) &= ~0xC00;
            *(u32 *)(*(u8 **)(arg0 + 0x234)) &= ~0x400;
            func_80077d18(9, arg0);
        }
        break;
    case 8:
        *(s32 *)(arg0 + 0x2C) += *(s16 *)(arg0 + 0x1F4) * 0x1E;
        (*(s16 *)(arg0 + 0x1F4))++;
        if (*(s32 *)(arg0 + 0x2C) >= -0x7CF) {
            *(u8 *)(arg0 + 6) = 9;
        }
        func_80032b5c(arg0, 0);
        break;
    case 9:
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            *(u8 *)(arg0 + 6) = 10;
            *(u8 *)(arg0 + 0x25C) &= ~2;
        }
        *(s32 *)(arg0 + 0x2C) += *(s16 *)(arg0 + 0x1F4) * 0x1E;
        (*(s16 *)(arg0 + 0x1F4))++;
        if (*(s32 *)(arg0 + 0x2C) >= -0x18F) {
            *(s32 *)(arg0 + 0x2C) = 0;
        }
        if (*(u8 *)(arg0 + 0x1E9) < 0xC) {
            func_80032b5c(arg0, 0);
        }
        break;
    case 10:
        *(u32 *)(arg0 + 4) = 0x01010000;
        *(s8 *)(arg0 + 0x2B6) = 0xA;
        *(u8 *)(arg0 + 0x25C) &= ~2;
        break;
    }

    part = *(u8 **)(arg0 + 0x234) + 0x2F0;
    *(s16 *)(part + 0x124) = 0x1000 - (s8)ovl29_D_801697a0[*(s8 *)(arg0 + 0x206)];
    *(s16 *)(part + 0x126) = 0x1000 - (s8)ovl29_D_801697a0[*(s8 *)(arg0 + 0x206)];
    *(s16 *)(part + 0x128) = 0x1000 - (s8)ovl29_D_801697a0[*(s8 *)(arg0 + 0x206)];
    part = *(u8 **)(arg0 + 0x234) + 0x178;
    *(s16 *)(part + 0x124) = 0x1000 - (s8)ovl29_D_801697a0[*(s8 *)(arg0 + 0x206)];
    *(s16 *)(part + 0x126) = 0x1000 - (s8)ovl29_D_801697a0[*(s8 *)(arg0 + 0x206)];
    *(s16 *)(part + 0x128) = 0x1000 - (s8)ovl29_D_801697a0[*(s8 *)(arg0 + 0x206)];
    part = *(u8 **)(arg0 + 0x234);
    *(s16 *)(part + 0x124) = 0x1000 - (s8)ovl29_D_801697a0[*(s8 *)(arg0 + 0x206)];
    *(s16 *)(part + 0x126) = 0x1000 - (s8)ovl29_D_801697a0[*(s8 *)(arg0 + 0x206)];
    *(s16 *)(part + 0x128) = 0x1000 - (s8)ovl29_D_801697a0[*(s8 *)(arg0 + 0x206)];
    *(u8 *)(arg0 + 0x206) = (*(u8 *)(arg0 + 0x206) + 1) & 0x3F;
}
