typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef struct {
    u8 pad0[0x1AA];
    union { u16 h; struct { u8 hi; u8 lo; } b; } f1AA;
    u8 pad1AC[0x10C];
    u16 f2B8;
} Arg7bc9c;
extern void func_800807cc(void);
extern u32 func_80080af4(void *, s32);
extern void (*D_8011af48[])(void *, s32, s32);
extern u8 D_8011af74[];
extern u8 D_8011af7f;
void func_8007bc9c(Arg7bc9c *arg0, s32 arg1, s32 arg2) {
    u8 prev;
    func_800807cc();
    if (D_8011af7f == 0) {
        prev = arg0->f1AA.b.lo & 0xF;
        arg0->f1AA.h &= 0xFF00;
        arg0->f1AA.h |= func_80080af4(arg0, 0xBB8);
        arg0->f2B8 &= 0x7FFF;
        if (prev != (arg0->f1AA.h & 0xF)) {
            arg0->f2B8 &= 0x7FFC;
            arg0->f2B8 = (arg0->f2B8 | D_8011af74[arg0->f1AA.h & 0xF]) | 0x8000;
        }
        D_8011af7f = 0xF;
    } else {
        D_8011af7f--;
    }
    D_8011af48[arg0->f1AA.h & 0xF](arg0, arg1, arg2);
}
