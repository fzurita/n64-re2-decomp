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
    u8 pad0[8];
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} S_tile;

typedef struct {
    u8 pad0[0xC];
    S_tile sub[2];
} S_entry;

typedef struct {
    u8 pad0[0x10];
    S_entry arr[4];
    u8 padC0[0xD];
    u8 fCD;
} S_800e9174;

typedef struct {
    u8 pad0[0x19A3C];
    u32 f_19a3c;
} S_800c76b0;

extern void func_800274e4(s32, s32);
extern void func_80027a80(void);
extern void func_80031ab0(void);
extern void func_80042a24(void);
extern void func_8004789c(void *, s32, s32, s32);
extern void func_800479c8(void *, void *, s32, s32);
extern void func_8004cd08(s32);
extern void func_8004cd54(s32, void *);
extern void func_8004cd88(s32);
extern void func_800759d8(void);
extern void func_800823e0(s32, s32, s32, s32);
extern u8 *D_800c52dc;
extern S_800c76b0 D_800c76b0;
extern S_800e9174 D_800e9174;
extern s32 D_8010b2bc;

void func_80026610(void) {
    S_800e9174 *p = &D_800e9174;
    s32 i;
    s32 j;

    func_800759d8();
    func_80042a24();
    func_800823e0(0, 0, 0x400, 0x200);
    func_800274e4(2, 1);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 2; j++) {
            S_entry *e = &p->arr[i];
            p->arr[i].sub[j].x = 0;
            p->arr[i].sub[j].y = 0;
            p->arr[i].sub[j].w = 320;
            p->arr[i].sub[j].h = 240;
            func_8004789c(&e->sub[j], 0, 0, 0);
        }
    }
    func_80031ab0();
    func_8004cd88(1);
    func_800479c8(D_800c52dc + 0xF400, &D_8010b2bc, 5331, 0);
    D_800e9174.fCD = 0;
    func_8004cd54(1, func_80027a80);
    while (D_800e9174.fCD == 0) {
        func_8004cd88(1);
    }
    D_800c76b0.f_19a3c |= 2;
    func_8004cd08(1);
}
