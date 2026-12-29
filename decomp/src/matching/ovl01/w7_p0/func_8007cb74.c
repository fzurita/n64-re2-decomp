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
    u32 f0;
    s32 f4;
    u8 pad8[0x1A2];
    u16 f1AA;
    u8 pad1AC[0x44];
    u16 f1F0;
    s16 f1F2;
    u8 pad1F4[0x5C];
    void *f250;
    u8 pad254[0x72];
    u8 f2C6;
} Obj_7cb74;
extern Obj_7cb74 *D_8011b54c;
extern u16 D_8011b560;
void func_8007cb74(Obj_7cb74 *arg0) {
    Obj_7cb74 *p = D_8011b54c;
    u16 dist = D_8011b560;
    if (arg0->f2C6 != 0) {
        return;
    }
    if (p == NULL) {
        return;
    }
    if (p->f1F2 >= 0 && !(p->f1AA & 0x2000) && dist < 2500) {
        arg0->f4 = 0x01050000;
        arg0->f250 = p;
        arg0->f1F0 = (arg0->f1F0 & 0x1FFF) | 0x4000;
        return;
    }
    if (p->f1F2 >= 0 && (p->f1AA & 1) && (p->f0 & 0x04000000)) {
        arg0->f4 = 0x01050000;
        arg0->f250 = p;
        arg0->f1F0 = (arg0->f1F0 & 0x1FFF) | 0x2000;
    }
}
