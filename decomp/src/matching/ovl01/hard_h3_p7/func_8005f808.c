typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    s32 f00;
    u8 pad04[4];
    u16 m[3][3];
    u8 pad1A[2];
    s32 f1C;
    s32 f20;
    s32 f24;
    u8 pad28[0x10];
    u8 f38[0x2C];
    void *f64;
    u8 pad68[0xAE];
    u16 f116;
    u8 pad118[0x14];
    void *f12C;
    u8 f130;
    u8 pad131[0x47];
    s32 f178;
    u8 pad17C[0x174];
} Slot2F0;

typedef struct {
    u8 pad0[0x11C];
    s16 f11C;
} Sub1028;

typedef struct {
    u8 pad0[0x66];
    u16 f66;
    u8 pad68[0x1CC];
    u8 *f234;
} Arg5F808;

extern void func_800424ec(void *, void *, void *);
extern u16 D_800e9048[3][3];

s32 func_8005f808(Arg5F808 *arg0, s32 arg1) {
    Slot2F0 *p;
    Sub1028 *sub;
    s32 cnt;
    u16 k;

    { u8 *b0 = arg0->f234; p = (Slot2F0 *)(b0 + 0x1D60); sub = (Sub1028 *)(b0 + 0x1028); }
    cnt = 6;
    k = 0;
    do {
        if (p->f130 == 0xFF) {
            p->f130 = 0;
            p->f00 = 1;
            p->f1C = 0xC8;
            p->f178 = 1;
            p->f20 = 0x390;
            p->f24 = 0;
            if (arg1 == 1) { p->f24 = 0x64; }
            if (arg1 == 2) { p->f24 = -0x64; }
            {
                u16 *dm = &p->m[0][0];
                s32 i = 2;
                u16 *sm = &D_800e9048[0][0];
                do {
                    u16 *d = dm; s32 j = 2; u16 *s = sm;
                    do { *d++ = *s++; j--; } while (j != -1);
                    dm += 3; i--; sm += 3;
                } while (i != -1);
            }
            func_800424ec(p->f64, p->m, p->f38);
            p->f116 = arg0->f66;
            {
                u8 *tmp = arg0->f234;
                u8 *t2;
                p->f00 = 1;
                t2 = tmp + 0x1028;
                tmp += 0x1060;
                p->f64 = tmp;
                p->f12C = t2;
            }
            sub->f11C = k;
            return 1;
        }
        if (((u32)p << 1) & 1U) { p->f12C = (void *)0xFF; }
        p++;
        k++;
    } while (--cnt != 0);
    sub->f11C++;
    if (sub->f11C >= 3) { sub->f11C = 0; }
    {
        s32 i = 2;
        u16 *sm = &D_800e9048[0][0];
        s32 neg1 = -1;
        s32 one;
        u8 *tmp;
        u8 *t2;
        u16 *dm;
        p = (Slot2F0 *)(arg0->f234 + 0x1D60) + sub->f11C;
        if (((u32)p << 1) & 1U) { *(s32 *)0x200 = 0; }
        one = 1;
        p->f130 = 0;
        if (((u32)arg0 << 1) & 1U) { *(s32 *)0x204 = 0; }
        p->f00 = one;
        p->f178 = one;
        p->f116 = arg0->f66;
        dm = &p->m[0][0];
        tmp = arg0->f234;
        t2 = tmp + 0x1028;
        one = p->f00;
        one |= 0x40;
        p->f00 = one;
        tmp += 0x1060;
        p->f64 = tmp;
        p->f12C = t2;
        if (((u32)arg1 << 1) & 1U) {
            *(s32 *)0x100 = one; *(s32 *)0x104 = one; *(s32 *)0x108 = one;
            *(u8 **)0x10C = t2;
        }
        do {
            u16 *d = dm; s32 j = 2; u16 *s = sm;
            do { *d++ = *s++; j--; } while (j != neg1);
            dm += 3; i--; sm += 3;
        } while (i != neg1);
    }
    p->f1C = 0xC8;
    p->f20 = 0x390;
    p->f24 = 0;
    if (arg1 == 1) { p->f24 = 0x64; }
    if (arg1 == 2) { p->f24 = -0x64; }
    func_800424ec(p->f64, p->m, p->f38);
    return 0;
}
