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
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct {
    u8 pad0[0x19AAA];
    s16 f19AAA;
    u8 pad19AAC[6];
    s16 f19AB2;
} GlobalC76B0;

extern s32 func_80032d14();
extern u32 func_80033604(void);
extern s32 func_80037780();
extern s32 func_80040e58();
extern s32 func_8004276c();
extern s32 func_80077d18();
extern s32 ovl28_8016435c();
extern s32 ovl28_8016676c();
extern s32 ovl28_8016684c();
extern s32 ovl28_801669dc();
extern s32 ovl28_80166b14();
extern s32 ovl28_80166ca4();
extern s32 ovl28_80167990();
extern GlobalC76B0 D_800c76b0;
extern s32 D_800e9028;

void ovl28_80167680(u8 *arg0, s32 arg1, s32 arg2) {
    SVECTOR sp10;
    MATRIX sp18;
    u16 ang;
    u8 *p;

    if ((*(u16 *)(arg0 + 0x2B8) & 0x10) && (*(u8 *)(arg0 + 6) == 0)) {
        p = *(u8 **)(arg0 + 0x234) + 0x178;
        ang = func_80032d14(*(s16 *)(arg0 + 0x2A), *(s16 *)(arg0 + 0x32), D_800c76b0.f19AAA, D_800c76b0.f19AB2);
        sp10.vx = 0;
        sp10.vy = ang;
        sp10.vz = 0;
        func_80040e58(&sp10, &sp18);
        sp10.vx = 0x64;
        sp10.vy = 0x100 - ((func_80033604() & 0xFF) * 2);
        sp10.vz = 0x80 - (func_80033604() & 0xFF);
        if (!((*(u8 *)(arg0 + 0x26E) % 3U) & 0xFF)) {
            sp10.vx = 0x64;
            sp10.vy = 0x3BC - ((func_80033604() & 0xFF) * 2);
        }
        func_8004276c(&sp18, &sp10, &sp10);
        sp10.vx += *(s16 *)(p + 0x4E);
        sp10.vy += *(s16 *)(p + 0x52);
        sp10.vz += *(s16 *)(p + 0x56);
        if (*(u8 *)(arg0 + 5) != 0x10) {
            func_80037780((((func_80033604() & 0xFF) * 8) + 0x17D0) | 0x10000, (s16)ang, &D_800e9028, &sp10);
            sp10.vy -= ((u8)(func_80033604() & 0x3F)) - 0x40;
            func_80037780(((func_80033604() & 0xFF) * 8) + 0x17D0, (s16)ang, &D_800e9028, &sp10);
            if (*(u8 *)(arg0 + 5) != 1) {
                func_80077d18(8, arg0);
            }
        }
        if (*(u8 *)(arg0 + 0x26E) < 3) {
            if (*(u8 *)(arg0 + 5) == 9) {
                ovl28_801669dc(arg0);
            }
            if (*(u8 *)(arg0 + 5) == 0x11) {
                ovl28_80166b14(arg0);
            }
            if (*(u8 *)(arg0 + 5) == 0xA) {
                ovl28_8016676c(arg0);
            }
            if (*(u8 *)(arg0 + 5) == 0xB) {
                ovl28_8016684c(arg0);
            }
        }
        if (*(u8 *)(arg0 + 5) == 0xE) {
            ovl28_80166ca4(arg0);
        }
        if (*(u8 *)(arg0 + 5) == 5 || *(u8 *)(arg0 + 5) == 6) {
            *(s8 *)(arg0 + 0x2C3) = 1;
        }
        if (*(u8 *)(arg0 + 5) == 0x10) {
            ovl28_8016676c(arg0);
        }
        *(s32 *)(arg0 + 4) = *(s32 *)(arg0 + 0x298);
        if (*(u16 *)(arg0 + 4) == 0x109) {
            ovl28_8016435c(arg0, arg1, arg2);
            return;
        }
    }
    ovl28_80167990(arg0, arg1, arg2);
}
