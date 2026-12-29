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
        u8 pad[0x1A5C];
        u32 f1A5C;
    } s18000;
    u8 pad19A60[0x65A0];
    struct {
        u8 pad[0x1962];
        u8 f1962;
    } s20000;
} GameState;

extern s32 func_80032b5c();
extern s32 func_800334c8();
extern u32 func_80033604(void);
extern s32 func_80035b84();
extern s32 func_80037780();
extern s32 func_80038e98();
extern s32 func_80077d18();
extern s32 func_80089d54();
extern GameState D_800c76b0;

void ovl11_80168bcc(u8 *arg0, s32 arg1, s32 arg2) {
    s16 sp10[2] = { -450, 250 };
    SVECTOR sp18;
    u8 *q;

    switch (*(u8 *)(arg0 + 6)) {
    case 0:
        *(s32 *)(arg0 + 0x1E8) = 0x01000F00;
        func_800334c8(arg0, arg1, arg2, 0);
        *(s8 *)(arg0 + 0x1E9) = func_80033604() & 7;
        func_800334c8(arg0, arg1, arg2, 0);
        *(u8 *)(arg0 + 6) = 1;
        *(u8 *)(arg0 + 0x26F) |= 0x80;
        if (*(u8 *)(arg0 + 5) != 0xC) {
            if ((*(s8 *)(arg0 + 0x207) = func_80033604() & 1) != 0) {
                {
                    u8 *p = *(u8 **)(arg0 + 0x234);
                    u32 flg = *(u32 *)(p + 0x468);
                    u16 rot;
                    q = p + 0x468;
                    if (D_800c76b0.s20000.f1962 & 8) {
                        flg |= 0x4A;
                    }
                    *(u32 *)(p + 0x468) = flg;
                    rot = *(u16 *)(arg0 + 0x66);
                    *(s16 *)(q + 0x138) = 0;
                    *(s16 *)(q + 0x134) = 0;
                    *(s16 *)(q + 0x132) = -0xA;
                    *(s16 *)(q + 0x136) = 0;
                    *(s16 *)(q + 0x13C) = 0;
                    *(s32 *)(q + 0x60) = 0x10104F;
                    *(s16 *)(q + 0x130) = rot + 0x800;
                    func_80038e98(5, 3, p + 0x4A0);
                }
                *(s32 *)(*(u8 **)(arg0 + 0x234) + 0x5E0) = 0;
                func_80077d18(2, arg0);
                if (func_80033604() & 1) {
                    {
                        u8 *p = *(u8 **)(arg0 + 0x234);
                        u32 flg = *(u32 *)(p + 0x758);
                        u16 rot;
                        q = p + 0x758;
                        if (D_800c76b0.s20000.f1962 & 8) {
                            flg |= 0x4A;
                        }
                        *(u32 *)(p + 0x758) = flg;
                        rot = *(u16 *)(arg0 + 0x66);
                        *(s16 *)(q + 0x138) = 0;
                        *(s16 *)(q + 0x134) = 0;
                        *(s16 *)(q + 0x132) = -0xA;
                        *(s16 *)(q + 0x136) = 0;
                        *(s16 *)(q + 0x13C) = 0;
                        *(s32 *)(q + 0x60) = 0x10104F;
                        *(s16 *)(q + 0x130) = rot + 0x800;
                        func_80037780(0x1770, 0, p + 0x790, 0);
                        func_80037780(0x08001000, (func_80033604() & 0xFF) * 0x10, p + 0x790, 0);
                        func_80038e98(5, 3, p + 0x790);
                    }
                    {
                        u8 *p = *(u8 **)(arg0 + 0x234);
                        u32 flg = *(u32 *)(p + 0x8D0);
                        u16 rot;
                        q = p + 0x8D0;
                        if (D_800c76b0.s20000.f1962 & 8) {
                            flg |= 0x4A;
                        }
                        *(u32 *)(p + 0x8D0) = flg;
                        rot = *(u16 *)(arg0 + 0x66);
                        *(s16 *)(q + 0x138) = 0;
                        *(s16 *)(q + 0x134) = 0;
                        *(s16 *)(q + 0x132) = -0xA;
                        *(s16 *)(q + 0x136) = 0;
                        *(s16 *)(q + 0x13C) = 0;
                        *(s32 *)(q + 0x60) = 0x10104F;
                        *(s16 *)(q + 0x130) = rot + 0x800;
                        func_80037780(0x1770, 0, p + 0x908, 0);
                        func_80038e98(5, 3, p + 0x908);
                    }
                    *(s32 *)(*(u8 **)(arg0 + 0x234) + 0xA48) = 0;
                }
            }
            {
                u8 *s = *(u8 **)(arg0 + 0x234) + 0x4A0;
                sp18.vx = 0;
                sp18.vy = 0;
                sp18.vz = 0;
                func_80037780(0x1388, 0, s, &sp18);
                sp18.vy = 0x190;
                func_80037780(0x1770, (func_80033604() & 0xFF) * 4, s, &sp18);
                sp18.vy = 0x320;
                func_80037780(0xFA0, (func_80033604() & 0xFF) * 0x10, s, &sp18);
                func_80037780(0x08001000, (func_80033604() & 0xFF) * 0x10, s, 0);
            }
        }
        if (*(u8 *)(arg0 + 0x2D5) == 0) {
            func_80077d18(0xC, arg0);
            *(u8 *)(arg0 + 0x2D5) = 0x96;
        }
        func_80035b84(arg0);
    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        *(u8 *)(arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x100);
        func_80032b5c(arg0, 0);
        break;
    case 2:
        if (*(u8 *)(arg0 + 4) == 3) {
            if ((func_80033604() & 3) || *(s8 *)(arg0 + 0x207) == 0) {
                *(s16 *)(arg0 + 0x1F2) = 0xA;
            } else {
                goto dead;
            }
        }
        if (*(s16 *)(arg0 + 0x1A8) != 0 || (D_800c76b0.s18000.f1A5C & 0x10000000)) {
        dead:
            *(s32 *)(arg0 + 4) = 0x07000000;
            *(u16 *)(arg0 + 0x2B6) &= 0xFFFB;
            break;
        }
        *(s16 *)(arg0 + 0x136) = 0xC8;
        *(s16 *)(arg0 + 0x138) = 0xC8;
        *(s16 *)(arg0 + 0x12C) = 0xC8;
        *(s16 *)(arg0 + 0x12E) = 0xC8;
        *(s16 *)(arg0 + 0x134) = -0x15E;
        *(s16 *)(arg0 + 0x13A) = 0x15E;
        *(s16 *)(arg0 + 0x1AA) = 0x2001;
        *(u32 *)arg0 = (*(u32 *)arg0 & 0xF3FFFFFF) | 0x04000000;
        if (func_80033604() & 1) {
            *(s32 *)(arg0 + 4) = 0x01000000;
        } else {
            *(s32 *)(arg0 + 4) = 0x01020000;
        }
        *(u8 *)(arg0 + 0x26F) &= 0x7F;
        break;
    }
}
