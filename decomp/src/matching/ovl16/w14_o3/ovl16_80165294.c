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
    u8 pad0[4];
    s32 f04;
} SubWork;

typedef struct {
    u8 pad0[0x66];
    s16 f66;
} PlayerWork;

typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad[0x288];
        PlayerWork *f288;
    } s18000;
} GameState;

typedef struct {
    u8 pad0[4];
    s32 f04;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[8];
    s32 f70;
    u8 pad74[0x136];
    u16 f1AA;
    u8 pad1AC[0x36];
    s16 f1E2;
    u8 pad1E4[4];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x7A];
    s16 f270;
    u8 pad272[0x43];
    u8 f2B5;
    u8 pad2B6[6];
    s32 f2BC;
    u8 pad2C0[4];
    s32 f2C4;
    u16 f2C8;
    u8 pad2CA[4];
    s8 f2CE;
} Work16;

typedef struct {
    u8 pad0[6];
    u8 f06;
} Work16Hdr;

extern s32 func_80032d14(s32, s32, s32, s32);
extern void func_80036e70(void *);
extern void func_8008383c(s32, s32, SVECTOR *, SVECTOR *);
extern s32 func_8008a994(void *, s32, s32, s32);
extern s32 ovl16_80162768(void *);
extern GameState D_800c76b0;
extern SVECTOR ovl16_D_8016700c;

void ovl16_80165294(Work16 *arg0, s32 arg1, s32 arg2) {
    SVECTOR sv;

    switch (((Work16Hdr *)arg0)->f06) {
    case 0:
        arg0->f1E8 = 0x03000000;
        arg0->f2BC = 0;
        arg0->f2CE = 0;
        arg0->f1E2 = 0;
        arg0->f2C8 |= 2;
        ((Work16Hdr *)arg0)->f06++;
    case 1:
        func_8008a994(arg0, arg1, arg2, 0x1000);
        if ((arg0->f1AA & 0xF) == 1) {
            if (arg0->f270 != 0) {
                arg0->f2CE = 5;
                arg0->f1E8 = 0x0C000000;
                arg0->f1F4 = -1;
                ((Work16Hdr *)arg0)->f06++;
            }
        } else if (arg0->f2B5 == 2 || (arg0->f2C4 = ovl16_80162768(arg0)) != 0) {
            arg0->f2CE = 5;
            arg0->f1E8 = 0x0C000000;
            arg0->f1F4 = -1;
            ((Work16Hdr *)arg0)->f06++;
        }
        break;
    case 2:
        arg0->f1E2 += 0x48;
        arg0->f2C += arg0->f1E2;
        if (func_8008a994(arg0, arg1, arg2, 0x1000) != 0) {
            arg0->f1E8 = 0x0D000000;
            ((Work16Hdr *)arg0)->f06++;
        }
        break;
    case 3:
        sv = ovl16_D_8016700c;
        arg0->f2C += 0xA8C;
        func_8008383c(arg0->f66, arg0->f70, &sv, &sv);
        D_800c76b0.s18000.f288->f66 = (func_80032d14(0, 0, sv.vx, sv.vz) + 0x100) & 0xC00;
        func_80036e70(arg0);
        ((Work16Hdr *)arg0)->f06++;
    case 4:
        arg0->f1E8 = 0x0D000000;
        arg0->f1E2 += 0x48;
        arg0->f2C += arg0->f1E2;
        func_8008a994(arg0, arg1, arg2, 0x1000);
        if (arg0->f2C + arg0->f1E2 + 0x48 >= 0) {
            arg0->f1E8 = 0x0D000000;
            ((Work16Hdr *)arg0)->f06++;
        }
        break;
    case 5:
        arg0->f2CE = 4;
        arg0->f2C = 0;
        if (func_8008a994(arg0, arg1, arg2, 0x1000) != 0) {
            arg0->f04 = 0x01000000;
        }
        break;
    }
    arg0->f1F4++;
}
