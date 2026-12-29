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
    s16 f00;
    s16 f02;
    s16 f04;
    s16 f06;
    u8 f08;
    u8 f09;
    u8 f0A;
    u8 f0B;
} DoorData;

typedef struct {
    u8 pad0[0x184A8];
    DoorData *f184A8;
    u8 pad184AC[0x1590];
    u32 f19A3C;
    u8 pad19A40[0x1C];
    u32 f19A5C;
    u8 pad19A60[0x48];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
    s16 f19AB4;
    s16 f19AB6;
    s16 f19AB8;
    u8 pad19ABA[0x2C];
    s16 f19AE6;
    u8 pad19AE8[0x13A];
    u8 f19C22;
    u8 pad19C23[0x11];
    s16 f19C34;
    s16 f19C36;
    u8 pad19C38[0xA6];
    s16 f19CDE;
    u8 pad19CE0[0x7918];
    s16 f215F8;
    u16 f215FA;
    s16 f215FC;
    u16 f215FE;
} GlobalC76B0;

extern void func_80027148(s32);
extern void func_800274e4(s32, s32);
extern void func_800337c4(void);
extern void func_8004cd54(s32, void *);
extern void func_8004cd88(s32);
extern void func_80052df4(void);
extern void func_800551e0(void);
extern void func_800635b0(void);
extern void func_80064ff0(void);
extern void func_80076a08(void);
extern void func_80083afc(s32);
extern void func_80083c14(s32);
extern u8 D_8009b250[];
extern GlobalC76B0 D_800c76b0;
extern u8 D_800e9183;
extern s16 D_8011a378;
extern s32 D_801314c8;

void func_8009ad3c(void) {
    DoorData *d;
    s32 prev_room;

    func_80052df4();
    while (D_800c76b0.f19A3C & 0x10000) {
        func_8004cd88(1);
    }
    if (D_801314c8 != 0) {
        D_8011a378 = 0;
        func_8004cd54(1, D_8009b250);
    }
    func_8004cd88(1);
    d = D_800c76b0.f184A8;
    D_800c76b0.f19AA8 = D_800c76b0.f19C34 = D_800c76b0.f19AB4 = d->f00;
    D_800c76b0.f19AAC = D_800c76b0.f19AB6 = d->f02;
    D_800c76b0.f19AB0 = D_800c76b0.f19C36 = D_800c76b0.f19AB8 = d->f04;
    D_800c76b0.f19AE6 = d->f06;
    D_800c76b0.f19C22 = d->f0B;
    D_800c76b0.f19CDE = -(D_800c76b0.f19C22 * 1800);
    func_80027148(d->f0A);
    prev_room = D_800c76b0.f215F8;
    D_800c76b0.f215FE = ((prev_room + 1) << 8) + D_800c76b0.f215FA;
    D_800c76b0.f215FA = D_800c76b0.f184A8->f09;
    if (prev_room != D_800c76b0.f184A8->f08) {
        D_800c76b0.f215F8 = D_800c76b0.f184A8->f08;
        func_80064ff0();
    }
    func_80076a08();
    func_800337c4();
    func_800635b0();
    while (D_800c76b0.f19A3C & 0x2000000) {
        func_8004cd88(1);
    }
    func_80083c14(D_800c76b0.f215FC);
    func_800551e0();
    func_800274e4(0, 0);
    func_80083afc(1);
    D_800e9183 = 1;
    func_8004cd88(1);
    if (D_800c76b0.f19A5C & 0x400000) {
        D_800c76b0.f19A5C &= ~0x400000;
    }
}
