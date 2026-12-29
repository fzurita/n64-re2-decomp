typedef unsigned short u16;
typedef int s32;

extern s32 D_800c76b0;
extern s32 D_80160870[];

void func_8003994c(u16 *arg0, u16 *arg1, s32 arg2) {
    u16 v;

    if (D_800c76b0 == D_80160870[0]) {
        while (arg2 != 0) {
            arg1--;
            arg0--;
            v = *arg1;
            arg2--;
            *arg0 = (v >> 10) | ((v << 10) & ~0x7FF) | (v & 0x7C1);
        }
    } else if (D_800c76b0 == D_80160870[1]) {
        while (arg2 != 0) {
            arg1--;
            arg0--;
            v = *arg1;
            arg2--;
            *arg0 = (v >> 5) | ((v << 5) & 0x7C0) | (v & 0x3F);
        }
    } else {
        while (arg2 != 0) {
            arg1--;
            arg0--;
            arg2--;
            *arg0 = *arg1;
        }
    }
}
