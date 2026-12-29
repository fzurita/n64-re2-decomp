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
    u8 pad[0x19A3C];
    s32 f19A3C;
} S_c76b0;

typedef struct {
    u8 pad[0xCD];
    u8 fCD;
} S_e9174;

extern s32 func_8004cd88();
extern s32 func_80075c9c();
extern s32 func_8007608c();
extern s32 func_8009f320();
extern s32 ovl03_8015b234();
extern s32 ovl03_8015b26c();
extern S_c76b0 D_800c76b0;
extern S_e9174 D_800e9174;
extern u8 D_800e923f;
extern u8 D_800e9243;
extern u8 ovl03_D_80160c1c;

void ovl03_8015b0c8(void) {
    func_80075c9c();
    func_8007608c(0x11, 0);
    D_800e9174.fCD = 2;
    func_8004cd88(1);
    if (D_800c76b0.f19A3C & 2) {
        ovl03_8015b234();
        while (D_800e9174.fCD != 0) {
            func_8004cd88(1);
        }
        ovl03_8015b26c();
        func_8009f320(0);
        while (D_800c76b0.f19A3C & 0x200) {
            func_8004cd88(1);
        }
        if (D_800e9243 == 2) {
            D_800c76b0.f19A3C &= ~2;
        }
    } else {
        ovl03_8015b234();
        ovl03_8015b26c();
    }
    D_800e923f = 1;
    if (D_800c76b0.f19A3C & 8) {
        ovl03_D_80160c1c = 3;
        return;
    }
    ovl03_D_80160c1c = 1;
}
