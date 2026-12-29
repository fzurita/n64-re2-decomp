typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    u8 pad0[4];
    u32 f04;
    u8 pad08[4];
    u8 f0C;
    u8 pad0D[0x1DB];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x3E];
    u8 *f234;
    u8 pad238[0x54];
    u32 f28C;
    u8 pad290[0x26];
    u8 f2B6;
    u8 pad2B7[0xD];
    u8 *f2C4;
    u16 f2C8;
    s8 f2CA;
    u8 pad2CB[3];
    s8 f2CE;
} Enemy16;

extern s32 func_80032b5c();
extern s32 func_80032dbc();
extern s32 func_80032e74();
extern s32 func_80033144();
extern s32 func_800334c8();
extern s32 func_80036be4();
extern s32 func_80037780();
extern s32 func_80052bd0();
extern s32 func_80052d10();
extern s32 func_80059e00();
extern s32 func_80077d18();
extern s32 func_8008a994();
extern s32 D_800e1130;
extern const SVECTOR ovl16_D_80167004;
extern u16 ovl16_D_801673d4[];
extern s32 ovl16_D_80167540;

void ovl16_801638d4(Enemy16 *arg0, s32 arg1, s32 arg2) {
    SVECTOR sp10 = ovl16_D_80167004;
    u8 *p;
    u8 *target;
    u8 t;

    p = arg0->f234 + 0xD38;
    switch (*(u8 *)((u8 *)arg0 + 6)) {
    case 0:
        *(u8 *)((u8 *)arg0 + 7) = 0;
        if (arg0->f2C8 & 2) {
            func_80032dbc(arg0, *(s32 *)(arg0->f2C4 + 0x28), *(s32 *)(arg0->f2C4 + 0x30), 0x10);
            *(u8 *)((u8 *)arg0 + 6) += func_80036be4(arg0, 6, 0xF, 1);
            break;
        }
        *(u8 *)((u8 *)arg0 + 6) += 1;
    case 1:
        if (ovl16_D_80167540 == 0) {
            ovl16_D_80167540 = arg0->f0C;
            arg0->f1F4 = 0;
            arg0->f2B6 = 1;
            arg0->f2CE = 3;
            *(s32 *)((u8 *)arg0 + 0x1E8) = 0x07000300;
            arg0->f2C8 &= 0xFFFD;
            *(u16 *)((u8 *)arg0 + 6) = 0x200;
        } else {
            arg0->f04 = 0x010F0000;
            break;
        }
    case 2:
        func_800334c8(arg0, arg1, arg2, 0);
        func_80032dbc(arg0, *(s32 *)(arg0->f2C4 + 0x28), *(s32 *)(arg0->f2C4 + 0x30), 8);
        if (func_8008a994(arg0, arg1, arg2, 0x400) != 0) {
            *(u8 *)((u8 *)arg0 + 6) += 1;
        }
        func_80032b5c(arg0, 0);
        if (*(u8 *)((u8 *)arg0 + 0x1E9) == 0x11) {
            func_80037780(0x141800, 0, p + 0x38, &sp10);
            func_80077d18(5, arg0);
        }
        break;
    case 3:
        if (arg0->f2B6 == 0) {
            arg0->f04 = 0x010F0000;
        }
        break;
    }
    t = *(u8 *)((u8 *)arg0 + 7);
    *(u8 *)((u8 *)arg0 + 7) = t + 1;
    if ((u8)(t - 0x11) < 8) {
        if (arg0->f1F4 == 0) {
            target = arg0->f2C4;
            if (*(u8 *)(target + 0x26F) == 0) {
                if ((s16)func_80032e74(arg0, *(s32 *)(target + 0x28), *(s32 *)(target + 0x30), 0x100) == 0) {
                    if (arg0->f28C < ovl16_D_801673d4[*(u8 *)((u8 *)arg0 + 7) - 0x11]) {
                        *(Enemy16 **)(arg0->f2C4 + 0x250) = arg0;
                        *(s32 *)(arg0->f2C4 + 4) = 0x02000000;
                        *(u8 *)(arg0->f2C4 + 5) += func_80033144(arg0, &D_800e1130);
                        func_80052bd0(3, 0);
                        func_80052d10(4, 0xFF, 0x32, 2);
                        func_80052d10(0xA, 0x8C, 0x32, 2);
                        if (func_80059e00(0x19, 0) & 2) {
                            *(s32 *)((u8 *)&D_800e1130 + 4) = 0x03000000;
                        }
                        arg0->f2CA = 0x28;
                        arg0->f1F4 = 1;
                    }
                }
            }
        }
    }
}
