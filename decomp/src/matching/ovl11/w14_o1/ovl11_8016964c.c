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
    u8 b[8];
} Chunk8;

typedef union {
    s32 w;
    struct { s16 hi, lo; } h;
} WordHalf;

typedef struct {
    u8 pad0[0x19AA8];
    WordHalf f19AA8;
    s32 f19AAC;
    WordHalf f19AB0;
    u8 pad19AB4[0x23B];
    u8 f19CEF;
} GlobalC76B0;

extern s32 func_80032b5c();
extern s32 func_80032d14();
extern s32 func_80032dbc();
extern s32 func_80032e74();
extern u32 func_80033604(void);
extern s32 func_80037780();
extern s32 func_80077d18();
extern s32 func_80089d54();
extern GlobalC76B0 D_800c76b0;
extern const Chunk8 ovl11_D_8016de1c;

void ovl11_8016964c(u8 *arg0, s32 arg1, s32 arg2) {
    SVECTOR sp10;
    Chunk8 sp18 = ovl11_D_8016de1c;

    switch (*(u8 *)(arg0 + 6)) {
    case 0: {
        u8 v = sp18.b[func_80033604() & 7];
        *(u8 *)(arg0 + 6) = 1;
        *(s32 *)(arg0 + 0x1E8) = (v << 24) + 0x700;
        *(s16 *)(arg0 + 0x1F4) = func_80032d14(*(s16 *)(arg0 + 0x2A), *(s16 *)(arg0 + 0x32), D_800c76b0.f19AA8.h.lo, D_800c76b0.f19AB0.h.lo);
        if ((u8)(*(u8 *)(arg0 + 0x26E) % 3U) != 0) {
            u8 *p = *(u8 **)(arg0 + 0x234);
            u32 r;
            sp10.vx = 0x100 - ((func_80033604() & 0xFF) * 2);
            sp10.vy = 0x138 - ((func_80033604() & 0xFF) * 4);
            sp10.vz = 0x100 - ((func_80033604() & 0xFF) * 2);
            r = func_80033604();
            func_80037780(((r & 1) << 16) | (((func_80033604() & 0xFF) * 8) + 0x1B58), *(s16 *)(arg0 + 0x1F4), p + 0x38, &sp10);
        } else {
            u8 *p = *(u8 **)(arg0 + 0x234);
            u32 r;
            sp10.vx = 0x7F - (func_80033604() & 0xFF);
            sp10.vy = 0x39F - (func_80033604() & 0xFF);
            sp10.vz = 0x7F - (func_80033604() & 0xFF);
            r = func_80033604();
            func_80037780(((r & 1) << 16) | (((func_80033604() & 0xFF) * 8) + 0x17D0), *(s16 *)(arg0 + 0x1F4), p + 0x1B0, &sp10);
        }
        if (*(u8 *)(arg0 + 0x2D5) == 0) {
            func_80077d18(0xC, arg0);
            *(u8 *)(arg0 + 0x2D5) = 0x96;
        }
        *(s16 *)(arg0 + 0x1F4) = func_80032d14(*(s16 *)(arg0 + 0x2A), *(s16 *)(arg0 + 0x32), D_800c76b0.f19AA8.h.lo, D_800c76b0.f19AB0.h.lo);
        *(s16 *)(arg0 + 0x1E0) = (func_80033604() & 0x3F) + 0x14;
        *(s16 *)(arg0 + 0x1E4) = 0x40 - (func_80033604() & 0x7F);
        func_80032b5c(arg0, (*(s16 *)(arg0 + 0x1F4) - *(s16 *)(arg0 + 0x66)) + 0x800);
        {
            s32 r = (func_80033604() & 0x7F) - 0x40;
            *(s16 *)(arg0 + 0x66) -= r;
        }
        func_80032dbc(arg0, D_800c76b0.f19AA8.w, D_800c76b0.f19AB0.w, 0x10);
    }
    case 1:
        *(u8 *)(arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x200);
        break;
    case 2: {
        s32 flag;
        *(s32 *)(arg0 + 4) = 0x01010000;
        if (func_80033604() & 1) {
            *(s32 *)(arg0 + 4) = 0x01020000;
        }
        flag = (func_80032e74(arg0, D_800c76b0.f19AA8.w, D_800c76b0.f19AB0.w, 0x200) == 0 &&
                *(u32 *)(arg0 + 0x28C) < 0x1388U &&
                !(D_800c76b0.f19CEF & 0x80) &&
                (func_80033604() & 7) == 0);
        if (flag) {
            *(s32 *)(arg0 + 4) = 0x010B0000;
        }
        break;
    }
    }
}
