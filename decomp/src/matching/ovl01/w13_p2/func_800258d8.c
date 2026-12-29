typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

extern void func_80004954(void);
extern void func_80026980(s32);
extern void func_80025ba8(s32);
extern void func_8006be10(void);
extern void func_8000e350(s32);
extern void func_8008af50(s32);
extern s32 func_8008b0ec(s32);
extern void func_80025474(s32);
extern void func_800254f4(s32);
extern void func_80025574(s32);
extern void func_8002584c(s32);
extern void func_800850e0(void);
extern s32 func_8008b048(s32);
extern s32 func_8004cfcc(s32);
extern s32 func_8008af80(s32);

extern s32 D_800e910c;
extern s32 D_800c56e8;
extern s32 D_8010b6e8;
extern s16 *D_8010b6e0;
extern s16 *D_8010b6e4;
extern s32 D_801137f0;
extern s32 D_801137f4;
extern s32 D_800c4ea0;
extern s32 D_800c56e4;
extern s32 D_8010b6d0;
extern s32 D_800c52d8;
extern s32 D_800c52dc;

void func_800258d8(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 i;
    s16 *p;
    s32 tmp;

    func_80004954();
    func_80026980(0xC);
    D_800e910c = -1;
    D_800c56e8 = D_8010b6e8;
    func_80025ba8(0xC);
    func_8006be10();
    func_8000e350(1);

    i = D_801137f0 * D_801137f4 * 2;
    if (D_8010b6e0 > D_8010b6e4) p = D_8010b6e4; else p = D_8010b6e0;
    while (--i != -1) {
        *p++ = 0;
    }

    func_8008af50(3);
    tmp = func_8008b0ec(0x3A98);
    D_800c4ea0 = tmp;
    D_800c56e4 = tmp + 0x3A98;
    func_8008af50(1);
    func_80025474(arg0);
    func_800254f4(arg1);
    func_80025574(arg2);
    func_8002584c(arg3);
    func_800850e0();
    D_8010b6d0 = func_8004cfcc(func_8008b048(1));
    func_8008af50(3);
    D_800c52d8 = func_8008af80(0xAF800);
    D_800c52dc = func_8008af80(0x5C000);
    func_8008af50(1);
}
