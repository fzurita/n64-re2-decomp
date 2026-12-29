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
    u8 pad0[0x215F8];
    s16 f215F8;
} S_800c76b0;

typedef struct {
    u8 pad0[0x25C];
    u16 f25C;
    u8 pad25E[0x17FE];
    u32 f1A5C;
} S_800df6b0;

typedef struct {
    u8 pad0[0x96];
    s16 f96;
} S_800e9174;

extern void func_80004b5c(void);
extern s32 func_80025b0c(void);
extern void func_8004cd88(s32);
extern void func_8006c070(s32);
extern void func_800762b0(void);
extern void func_80077430(s32, s32);
extern void func_8009c660(void);
extern void func_8009ced8(void);
extern void func_8009e584(void);
extern S_800c76b0 D_800c76b0;
extern S_800df6b0 D_800df6b0;
extern S_800e9174 D_800e9174;
extern void (*D_801321d0[])(void);
extern void (*D_801321e0[])(void);
extern u8 D_80132728;
extern u8 D_80132729;
extern u8 D_8013272a;
extern u8 D_8013272b;
extern u8 D_8013272c;
extern u16 D_8013272e;
extern u16 D_8013273a;
extern u16 D_8013273c;
extern u16 D_8013273e;
extern u32 D_80132744;
extern s32 D_8013a440;

void func_8009c370(void) {
    u16 saved = D_800c76b0.f215F8;
    s32 *pa = &D_8013a440;

    *pa = func_80025b0c();
    D_800c76b0.f215F8 = -1;
    func_800762b0();
    D_800c76b0.f215F8 = saved;
    func_8009c660();
    func_8006c070(1);
    while (1) {
        if (D_80132744 >= 401U && D_80132729 != 0 && (D_800df6b0.f25C & 0x20)) {
            if (D_8013272c == 0) {
                D_8013272c = 1;
                if (D_800df6b0.f1A5C & 0x20) {
                    func_80004b5c();
                }
                func_80077430(90, 24);
                D_80132728 = 8;
                D_800e9174.f96 = 1;
                D_8013272b = 0;
                D_80132728 = 0;
                func_8009ced8();
                D_8013272b = 3;
                D_80132728 = 0;
                func_8009ced8();
                D_8013273a = 0;
                D_8013273e = D_8013273c;
                switch (D_8013273c) {
                case 0:
                case 1:
                    D_8013272e = 6;
                    break;
                case 2:
                    D_8013272e = 7;
                    break;
                case 3:
                    D_8013272e = 10;
                    break;
                }
                D_8013273c = 4;
            }
            { u8 t2c = D_8013272c; if (t2c == 2) {
                u16 four = (u16)(4 + (((u32)t2c << 1) & 1U));
                D_8013273e = four;
                D_8013273c = four;
                D_8013272c = 3;
                D_8013272a = 3;
            } }
        }
        D_801321d0[D_8013272a]();
        D_801321e0[D_8013273c]();
        func_8009e584();
        D_80132744++;
        if (D_80132744 == 0xFFFFFFFFU) {
            D_80132744 = 401;
        }
        func_8004cd88(1);
    }
}
