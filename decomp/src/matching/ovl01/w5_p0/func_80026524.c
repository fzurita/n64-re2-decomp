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
    u8 pad0[0x18538];
    s8 f18538;
    s8 f18539;
    u8 pad1[0x1502];
    u32 f19A3C;
    u8 pad2[0x7F22];
    s8 f21962;
} S_800c76b0;

typedef struct {
    u8 pad0[0xC0];
    s32 fC0;
    s32 fC4;
    u8 padC8[2];
    s8 fCA;
} S_800e9174;

extern void func_80004a20(void);
extern void func_80026610(void);
extern void func_80027874(void);
extern void func_80042a24(void);
extern void func_8004c94c(void);
extern void func_8004ca18(void);
extern void func_8004cd54(s32, void (*)(void));
extern void func_800750b0(s32);
extern void func_80075f54(void);
extern void func_800850a4(void);
extern S_800c76b0 D_800c76b0;
extern S_800e9174 D_800e9174;
extern u8 D_80119e73;
extern u8 D_80119e74;

void func_80026524(void) {
    S_800e9174 *e = &D_800e9174;
    S_800c76b0 *g = &D_800c76b0;
    u32 tmp_flags;

    func_80042a24();
    func_8004ca18();
    func_80004a20();
    tmp_flags = g->f19A3C | 0x40;
    g->f21962 = 0;
    g->f19A3C = tmp_flags;
    func_80027874();
    g->f18538 = 0;
    D_80119e73 = 100;
    D_80119e74 = 100;
    g->f18539 = 0;
    e->fCA = 0;
    e->fC0 = 0;
    e->fC4 = 0x014000F0;
    func_800750b0(1);
    func_80075f54();
    func_8004c94c();
    func_800850a4();
    func_8004cd54(0, func_80026610);
}
