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
        u8 pad0[0x1CEF];
        u8 f1CEF;
    } s18000;
} GameState;

typedef struct {
    s16 v[2][3];
} Sp20;

extern s32 func_80032dbc();
extern s32 func_8003331c();
extern u32 func_80033604(void);
extern s32 func_80037780();
extern s32 func_80077adc();
extern s32 func_80089d54();
extern GameState D_800c76b0;
extern Sp20 ovl11_D_8016def4;

void ovl11_8016c6ac(u8 *arg0, s32 arg1, s32 arg2) {
    SVECTOR sp10;
    u8 sp18[2] = { 6, 10 };
    Sp20 sp20 = ovl11_D_8016def4;
    u8 *target;

    *(u32 *)arg0 |= 4;
    target = *(u8 **)(arg0 + 0x250);

    switch (*(u8 *)(arg0 + 6)) {
    case 0:
        *(s32 *)(arg0 + 0x1E8) = (sp18[*(u8 *)(arg0 + 5) - 2] << 24) + 0xF00;
        *(u8 *)(arg0 + 6) = 1;
        *(s16 *)(arg0 + 0x1F4) = 0x800;
        func_80032dbc(arg0, *(s32 *)(target + 0x28), *(s32 *)(target + 0x30), 0x800);
        if (*(u8 *)(arg0 + 5) & 1) {
            *(s16 *)(arg0 + 0x1F4) = 0;
            *(u16 *)(arg0 + 0x66) += 0x800;
        }
        func_80077adc(0x04000001, arg0 + 0x28);
        *(u8 *)(arg0 + 0x25C) |= 0x12;
    case 1:
        *(u16 *)(arg0 + 0x66) += *(u16 *)(arg0 + 0x1F4);
        func_8003331c(arg0, arg1, arg2, 0);
        *(u16 *)(arg0 + 0x66) -= *(u16 *)(arg0 + 0x1F4);
        *(u8 *)(arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x100);
        break;
    case 2:
        *(s32 *)(arg0 + 0x1E8) = (sp18[*(u8 *)(arg0 + 5) - 2] + 1) << 24;
        *(u8 *)(arg0 + 6) = 3;
    case 3:
        if (*(u8 *)(arg0 + 0x1E9) == 0) {
            u8 *p = *(u8 **)(arg0 + 0x234);
            s32 ang, off;
            sp10.vx = sp20.v[*(u8 *)(arg0 + 5) & 1][0];
            sp10.vy = sp20.v[*(u8 *)(arg0 + 5) & 1][1];
            sp10.vz = sp20.v[*(u8 *)(arg0 + 5) & 1][2];
            ang = *(u16 *)(arg0 + 0x66) + ((func_80033604() & 0xFF) * 2);
            off = ((*(u8 *)(arg0 + 5) & 1) * 0x800) - 0x100;
            func_80037780(0xFD0, (s16)(ang + off), p + 0x4A0, &sp10);
        }
        if (*(u8 *)(arg0 + 0x1E9) == 3) {
            u8 *p = *(u8 **)(arg0 + 0x234);
            s32 ang, off;
            sp10.vx = sp20.v[*(u8 *)(arg0 + 5) & 1][0];
            sp10.vy = sp20.v[*(u8 *)(arg0 + 5) & 1][1];
            sp10.vz = sp20.v[*(u8 *)(arg0 + 5) & 1][2];
            ang = *(u16 *)(arg0 + 0x66) + ((func_80033604() & 0xFF) * 2);
            off = ((*(u8 *)(arg0 + 5) & 1) * 0x800) - 0x100;
            func_80037780(0x17D0, (s16)(ang + off), p + 0x4A0, &sp10);
        }
        *(u16 *)(arg0 + 0x66) += *(u16 *)(arg0 + 0x1F4);
        func_8003331c(arg0, arg1, arg2, 0);
        *(u16 *)(arg0 + 0x66) -= *(u16 *)(arg0 + 0x1F4);
        func_80089d54(arg0, arg1, arg2, 0x100);
        break;
    case 4:
        *(s32 *)(arg0 + 0x1E8) = ((sp18[*(u8 *)(arg0 + 5) - 2] + 2) << 24) + 0x700;
        *(u8 *)(arg0 + 6) = 5;
        goto L_step;
    case 6:
        *(s32 *)(arg0 + 0x1E8) = 0x09000000;
        *(u8 *)(arg0 + 6) = 7;
        if (*(u8 *)(arg0 + 5) & 1) {
            *(s16 *)(arg0 + 0x1F4) = 0x800;
            *(u16 *)(arg0 + 0x66) += 0x800;
        }
    case 5:
    case 7:
    L_step:
        *(u16 *)(arg0 + 0x66) += *(u16 *)(arg0 + 0x1F4);
        func_8003331c(arg0, arg1, arg2, 0);
        *(u16 *)(arg0 + 0x66) -= *(u16 *)(arg0 + 0x1F4);
        *(u8 *)(arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x200);
        break;
    case 8:
        *(s32 *)(arg0 + 4) = 0x01000000;
        D_800c76b0.s18000.f1CEF &= ~0x80;
        *(u8 *)(arg0 + 0x25C) &= ~0x12;
        *(u32 *)arg0 &= ~0x1004;
        *(u32 *)target &= ~0x1004;
        break;
    }
}
