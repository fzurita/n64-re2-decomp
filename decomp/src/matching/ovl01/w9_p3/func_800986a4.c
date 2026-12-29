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
    u8 pad0[0xA];
    s16 fA;
    void *fC;
    u8 pad10[4];
} S_14;

typedef struct {
    u8 u;
    u8 v;
    u8 w;
    u8 h;
} S_uvwh;

extern void func_80047854(void *, s32, s32, s32, s32);
extern void func_8004786c(void *, s32, s32, s32);
extern void func_800478ac(void *, u16, u16);
extern void func_800479bc(void *, u16, u16);
extern void func_80047b04(void *, s32);
extern u8 *D_800c52dc;
extern s32 D_8012f530;
extern s32 D_8012fa38;
extern s16 D_8012fe54;
extern s16 D_8012fe56;
extern u16 D_8012fe58;
extern u16 D_8012fe5a;
extern u8 D_8012fe64;
extern S_uvwh D_80131458[8];

void func_800986a4(s32 arg0) {
    S_14 *p1;
    S_14 *p2;
    s32 i;
    s32 j;

    p1 = (S_14 *)(D_800c52dc + 0x3FB00);
    p2 = (S_14 *)(D_800c52dc + 0x3F800);
    i = 2;
    j = 2;
    do {
        j--;
        func_80047b04(p1, 0);
        func_8004786c(p1, 0x80, 0x80, 0x80);
        func_800478ac(p1, 0, 0);
        func_800479bc(p1, 0x70, 0x48);
        p1->fA = 0;
        p1->fC = &D_8012fa38;
        p1++;
    } while (j != 0);
    if (arg0 != 0) {
        do {
            func_80047b04(p2, 1);
            func_80047854(p2, 0, 0, 0x70, 0x48);
            func_8004786c(p2, 0x80, 0x80, 0x80);
            p2->fA = 0;
            p2->fC = &D_8012fa38;
            p2++;
        } while (--i != 0);
        i = 8;
        do {
            i--;
            j = 2;
            do {
                func_80047b04(p1, 0);
                func_8004786c(p1, 0x80, 0x80, 0x80);
                func_800478ac(p1, D_80131458[i].u, D_80131458[i].v);
                func_800479bc(p1, D_80131458[i].w, D_80131458[i].h);
                p1->fC = &D_8012f530;
                p1->fA = 0;
                p1++;
            } while (--j != 0);
        } while (i != 0);
        D_8012fe54 = 0x10;
        D_8012fe56 = 0xA;
        D_8012fe58 = 0x70;
        D_8012fe5a = 0x48;
        D_8012fe64 = 0;
    }
}
