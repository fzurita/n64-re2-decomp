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

typedef struct {
    u8 f0;
    u8 pad1[0x2D7];
    u8 f2D8;
    u8 f2D9;
    u8 pad2DA[4];
    u8 f2DE;
    u8 pad2DF[5];
    u8 buf[32];
} Kbd52ffc;

extern s32 func_800532b4(void);
extern u8 func_80053994(u8);
extern void func_800539a0(s32, void *, s32 *);
extern void func_80053c4c(u32);

extern s32 D_800b8c00;
extern Kbd52ffc *D_8010d940;

s32 func_80052ffc(u32 arg0, u32 arg1) {
    s32 sp10 = 0;
    Kbd52ffc *kbd = D_8010d940;

    if (func_800532b4() != 0) {
        kbd->f2DE = 1;
        if (kbd->f2D9 == 1) {
            kbd->f2D8 = 0;
            goto submit;
        }
        if (arg0 == 0) {
            switch (arg1) {
                case 0:
                    kbd->buf[kbd->f2D8] = kbd->f2D9;
                    if (kbd->f2D9 == 26) {
                        kbd->f2D8 = 1;
                        func_80053c4c('Y');
                        goto submit;
                    } else if (kbd->f2D9 == 15) {
                        kbd->f2D8 = 1;
                        func_80053c4c('N');
                        goto submit;
                    }
                    return 0;
                case 1:
                    kbd->buf[kbd->f2D8] = kbd->f2D9;
                    if (kbd->f2D9 == 2) {
                        kbd->f2D8 = 1;
                        func_80053c4c('A');
                        goto submit;
                    } else if (kbd->f2D9 == 3) {
                        kbd->f2D8 = 1;
                        func_80053c4c('B');
                        goto submit;
                    } else if (kbd->f2D9 == 4) {
                        kbd->f2D8 = 1;
                        func_80053c4c('C');
                        goto submit;
                    } else if (kbd->f2D9 == 5) {
                        kbd->f2D8 = 1;
                        func_80053c4c('D');
                        goto submit;
                    }
                    return 0;
                case 2:
                    kbd->f2D8 = 1;
                    goto submit;
                default:
                    return 0;
            }
        } else {
            switch (kbd->f2D9) {
                case 28:
                submit:
                    func_800539a0(0, &D_800b8c00, &sp10);
                    {
                        u32 i;
                        for (i = 0; i < kbd->f2D8; i++) {
                            kbd->buf[i] = func_80053994(kbd->buf[i]);
                        }
                        kbd->buf[i] = 0;
                        kbd->f2D8 = 0;
                    }
                    return 1;
                case 29:
                    if (kbd->f2D8 != 0) {
                        kbd->f0--;
                        kbd->f2D8--;
                        func_80053c4c(' ');
                    }
                    break;
                default:
                    if (kbd->f2D8 < arg0) {
                        if (arg1 != 0) {
                            func_80053c4c('*');
                        } else {
                            func_80053c4c(func_80053994(kbd->f2D9));
                        }
                        kbd->buf[kbd->f2D8] = kbd->f2D9;
                        kbd->f0++;
                        kbd->f2D8++;
                    }
                    break;
            }
        }
    }
    return 0;
}
