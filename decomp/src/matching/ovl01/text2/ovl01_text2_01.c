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
    s32 f0;
    s32 f4;
    s32 f8;
} DmaReq;

extern void func_8000cb60(void *, s32, s32);
extern s32 func_80135cb0(s32, s32);
extern u16 D_80143fcc;
extern s32 D_80143fd0;
extern s32 D_80143fdc;
extern DmaReq *D_80143fec;
extern volatile u8 D_8015afc0;
extern DmaReq D_8015afd0[4];
extern u8 D_8015b000;
extern s32 D_8015b010;

void func_800b4540(void) {
    u8 i;

    if (D_8015b000 != 0) {
        func_8000cb60(&D_8015b010, 0, 0);
    }
    if (D_8015afc0 != 0) {
        for (i = 0; i < D_8015afc0; i++) {
            D_80143fd0 += 0xC;
            D_80143fdc = func_80135cb0(D_80143fdc, D_80143fd0);
            D_80143fec[D_80143fcc].f4 = D_8015afd0[i].f4;
            D_80143fec[D_80143fcc].f0 = D_8015afd0[i].f8;
            D_80143fec[D_80143fcc++].f8 = D_8015afd0[i].f0;
        }
        D_8015afc0 = 0;
        D_8015b000 = 1;
    } else {
        D_8015b000 = 0;
    }
}
