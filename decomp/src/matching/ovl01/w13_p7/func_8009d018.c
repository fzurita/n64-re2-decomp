typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 pad[0x14];
    s32 f_14;
    u8 pad2[4];
} Img28;

typedef struct {
    u8 pad[0x19A3C];
    s32 f_19A3C;
    u8 pad2[0x19A5C - 0x19A40];
    s32 f_19A5C;
} S_800c76b0;

extern void func_80004a6c(s32, s32);
extern void func_80025f78(s32, s32, void *);
extern s32 func_8002767c(s32);
extern void func_8006c070(s32);
extern void func_80077430(s32, s32);
extern void func_800777d8(s32);
extern void func_8009ce40(void);
extern void func_8009ced8(void);
extern void func_8009e8d4(s32, s32);
extern void func_8009e93c(s32, s32, s32, s32);
extern void func_8009f320(s32);

extern u8 D_80012888;
extern s32 D_800c52d8;
extern S_800c76b0 D_800c76b0;
extern s32 D_800e90f8;
extern u8 D_80119e70;
extern Img28 D_80132628;
extern Img28 D_80132644;
extern Img28 D_80132660;
extern Img28 D_8013267c;
extern Img28 D_80132698;
extern Img28 D_801326b4;
extern Img28 D_801326d0;
extern Img28 D_80132708;
extern u8 D_80132728;
extern u8 D_80132729;
extern u8 D_8013272a;
extern u8 D_8013272b;
extern u8 D_8013272c;
extern u16 D_8013272e;
extern u16 D_8013273a;
extern u16 D_8013273c;
extern s32 D_80132740;

void func_8009d018(void) {
    switch (D_8013272e) {
    case 0:
        func_8009e93c(3, 0, 0xFFFF, 0);
        func_800777d8(0x01006B00);
        D_80012888 = 0x6B;
        D_8013273a = 0;
        D_8013272e = 1;
        D_8013272b = 3;
        break;
    case 1:
        if (D_8013273a == 0xF0) {
            func_80025f78(1, 2, &D_80132644);
            func_80025f78(0, 2, &D_80132628);
            func_8009ce40();
        }
        if (D_8013273a == 0x1A4) {
            func_80004a6c(1, 1);
        }
        if (D_8013273a == 0x1AE) {
            D_80132740 = 3;
            func_8009e8d4(7, 1);
        }
        if (D_8013273a == 0x319) {
            D_80132740 = 3;
            func_8009e8d4(0xB, 0);
        }
        if (D_8013273a == 0x337) {
            D_80132644.f_14 = D_800c52d8 + 0xF230;
            func_80025f78(0, 2, &D_80132644);
            func_8009ced8();
            D_8013272b = 0;
            func_8009ce40();
            D_80132728 = 8;
            D_80132740 = 0x3C;
            func_8009e8d4(0x17, 0);
            D_8013272e = 2;
            D_8013273a = 0;
        }
        break;
    case 2:
        if ((D_8013273a & 0xF) == 0) {
            D_80132660.f_14 += 0x140;
            func_80025f78(0, 2, &D_80132660);
        }
        if (D_8013273a == 0x40) {
            func_80004a6c(1, 2);
        }
        if (D_8013273a == 0x4A) {
            D_80132740 = 0xC0;
            func_8009e8d4(7, 0);
        }
        if (D_8013273a == 0x15D) {
            D_80132740 = 0xC0;
            func_8009e8d4(0xB, 0);
        }
        if (D_8013273a == 0x167) {
            D_80132740 = 0x300;
            func_8009e8d4(7, 0);
        }
        if (D_8013273a == 0x36B) {
            D_80132740 = 0x300;
            func_8009e8d4(0xB, 0);
            func_8009ced8();
        }
        if (D_8013273a == 0x389) {
            D_80132740 = 0x3C;
            func_8009e8d4(0x1B, 0);
            D_80132740 = 0x400;
            func_8009e8d4(0x47, 0);
            D_8013272e = 3;
            D_8013273a = 0;
        }
        break;
    case 3:
        if (D_8013273a == 0x5E) {
            func_80025f78(1, 2, &D_8013267c);
            D_8013272b = 3;
            func_8009ce40();
            D_80132740 = 0x7800;
            func_8009e8d4(7, 0);
            func_80004a6c(1, 3);
        }
        if (D_8013273a == 0x68) {
            D_80132740 = 0x18000;
            func_8009e8d4(7, 0);
        }
        if (D_8013273a == 0xCC) {
            D_80132740 = 0x400;
            func_8009e8d4(0x4B, 0);
        }
        if (D_8013273a == 0x17D) {
            D_80132740 = 0x18000;
            func_8009e8d4(0xB, 0);
        }
        if (D_8013273a == 0x19B) {
            func_80025f78(0, 2, &D_80132698);
            D_8013272b = 3;
            D_80132728 = 0;
            func_8009ced8();
            D_8013272b = 0;
            func_8009ce40();
            D_80132740 = 0x7800;
            func_8009e8d4(0xB, 0);
            D_8013272e = 4;
            D_8013273a = 0;
        }
        break;
    case 4:
        if (D_8013273a == 0x5E) {
            D_80132740 = 0;
            func_8009e8d4(0, 1);
            func_80004a6c(1, 4);
        }
        if (D_8013273a == 0x68) {
            D_80132740 = 0x60000;
            func_8009e8d4(7, 0);
        }
        if (D_8013273a == 0x226) {
            D_80132708 = D_801326d0;
            D_80132728 ^= 2;
            func_8009ced8();
            D_80132740 = 0x60000;
            func_8009e8d4(0xB, 0);
        }
        if (D_8013273a == 0x244) {
            D_80132728 = 8;
            D_80132740 = 0x80000;
            func_8009e8d4(0x27, 0);
            D_8013272e = 5;
            D_8013273a = 0;
        }
        break;
    case 5:
        if (D_8013273a == 0x60) {
            func_80025f78(1, 2, &D_801326b4);
            D_8013272b = 3;
            D_80132728 = 0;
            func_8009ce40();
            D_80132740 = 0xF00000;
            func_8009e8d4(7, 0);
            func_80004a6c(1, 5);
        }
        if (D_8013273a == 0x6A) {
            D_80132740 = 0x03000000;
            func_8009e8d4(7, 0);
        }
        if (D_8013273a == 0xC9) {
            D_80132740 = 0x03000000;
            func_8009e8d4(0xB, 0);
        }
        if (D_8013273a == 0xD3) {
            D_80132740 = 0x0C000000;
            func_8009e8d4(7, 0);
        }
        if (D_8013273a == 0x105) {
            D_80132740 = 0x80000;
            func_8009e8d4(0x2B, 0);
        }
        if (D_8013273a == 0x145) {
            D_80132740 = 0x0C000000;
            func_8009e8d4(0xB, 0);
        }
        if (D_8013273a == 0x1BD) {
            func_80077430(0x5A, 0x18);
            D_80132728 = 8;
            D_80132729 = 0;
            D_8013272c = 2;
            func_8009ced8();
        }
        if (D_8013273a >= 0x1BE) {
            if (func_8002767c(D_8013272b) != 0) {
                D_80132729 = 1;
                D_80132740 = 0;
                func_8009e8d4(0, 1);
                D_8013272e = 6;
                D_8013273a = 0;
            }
        }
        break;
    case 6:
        if (D_8013273a == 0x64 && D_80119e70 == 0) {
            D_800e90f8 = 1;
            D_800c76b0.f_19A5C &= ~0x10;
            func_8006c070(0);
            func_8009f320(3);
            D_8013272e = 7;
            D_8013273a = 0;
        }
        break;
    case 7:
        if (!(D_800c76b0.f_19A3C & 0x200)) {
            func_8006c070(1);
            D_8013272e = 8;
            D_8013273a = 0;
        }
        break;
    case 8:
        if (D_8013273a == 1) {
            func_8006c070(0);
            func_8009f320(0xF);
            D_8013272e = 9;
            D_8013273a = 0;
        }
        break;
    case 9:
        if (!(D_800c76b0.f_19A3C & 0x200)) {
            func_8006c070(1);
            D_8013272e = 0xA;
            D_8013273a = 0;
        }
        break;
    case 10:
        if (D_8013273a == 0xA) {
            D_8013272a = 3;
            D_8013273c = 4;
        }
        break;
    }
    D_8013273a++;
}
