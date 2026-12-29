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
    u8 pad[0x10];
    s16 f10;
    s16 f12;
    u8 pad2[0x18];
} Entry2C;

extern s32 func_800274e4(s32, s32);
extern s32 func_800274f8(s32, s32, s32, s32);
extern s32 func_8002767c(s32);
extern s32 func_8009e8d4(s32, s32);
extern Entry2C D_800e9174[];
extern u8 D_80132728;
extern u8 D_8013272a;
extern u8 D_8013272b;
extern s32 D_80132740;

void func_8009ced8(void) {
    u8 flags;
    Entry2C *base;
    Entry2C *e;

    base = D_800e9174;
    e = &base[D_8013272b];
    if ((e->f10 != 0x7FFF) && ((u16) e->f10 != 0x8000) && (e->f12 != 0x100)) {
        if (D_80132728 & 2) {
            if (func_8002767c(D_8013272b) != 0) {
                flags = D_80132728;
                D_80132728 = flags & 0xFD;
                if (flags & 4) {
                    D_8013272a = 3;
                    D_80132740 = 0;
                    func_8009e8d4(0, 1);
                } else {
                    if (flags & 8) {
                        D_8013272a = 1;
                    } else {
                        D_8013272a = 0;
                    }
                    D_80132728 &= 0xF7;
                }
                func_800274e4(5, 0);
            }
        } else {
            if ((((u32)e) << 1) & 1U) {
                D_8013272b = 0;
            }
            func_800274f8(D_8013272b | 0x200, 0x100, 7, 1);
            D_8013272a = 2;
            D_80132728 |= 2;
        }
    }
}
