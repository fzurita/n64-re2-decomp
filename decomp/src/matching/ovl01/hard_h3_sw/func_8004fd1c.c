typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} AnimCtrl;

void func_8004fd1c(AnimCtrl *arg0, s16 *arg1, s32 arg2) {
    switch (arg2) {
    case 0:
        *arg1 = arg0->f3 << 4;
        break;
    case 1:
        *arg1 = (arg0->f1 / arg0->f2) << 4;
        if (arg0->f1 != arg0->f3 * arg0->f2 - 1) {
            arg0->f1++;
        }
        break;
    case 2:
        *arg1 = (arg0->f1 / arg0->f2) << 4;
        arg0->f1++;
        if (arg0->f1 == arg0->f3 * arg0->f2) {
            arg0->f1 = 0;
        }
        break;
    case 3:
        *arg1 = (arg0->f1 / arg0->f2) << 4;
        arg0->f1++;
        if (arg0->f1 == arg0->f3 * arg0->f2) {
            arg0->f1 -= arg0->f2;
            arg0->f0 = 0x84;
        }
        break;
    case 4:
        arg0->f1--;
        *arg1 = (arg0->f1 / arg0->f2) << 4;
        if (arg0->f1 == 0) {
            arg0->f1 += arg0->f2;
            arg0->f0 = 0x83;
        }
        break;
    }
}
