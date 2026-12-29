typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u32 flags;
    u8 pad04[0x12C];
    u32 f130;
    u32 f134;
    u8 pad138[0x40];
} Part12;

typedef struct {
    u8 pad0[7];
    s8 f07;
    u8 f08;
} Sub2B4;

typedef struct {
    u8 pad0[4];
    s32 f04;
    u8 f08;
    u8 pad09[0x5D];
    u16 f66;
    u8 pad68[0x1BC];
    s32 f224;
    s32 f228;
    u8 pad22C[8];
    Part12 *f234;
    u8 pad238[0x18];
    void *f250;
    u8 pad254[0x1B];
    u8 f26F;
} PlayerWork;

typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad[0x1A3C];
        u32 f1A3C;
        u8 pad1A40[0x38];
        u16 f1A78;
        u8 pad1A7A[6];
        PlayerWork pl;
    } s18000;
} GameState;

typedef struct {
    u8 pad0[4];
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 pad08[0x24];
    s32 f2C;
    u8 pad30[0x36];
    u16 f66;
    u8 pad68[0x178];
    s16 f1E0;
    s16 f1E2;
    u8 pad1E4[4];
    s32 f1E8;
    u8 pad1EC[0x1A];
    s8 f206;
    u8 pad207[0x1D];
    s32 f224;
    s32 f228;
    u8 pad22C[8];
    Part12 *f234;
    u8 pad238[0x26];
    s16 f25E;
    u8 pad260[0x54];
    Sub2B4 f2B4;
} Work12;

typedef struct {
    u8 pad0[6];
    s16 f06_16;
    u8 pad08[0x1E1];
    u8 f1E9;
    u8 pad1EA[0xCB];
    s8 f2B5;
    u8 pad2B6[5];
    s8 f2BB;
} Work12Alt;

extern void func_80032bd8(void *, s32, s32);
extern void func_800331fc(void *, s32, s32, s32);
extern void func_8003331c(void *, s32, s32, s32);
extern s32 func_800334c8(void *, s32, s32, s32);
extern void func_80033648(void *);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern void func_80052d10(s32, s32, s32, s32);
extern s32 func_80089d54(void *, s32, s32, s32);
extern void ovl12_80166980(void *, s32, s32);

extern GameState D_800c76b0;
extern u8 ovl12_D_80166dd8[];

void ovl12_801638b4(Work12 *arg0, s32 arg1, s32 arg2) {
    PlayerWork *pl = &D_800c76b0.s18000.pl;
    Sub2B4 *sub = &arg0->f2B4;
    u32 i;
    Part12 *p;

    if (arg0->f07 == 0) {
        arg0->f07 = 1;
        sub->f08 = 0;
        arg0->f1E0 = 0;
        arg0->f206 = 0xC;
        arg0->f1E8 = 0x17001F00;
        func_80089d54(arg0, arg1, arg2, 0x80);
        sub->f07 = 0;
        pl->f250 = arg0;
        func_800331fc(pl, arg1, arg2, 0);
        pl->f224 = arg0->f224;
        pl->f228 = arg0->f228;
        pl->f26F |= 0x80;
        pl->f66 = arg0->f66 + 0x800;
        pl->f04 = 0x06000000;
        func_80052d10(0x1E, 0x32, 0x96, 0);
        func_80052c6c(8, 0xFA, 0x1E);
        func_80052bd0(5, 0x32);
        func_80052c6c(0x3C, 0x78, 0x32);
        func_80052bd0(5, 0x46);
        func_80052bd0(5, 0x55);
        func_80052bd0(0x14, 0x64);
        func_80052d10(8, 0x64, 0xFA, 0x71);
        func_80052d10(0x3C, 0xFA, 0, 0x79);
    } else {
        func_800331fc(pl, arg1, arg2, 0);
        func_8003331c(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x80) != 0) {
            ((Work12Alt *)arg0)->f06_16 = 0x100;
            arg0->f1E8 = 0x18001F00;
            func_800334c8(arg0, arg1, arg2, 0);
            func_80089d54(arg0, arg1, arg2, 0x80);
            ((Work12Alt *)arg0)->f2BB = 0;
            return;
        }
        if (((Work12Alt *)arg0)->f1E9 == 0x62) {
            sub->f07 = 0x12;
            p = &arg0->f234[4];
            p->flags |= 0x80;
            p->f130 = 0x60;
            p->f134 = 0x101010;
        }
        if (((Work12Alt *)arg0)->f1E9 == 0x66) {
            for (i = 0; i < 4; i++) {
                p = &D_800c76b0.s18000.pl.f234[ovl12_D_80166dd8[i]];
                p->f130 = 0x60;
                p->f134 = 0x101010;
                p->flags |= 0x80;
            }
        }
    }
    if (arg0->f206 == 0 || (pl->f08 & 1)) {
        if (sub->f08 == 0) {
            sub->f08 = 1;
            D_800c76b0.s18000.f1A3C |= 0x04000100;
            D_800c76b0.s18000.f1A78 |= 0x40;
        }
        func_80032bd8(arg0, 0, 0);
        arg0->f1E2 += 0x28;
        if (arg0->f2C >= arg0->f25E) {
            arg0->f2C = arg0->f25E;
            arg0->f1E2 = 0;
            ((Work12Alt *)arg0)->f2B5 = 0;
        }
        if (pl->f08 & 1) {
            arg0->f206--;
        }
    } else {
        arg0->f206--;
    }
    ovl12_80166980(arg0, 4, 0);
    ovl12_80166980(arg0, 8, 4);
    ovl12_80166980(arg0, 8, 4);
    func_80033648(arg0);
}
