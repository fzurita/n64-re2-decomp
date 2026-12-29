typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 pad0[0x11];
    s8 f11;
    u8 f12;
} S_8012bf98;

extern void func_8004cdd4(void *);
extern S_8012bf98 D_8012bf98;

void func_80090530(void) {
    S_8012bf98 *p = &D_8012bf98;
    if (p->f11 == 3) {
        s8 r = (s8)p->f12 % 2;
        if (((u32)p << 1) & 1U) {
            p->f11 = r;
        }
    }
    func_8004cdd4(p);
}
