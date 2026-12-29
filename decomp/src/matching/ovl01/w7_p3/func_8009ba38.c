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
    u8 pad4[0x10];
    u8 f14[0x30];
    u8 f44[0x20];
    u8 f64[0xC];
    s32 f70;
    u8 pad74[4];
    u8 f78[0x68];
    u8 fE0[0x108];
} Obj1E8;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} S_80124830;

extern void func_8000d3d0(char *, void *, s32, s32, s32, s32, s32, s32);
extern void func_80040e58(void *, void *);
extern void func_800411b8(void *, void *);
extern void func_800424ec(s32, void *, void *);
extern void func_8004a7a0(s32, s32, s32, s32, char *);
extern void func_800855d8(void *);
extern s32 D_800ba42c;
extern s32 D_800c4eac;
extern u8 D_8011253c[5];
extern s32 D_8012483c;
extern s32 D_8012bafc;
extern s32 D_801320f8;
extern s32 D_801320fc;
extern s32 D_80132114;
extern Obj1E8 *D_80132118;

void func_8009ba38(void) {
    s32 pad[10];
    char buf[152];
    Obj1E8 *p;
    s32 diff;
    s32 i;
    s32 six;

    p = D_80132118;
    diff = D_801320fc - D_801320f8;
    if (D_80132114 < diff) {
        D_80132114 = diff;
    }
    if (D_800c4eac != 0) {
        func_8000d3d0(buf, &D_800ba42c, D_8012bafc, D_8011253c[0], D_8011253c[1], D_8011253c[2], D_8011253c[3], D_8011253c[4]);
        func_8004a7a0(0x32, 0x23, 0, 0, buf);
    }
    six = 6; D_8012483c = six;
    i = 0;
    do {
        if (p->f0 != 0) {
            func_80040e58(p->f64, p->f14);
            func_800424ec(p->f70, p->f14, p->f44);
            func_800411b8(p->f44, p->fE0);
            func_800855d8(p->f78);
        }
        i++;
        p++;
    } while (i < 10);
}
