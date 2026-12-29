typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;

typedef struct Obj7c5b4 {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x26];
    s16 f2E;
    u8 pad30[0x17A];
    u16 f1AA;
    u8 pad1AC[0x44];
    u16 f1F0;
    s16 f1F2;
    u8 pad1F4[0x5C];
    struct Obj7c5b4 *f250;
} Obj7c5b4;

extern Obj7c5b4 *D_8011b54c;
extern Obj7c5b4 *D_8011b550;
extern u16 D_8011b562;

void func_8007c5b4(Obj7c5b4 *arg0) {
    Obj7c5b4 *p;
    s16 dy;
    u16 dist;

    p = D_8011b54c;
    if (p != (void *)0) {
        dy = p->f2E - arg0->f2E;
        if (p->f1F2 >= 0 && !(p->f1AA & 0x2000) && dy > -5000 && dy < 2000) {
            arg0->f4 = 0x01050000;
            arg0->f250 = p;
            arg0->f1F0 = (arg0->f1F0 & 0x1FFF) | 0x4000;
            dy = p->f2E - arg0->f2E;
            if (dy < -2000 && dy > -5000) {
                arg0->f1F0 = (arg0->f1F0 & 0x1FFF) | 0x8000;
            }
            if (dy > -500 && dy < 2000) {
                arg0->f1F0 = (arg0->f1F0 & 0x1FFF) | 0x2000;
            }
            return;
        }
    }
    p = D_8011b550;
    dist = D_8011b562;
    if (p != (void *)0) {
        dy = p->f2E - arg0->f2E;
        if (p->f1F2 >= 0 && !(p->f1AA & 0x2000) && dist < 2000 && dy > -5000 && dy < 2000) {
            arg0->f4 = 0x01050000;
            arg0->f250 = p;
            arg0->f1F0 = (arg0->f1F0 & 0x1FFF) | 0x4000;
            if (dy < -2000 && dy > -5000) {
                arg0->f1F0 = (arg0->f1F0 & 0x1FFF) | 0x8000;
            }
            if (dy > -500 && dy < 2000) {
                arg0->f1F0 = (arg0->f1F0 & 0x1FFF) | 0x2000;
            }
        }
    }
}
