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
    u8 pad0[0x120];
    u8 *f120;
    u8 pad124[0x178 - 0x124];
} Part;

typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1A3C];
        u32 f1A3C;
    } s18000;
} GameState;

extern void func_80032b5c(void *, s32);
extern void func_800334c8(void *, s32, s32, s32);
extern u32 func_80033604(void);
extern void func_80037780(s32, s32, void *, void *);
extern void func_80066288(void *, void *);
extern void func_80077d18(s32, void *);
extern s32 func_80089d54(void *, s32, s32, s32);

extern GameState D_800c76b0;
extern s32 D_8010f838;
extern void *D_80110538[];
extern s16 ovl31_D_8016c31e;
extern s8 ovl31_D_8016c498[];

void ovl31_801626c0(u8 *arg0, s32 arg1, s32 arg2) {
    s32 pad[2];
    u8 *part;
    u32 i;
    s32 delta;

    switch (*(u8 *)(arg0 + 6)) {
    case 0:
        *(s32 *)(arg0 + 0x1E8) = 0x0B000F00;
        *(u8 *)(arg0 + 6) = 1;
        *(s16 *)(arg0 + 0x1F2) = 0x2BC;
        *(u8 *)(arg0 + 0x25C) |= 2;
        *(u8 *)(arg0 + 0x26F) |= 0x80;
        if (D_800c76b0.s18000.f1A3C & 0x20) {
            *(s16 *)(arg0 + 0x1F2) = 0x1F4;
        }
        *(u16 *)(arg0 + 0x270) |= 2;
        break;
    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        *(u8 *)(arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x100);
        func_80032b5c(arg0, 0);
        break;
    case 2:
        *(s16 *)(arg0 + 0x1F4) = 0x96;
        *(u8 *)(arg0 + 6) = 3;
        *(u16 *)(arg0 + 0x1F6) = 0x1000;
        /* fallthrough */
    case 3:
        part = *(u8 **)(arg0 + 0x234) + 0xEB0;
        *(u16 *)(*(u8 **)(part + 0x120) + 0xC) = *(u16 *)(arg0 + 0x1F6) + ovl31_D_8016c498[*(u8 *)(arg0 + 0x2C3)] * 3;
        if (*(s16 *)(arg0 + 0x1F4) < 0x50) {
            *(u16 *)(*(u8 **)(part + 0x120) + 0xC) += (func_80033604() & 0x3F) * (1 - ((*(u16 *)(arg0 + 0x1F4) & 1) * 2));
            if (!(*(u16 *)(arg0 + 0x1F4) & 1)) {
                {
                    u8 *p1 = *(u8 **)(arg0 + 0x234);
                    func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 4) + 0x830), (func_80033604() & 0xFF) * 0x10, p1 + 0x1060, NULL);
                }
                {
                    u8 *p2 = *(u8 **)(arg0 + 0x234);
                    part = p2 + 0x1608;
                    func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 4) + 0x830), (func_80033604() & 0xFF) * 0x10, p2 + 0x1640, NULL);
                }
            }
        }
        if (*(s16 *)(arg0 + 0x1F4) < 0x1E) {
            if (!(*(u16 *)(arg0 + 0x1F4) & 1)) {
                {
                    u8 *p1 = *(u8 **)(arg0 + 0x234);
                    func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 4) + 0x1000), (func_80033604() & 0xFF) * 0x10, p1 + 0x1060, NULL);
                }
                {
                    u8 *p2 = *(u8 **)(arg0 + 0x234);
                    part = p2 + 0x1608;
                    func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 4) + 0x1000), (func_80033604() & 0xFF) * 0x10, p2 + 0x1640, NULL);
                }
            }
            if (*(s16 *)(arg0 + 0x1F4) < 0x1E) {
                *(u16 *)(*(u8 **)(part + 0x120) + 0xC) += (func_80033604() & 0x3F) * (1 - ((*(u16 *)(arg0 + 0x1F4) & 1) * 2));
                part = *(u8 **)(arg0 + 0x234) + 0x2630;
                *(u8 *)(arg0 + 0x2C3) = (*(u8 *)(arg0 + 0x2C3) + 1) & 0x3F;
                *(s16 *)(*(u8 **)(part + 0x120) + 0xC) = *(u16 *)(arg0 + 0x1F6) + ovl31_D_8016c498[*(u8 *)(arg0 + 0x2C3)] * 3;
                func_80066288(arg0, part);
                *(u16 *)(arg0 + 0x1F6) -= 0x30;
            }
        }
        if (--(*(s16 *)(arg0 + 0x1F4)) == -1) {
            *(u8 *)(arg0 + 6) = 4;
        }
        *(u8 *)(arg0 + 0x2C3) = (*(u8 *)(arg0 + 0x2C3) + 1) & 0x3F;
        func_80066288(arg0, *(u8 **)(arg0 + 0x234) + 0xEB0);
        break;
    case 4:
        *(s32 *)(arg0 + 0x1E8) = 0x0C000F00;
        *(u8 *)(arg0 + 6) = 5;
        *(s16 *)(arg0 + 0x134) = -0x5DC;
        *(s16 *)(arg0 + 0x13A) = 0x5DC;
        *(s16 *)(arg0 + 0x154) = -0x5DC;
        *(s16 *)(arg0 + 0x15A) = 0x5DC;
        *(u16 *)(arg0 + 0x1F6) = 0;
        /* fallthrough */
    case 5:
        {
            u8 *q = *(u8 **)(arg0 + 0x208);
            *(s16 *)(q + 4) += 0x64;
            if (*(s16 *)(q + 4) > 0x8FC) {
                *(s16 *)(q + 4) = 0x8FC;
            }
            *(s16 *)(q + 6) -= 0xA;
            if (*(s16 *)(q + 6) < 0x514) {
                *(s16 *)(q + 6) = 0x514;
            }
        }
        *(u8 *)(arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x100);
        {
            Part *parts = *(Part **)(arg0 + 0x234);
            for (i = 0; i < 0x1B; i++) {
                if (i == 0xA) continue;
                do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { if (i == 0x1A) goto skip_part; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
                *(s16 *)(parts[i].f120 + 0xC) -= 0x40;
                if (*(s16 *)(parts[i].f120 + 0xC) < 0) {
                    *(s16 *)(parts[i].f120 + 0xC) = 0;
                }
                func_80066288(arg0, &parts[i]);
            skip_part:;
            }
        }
        if (*(u8 *)(arg0 + 0x1E9) != 0 && !(*(u16 *)(arg0 + 0x1AA) & 1)) {
            part = *(u8 **)(arg0 + 0x234) + 0xEB0;
            *(s16 *)(*(u8 **)(part + 0x120) + 0xC) -= *(u16 *)(arg0 + 0x1F6);
            *(s16 *)(*(u8 **)(part + 0x120) + 0xC) += (func_80033604() & 0xFF) * (1 - ((*(u16 *)(arg0 + 0x1F4) & 1) * 2));
            if (*(s16 *)(*(u8 **)(part + 0x120) + 0xC) < 0) {
                *(s16 *)(*(u8 **)(part + 0x120) + 0xC) = 0;
                *(s8 *)(arg0 + 0x2C4) = 4;
                *(s8 *)(arg0 + 0x2C5) = 0;
                *(u16 *)(arg0 + 0x1AA) |= 1;
            }
            part = *(u8 **)(arg0 + 0x234) + 0x2630;
            *(s16 *)(*(u8 **)(part + 0x120) + 0xC) -= *(u16 *)(arg0 + 0x1F6);
            do { do { do { do { do { if (*(s16 *)(*(u8 **)(part + 0x120) + 0xC) < 0) {
                *(s16 *)(*(u8 **)(part + 0x120) + 0xC) = 0;
            } } while (0); } while (0); } while (0); } while (0); } while (0);
            func_80066288(arg0, part);
        }
        part = *(u8 **)(arg0 + 0x234) + 0xEB0;
        *(u16 *)(arg0 + 0x1F6) += 2;
        delta = (func_80033604() & 0x3F) * (1 - ((*(u16 *)(arg0 + 0x1F4) & 1) * 2));
        *(s16 *)(*(u8 **)(part + 0x120) + 0xC) += delta;
        func_80066288(arg0, part);
        part = *(u8 **)(arg0 + 0x234) + 0x2630;
        *(s16 *)(*(u8 **)(part + 0x120) + 0xC) += delta;
        func_80066288(arg0, part);
        (*(s16 *)(arg0 + 0x1F4))++;
        if (*(u8 *)(arg0 + 0x1E9) == 0x78) {
            *(s8 *)(arg0 + 0x2C4) = 3;
            *(s8 *)(arg0 + 0x2C5) = 0;
        }
        if (*(u8 *)(arg0 + 0x1E9) == 0x8C) {
            *(s8 *)(arg0 + 0x2C4) = 4;
            *(s8 *)(arg0 + 0x2C5) = 0;
            *(u32 *)(arg0) |= 0x2000;
        }
        if ((*(u8 *)(arg0 + 0x1E9) & 1) && *(u8 *)(arg0 + 0x1E9) < 0x2D) {
            {
                u8 *p1 = *(u8 **)(arg0 + 0x234);
                func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 4) + 0x1000), (func_80033604() & 0xFF) * 0x10, p1 + 0x1060, NULL);
            }
            {
                u8 *p2 = *(u8 **)(arg0 + 0x234);
                func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 4) + 0xC18), (func_80033604() & 0xFF) * 0x10, p2 + 0x1640, NULL);
            }
            {
                u8 *p3 = *(u8 **)(arg0 + 0x234);
                func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 4) + 0x1000), (func_80033604() & 0xFF) * 0x10, p3 + 0x17B8, NULL);
            }
        }
        break;
    case 6:
        *(s32 *)(arg0 + 0x1E8) = 0x0A000700;
        *(u8 *)(arg0 + 6) = 7;
        *(u16 *)(arg0 + 0x1AA) = 1;
        D_80110538[*(u8 *)(arg0 + 8) - 0x10] = &D_8010f838;
        *(u32 *)(arg0) &= 0xEFFFFFFF;
        *(s16 *)(*(u8 **)(*(u8 **)(arg0 + 0x234) + 0x2750) + 0xC) = 0;
        *(s16 *)(*(u8 **)(*(u8 **)(arg0 + 0x234) + 0xFD0) + 0xC) = 0;
        /* fallthrough */
    case 7:
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            *(u8 *)(arg0 + 6) = 8;
            *(u16 *)(arg0 + 0x270) |= 8;
        }
        func_80032b5c(arg0, 0);
        break;
    case 8:
        *(s32 *)(arg0 + 0x1E8) = 0x05000F00;
        *(u8 *)(arg0 + 6) = 9;
        *(s16 *)(arg0 + 0x1F4) = 0;
        *(s8 *)(arg0 + 0x206) = (func_80033604() & 0xF) + 1;
        ovl31_D_8016c31e = 0;
        func_80077d18(0, arg0);
        /* fallthrough */
    case 9:
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            func_80077d18(0xB, arg0);
        }
        if (*(u16 *)(arg0 + 0x270) & 0x10) {
            *(u32 *)(arg0 + 4) = 0x01030000;
            *(s8 *)(arg0 + 0x2C4) = 5;
            *(s8 *)(arg0 + 0x2BA) = 0x5A;
            *(s8 *)(arg0 + 0x2D8) = 0x5A;
            *(s8 *)(arg0 + 0x2C5) = 0;
            *(s8 *)(arg0 + 0x2CE) = 0;
            *(s16 *)(arg0 + 0x1E0) = 0;
            *(s16 *)(arg0 + 0x1E2) = 0;
            *(s16 *)(arg0 + 0x1E4) = 0;
            *(u8 *)(arg0 + 0x25C) &= ~2;
            *(u8 *)(arg0 + 0x26F) &= 0x7F;
            *(u16 *)(arg0 + 0x2B6) &= 0xEFFF;
            *(u16 *)(arg0 + 0x136) -= 0x32;
            *(u16 *)(arg0 + 0x138) -= 0x32;
            *(u16 *)(arg0 + 0x12C) -= 0x32;
            *(u16 *)(arg0 + 0x12E) -= 0x32;
        }
        func_80032b5c(arg0, 0);
        break;
    }
}
