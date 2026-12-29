typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 pad0[0x19A3C];
    u32 f19A3C;
    u8 pad19A40[0x1C];
    u32 f19A5C;
} GlobalC76B0;

extern void func_80004a6c(s32, s32);
extern void func_80025f78(s32, s32, void *);
extern s32 func_8002767c(u8);
extern void func_8006c070(s32);
extern void func_80077430(s32, s32);
extern void func_800777d8(s32);
extern void func_8009ce40(void);
extern void func_8009ced8(void);
extern void func_8009e8d4(s32, s32);
extern void func_8009e93c(s32, s32, s32, s32);
extern void func_8009f320(s32);

extern u8 D_80012888;
extern GlobalC76B0 D_800c76b0;
extern s32 D_800e90f8;
extern u8 D_80119e70;
extern s32 D_80132628;
extern s32 D_80132644;
extern s32 D_80132660;
extern u8 D_80132728;
extern u8 D_80132729;
extern u8 D_8013272a;
extern u8 D_8013272b;
extern u8 D_8013272c;
extern u16 D_8013272e;
extern u16 D_8013273a;
extern u16 D_8013273c;
extern s32 D_80132740;

void func_8009de50(void) {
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
                func_80004a6c(1, 6);
            }
            if (D_8013273a == 0xFA) {
                D_80132740 = 3;
                func_8009e8d4(7, 0);
            }
            if (D_8013273a == 0x20B) {
                D_80132740 = 3;
                func_8009e8d4(0xB, 0);
                D_8013273a = 0;
                D_8013272e = 2;
            }
            break;
        case 2:
            if (D_8013273a == 1) {
                func_80004a6c(1, 7);
            }
            if (D_8013273a == 0xB) {
                D_80132740 = 0xC;
                func_8009e8d4(7, 0);
            }
            if (D_8013273a == 0x1B6) {
                D_80132740 = 0xC;
                func_8009e8d4(0xB, 0);
                D_8013273a = 0;
                D_8013272e = 3;
            }
            break;
        case 3:
            if (D_8013273a == 0xA) {
                func_80004a6c(1, 8);
            }
            if (D_8013273a == 0x14) {
                D_80132740 = 0x30;
                func_8009e8d4(7, 0);
            }
            if (D_8013273a == 0x8C) {
                D_80132740 = 0x30;
                func_8009e8d4(0xB, 0);
                D_8013273a = 0;
                D_8013272e = 4;
            }
            break;
        case 4:
            if (D_8013273a == 1) {
                func_80004a6c(1, 9);
            }
            if (D_8013273a == 0xB) {
                D_80132740 = 0xC0;
                func_8009e8d4(7, 0);
            }
            if (D_8013273a == 0x142) {
                D_80132740 = 0xC0;
                func_8009e8d4(0xB, 0);
                func_80025f78(0, 2, &D_80132628);
                func_80025f78(1, 2, &D_80132644);
                func_8009ce40();
                D_8013273a = 0;
                D_8013272e = 5;
            }
            break;
        case 5:
            if (D_8013273a == 0x80) {
                func_80004a6c(1, 0xE);
            }
            if (D_8013273a == 0x151) {
                func_8009ced8();
                D_80132728 = 8;
                D_8013273a = 0;
                D_8013272e = 6;
            }
            break;
        case 6:
            if (D_8013273a == 0x5A) {
                func_80004a6c(1, 0xA);
            }
            if (D_8013273a == 0x64) {
                D_80132740 = 0x300;
                func_8009e8d4(7, 0);
            }
            if (D_8013273a == 0x150) {
                D_80132740 = 0x300;
                func_8009e8d4(0xB, 0);
                D_8013273a = 0;
                D_8013272e = 7;
            }
            break;
        case 7:
            if (D_8013273a == 1) {
                func_80004a6c(1, 0xB);
            }
            if (D_8013273a == 0xB) {
                D_80132740 = 0xC00;
                func_8009e8d4(7, 0);
            }
            if (D_8013273a == 0x10A) {
                D_80132740 = 0xC00;
                func_8009e8d4(0xB, 0);
                D_8013273a = 0;
                D_8013272e = 8;
            }
            break;
        case 8:
            if (D_8013273a == 1) {
                func_80004a6c(1, 0xC);
            }
            if (D_8013273a == 0xB) {
                D_80132740 = 0x3000;
                func_8009e8d4(7, 0);
            }
            if (D_8013273a == 0x1B9) {
                D_80132740 = 0x3000;
                func_8009e8d4(0xB, 0);
                func_80025f78(1, 2, &D_80132660);
                func_8009ce40();
            }
            if (D_8013273a == 0x1C3) {
                D_80132740 = 0xC000;
                func_8009e8d4(7, 0);
            }
            if (D_8013273a == 0x2E2) {
                D_80132740 = 0xC000;
                func_8009e8d4(0xB, 0);
            }
            if (D_8013273a == 0x300) {
                D_8013273a = 0;
                D_8013272e = 9;
            }
            break;
        case 9:
            if (D_8013273a == 1) {
                func_80004a6c(1, 0xD);
            }
            if (D_8013273a == 0xB) {
                D_80132740 = 0x30000;
                func_8009e8d4(7, 0);
            }
            if (D_8013273a == 0x181) {
                D_80132740 = 0x30000;
                func_8009e8d4(0xB, 0);
            }
            if (D_8013273a == 0x253) {
                func_80077430(0x5A, 0x18);
                D_80132728 = 8;
                func_8009ced8();
                D_80132729 = 0;
                D_8013272c = 2;
            }
            if (D_8013273a >= 0x254U) {
                if (func_8002767c(D_8013272b) != 0) {
                    D_80132740 = 0;
                    func_8009e8d4(0, 1);
                    D_80132729 = 1;
                    D_8013272e = 0xA;
                    D_8013273a = 0;
                }
            }
            break;
        case 10:
            if (D_8013273a == 0x64 && D_80119e70 == 0) {
                D_800e90f8 = 1;
                D_800c76b0.f19A5C &= ~0x10;
                func_8006c070(0);
                func_8009f320(3);
                D_8013272e = 0xB;
                D_8013273a = 0;
            }
            break;
        case 11:
            if (!(D_800c76b0.f19A3C & 0x200)) {
                func_8006c070(1);
                D_8013272e = 0xC;
                D_8013273a = 0;
            }
            break;
        case 12:
            if (D_8013273a == 1) {
                func_8006c070(0);
                func_8009f320(0x10);
                D_8013272e = 0xD;
                D_8013273a = 0;
            }
            break;
        case 13:
            if (!(D_800c76b0.f19A3C & 0x200)) {
                func_8006c070(1);
                D_8013272e = 0xE;
                D_8013273a = 0;
            }
            break;
        case 14:
            if (D_8013273a == 0xA) {
                D_8013272a = 3;
                D_8013273c = 4;
            }
            break;
    }
    D_8013273a++;
}
