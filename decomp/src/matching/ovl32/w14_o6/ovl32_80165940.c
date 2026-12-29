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
        u8 pad0[0x1A84];
        u8 f1A84;
        u8 f1A85;
        u8 pad1A86[0x1EC];
        s16 f1C72;
        u8 pad1C74[0x40];
        u8 *f1CB4;
        u8 pad1CB8[0x18];
        void *f1CD0;
        u8 pad1CD4[0x1B];
        u8 f1CEF;
    } s18000;
} GameState;

extern s32 func_80033024();
extern u32 func_80033604(void);
extern s32 func_80037780();
extern s32 func_80052bd0();
extern s32 func_80052c6c();
extern s32 func_80059e00();
extern s32 func_80077d18();
extern GameState D_800c76b0;
extern s32 D_800e1134;
extern s32 D_800e1158;

void ovl32_80165940(u8 *arg0, u8 *arg1) {
    SVECTOR sp10;

    switch (*(u8 *)(arg0 + 0x2B5)) {
    case 0:
        *(u8 *)(arg0 + 0x2B5) = 1;
        *(u16 *)(arg0 + 0x2B8) = 0;
        *(u16 *)(arg0 + 0x2BA) = 0;
        *(s8 *)(arg0 + 0x2B7) = 0;
    case 1:
        if (*(s16 *)(*(u8 **)(arg1 + 0x120) + 0x18) != 0) {
            *(s16 *)(*(u8 **)(arg1 + 0x120) + 0x18) >>= 1;
        }
        *(s16 *)(*(u8 **)(arg1 + 0x120) + 0xC) -= *(s16 *)(arg0 + 0x2B8);
        if (*(s16 *)(*(u8 **)(arg1 + 0x120) + 0xC) < -0xFD0) {
            *(u8 *)(arg0 + 0x2B5) = 2;
        }
        *(s16 *)(*(u8 **)(arg1 + 0x120) + 0x18) += *(s16 *)(arg0 + 0x2B8) >> 1;
        *(u16 *)(arg0 + 0x2B8) += 0x20;
        break;
    case 2:
        *(s16 *)(*(u8 **)(arg1 + 0x120) + 0xC) += *(s16 *)(arg0 + 0x2B8);
        if (*(s16 *)(*(u8 **)(arg1 + 0x120) + 0xC) > 0) {
            *(s16 *)(*(u8 **)(arg1 + 0x120) + 0xC) = 0;
        }
        *(s16 *)(*(u8 **)(arg1 + 0x120) + 0x18) += *(s16 *)(arg0 + 0x2B8);
        if (*(s16 *)(*(u8 **)(arg1 + 0x120) + 0x18) >= 0x15C5) {
            *(u8 *)(arg0 + 0x2B5) = 3;
            *(u16 *)(arg0 + 0x2BA) = 0xF;
            func_80077d18(6, arg0);
        }
        *(s32 *)(arg0 + 0x28) += *(s16 *)(arg0 + 0x2B8) >> 3;
        if (*(s32 *)(arg0 + 0x28) >= 0x2EE1) {
            *(s32 *)(arg0 + 0x28) -= *(s16 *)(arg0 + 0x2B8) >> 3;
        }
        if ((*(s16 *)(arg0 + 0x2B8) >> 3) >= 0xB) {
            *(s8 *)(arg0 + 0x2C1) = 4;
        }
        *(s16 *)(arg0 + 0x150) += 0x1F4;
        if (*(s16 *)(arg0 + 0x150) >= 0xE75) {
            *(s16 *)(arg0 + 0x150) = 0xE74;
        }
        *(s32 *)(arg0 + 0x140) += 0x384;
        if (func_80033024(arg0 + 0x140, &D_800e1158, 0x5DC) != 0 &&
            (D_800c76b0.s18000.f1CEF == 0 ||
             (*(s8 *)(arg0 + 0x2B7) == 0 && D_800c76b0.s18000.f1C72 >= 0 &&
              D_800c76b0.s18000.f1A84 == 5 && D_800c76b0.s18000.f1A85 < 2))) {
            func_80059e00(0x28, 1);
            if ((((u32)arg1) << 1) & 1U) {
                func_80052bd0(0, (s32)arg1);
            }
            D_800e1134 = 0x02020000;
            D_800c76b0.s18000.f1CD0 = arg0;
            D_800c76b0.s18000.f1CEF |= 0x80;
            *(s8 *)(arg0 + 0x2B7) = 0xA;
            func_80077d18(0xE, arg0);
            func_80052bd0(8, 0);
            func_80052c6c(0xA, 0xFA, 4);
        }
        *(s32 *)(arg0 + 0x140) -= 0x384;
        *(u16 *)(arg0 + 0x2B8) += 0x100;
        break;
    case 3:
        if (--(*(s16 *)(arg0 + 0x2BA)) == -1) {
            *(u8 *)(arg0 + 0x2B5) = 4;
        }
        *(s16 *)(*(u8 **)(arg1 + 0x120) + 0x18) = (*(u16 *)(*(u8 **)(arg1 + 0x120) + 0x18) + 0x40) - ((*(u16 *)(arg0 + 0x2BA) & 1) << 8);
        break;
    case 4:
        *(s16 *)(*(u8 **)(arg1 + 0x120) + 0x18) -= 0x40;
        *(s32 *)(arg0 + 0x140) += 0x384;
        if (func_80033024(arg0 + 0x140, &D_800e1158, 0xBB8) != 0) {
            *(s16 *)(*(u8 **)(arg1 + 0x120) + 0x18) -= 0x20;
        }
        *(s32 *)(arg0 + 0x140) -= 0x384;
        if (*(s16 *)(*(u8 **)(arg1 + 0x120) + 0x18) < 0) {
            *(s16 *)(*(u8 **)(arg1 + 0x120) + 0x18) = 0;
            *(s8 *)(arg0 + 0x2B4) = 0;
            *(u8 *)(arg0 + 0x2B5) = 0;
            *(s8 *)(arg0 + 0x2C5) = 5;
        }
        *(s16 *)(arg0 + 0x150) -= 0xF;
        if (*(s16 *)(arg0 + 0x150) < 0x898) {
            *(s16 *)(arg0 + 0x150) = 0x898;
        }
        break;
    }
    if (*(s8 *)(arg0 + 0x2B7) != 0) {
        u8 *p1 = *(u8 **)(arg0 + 0x234);
        u8 *p2;
        *(u8 *)(arg0 + 0x2B7) -= 1;
        sp10.vx = 0x4B0;
        sp10.vy = ((func_80033604() & 0xFF) * 2) + 0x38;
        sp10.vz = (func_80033604() & 0xFF) + 0x80;
        p1 += 0x618;
        func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 4) + 0x2770), *(s16 *)(arg0 + 0x66), p1, &sp10);
        sp10.vx = 0x578;
        sp10.vy = ((func_80033604() & 0xFF) * 2) + 0x38;
        sp10.vz = (func_80033604() & 0xFF) + 0x80;
        func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 4) + 0x2770), *(s16 *)(arg0 + 0x66), p1, &sp10);
        p2 = D_800c76b0.s18000.f1CB4;
        sp10.vx = 0x100 - ((func_80033604() & 0xFF) * 2);
        sp10.vy = 0;
        sp10.vz = 0x100 - ((func_80033604() & 0xFF) * 2);
        func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 4) + 0x17D0), 0, p2 + 0x38, &sp10);
    }
}
