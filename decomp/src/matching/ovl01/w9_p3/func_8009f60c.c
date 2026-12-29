typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

extern void func_8000ec60(s32);
extern void func_8009ec1c(void *, s32);
extern void func_8009eee0(s32, s32);
extern s32 func_80180c10(void);
extern volatile s32 D_801344c4;
extern volatile s32 D_801344c8;
extern volatile s32 D_801344cc;
extern volatile s32 D_801344d0;
extern volatile s32 D_801344d4;
extern volatile s32 D_801344d8;
extern volatile s32 D_801344f4;
extern volatile s32 D_801344f8;
extern volatile s32 D_801344fc;
extern s32 D_80184b30[];
extern volatile u8 D_80184b38;
extern s32 D_80184b3c;
extern volatile s32 D_8018547c;

void func_8009f60c(void) {
    s32 state;

    D_801344c4 = D_801344c8;
    state = D_801344c4;
    switch (state) {
    case 0:
        D_801344d4 = 0;
        D_801344d8 = 0;
        break;
    case 1:
        while (D_801344f4 != 0) {
        }
        func_8009eee0(D_80184b30[D_80184b38 ^ 1], D_80184b30[D_80184b38]);
        D_801344cc = 0;
        D_801344c8 = 2;
        D_801344d4++;
        break;
    case 2:
        D_801344cc++;
        D_80184b38 ^= 1;
        func_8000ec60(D_80184b30[D_80184b38]);
        D_801344c8 = 3;
        break;
    case 3:
        D_801344cc = 0;
        if (D_801344d8 != 0) {
            if (func_80180c10() != 0) {
                D_8018547c = 1;
                D_801344d8 = 0;
            } else {
                if (!(D_801344d8 & 1)) {
                    D_801344d4++;
                }
                D_801344d8--;
            }
        } else {
            D_801344c8 = 4;
        }
        break;
    case 4:
        D_801344cc++;
        if (D_801344d0 != 0) {
            D_801344d0 = 0;
            D_801344fc = D_80184b38 ^ 1;
            func_8009ec1c(&D_80184b3c, D_80184b30[D_80184b38 ^ 1]);
            D_801344d4++;
            D_801344c8 = 1;
        }
        break;
    }
    D_801344f8++;
}
