typedef unsigned char u8;
typedef int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif
typedef struct {
    s32 f0;
    u8 pad4[4];
    u8 f8[0x5C];
    s32 f64;
    u8 pad68[0xC4];
    s32 *f12C;
} Arg88e34;
extern void func_80042454(s32, void *);
extern void func_800424ec(s32, void *, s32);
extern void func_80089a98(void *);
extern void func_80089b7c(void *);
void func_80088e34(s32 arg0, Arg88e34 *arg1, s32 arg2, s32 arg3) {
    s32 sp10[12];
    s32 *p = arg1->f12C;
    s32 f64 = arg1->f64;
    void *f8 = arg1->f8;
    if (p != NULL) {
        if (!(*p & 1)) {
            if (*p & 0x20) {
                arg1->f0 = 0x20;
                return;
            }
        }
    }
    if (!(arg2 & 0x40)) {
        func_800424ec(f64, f8, arg3);
    }
    func_80042454(arg3, sp10);
    if (arg2 & 8) {
        func_80089a98(arg1);
        return;
    }
    if (arg2 & 0x10) {
        func_80089b7c(arg1);
    }
}
