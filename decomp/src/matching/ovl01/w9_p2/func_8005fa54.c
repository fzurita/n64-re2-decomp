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

extern void func_800424ec(void *, void *, void *);

typedef struct {
    u32 f0;
    u8 pad4[4];
    s16 m[3][3];
    u8 pad1A[0x1E];
    u8 f38[0x2C];
    void *f64;
    u8 pad68[0xAE];
    u16 f116;
    u8 pad118[0x14];
    void *f12C;
    u8 f130;
    u8 pad131[0x47];
    u32 f178;
    u8 pad17C[0x174];
} Elem_2F0;

typedef struct {
    u8 pad0[0x1028];
    u8 f1028[0x38];
    u8 f1060[0xE4];
    s16 f1144;
    u8 pad1146[0xC1A];
    Elem_2F0 arr[6];
} Sub_5fa54;

typedef struct {
    u8 pad0[0x66];
    u16 f66;
    u8 pad68[0x1CC];
    Sub_5fa54 *f234;
} Arg_5fa54;

extern s16 D_800e9048[3][3];

s32 func_8005fa54(Arg_5fa54 *arg0) {
    Elem_2F0 *p = arg0->f234->arr;
    s32 k = 6;
    u8 *tmp;

    do {
        s16 *drow;
        s32 i;
        s16 *srow;

        p->f130 = 0xFF;
        p->f0 = 0;
        p->f178 = 0;
        drow = &p->m[0][0];
        i = 2;
        srow = &D_800e9048[0][0];
        do {
            s16 *d = drow;
            s32 j = 2;
            s16 *s = srow;
            do {
                *d++ = *s++;
                j--;
            } while (j != -1);
            drow += 3;
            srow += 3;
            i--;
        } while (i != -1);
        func_800424ec(p->f64, p->m, p->f38);
        p->f116 = arg0->f66;
        tmp = (u8 *)arg0->f234;
        p->f64 = tmp + 0x1060;
        tmp += 0x1028;
        p->f12C = tmp;
        p++;
        k--;
    } while (k != 0);
    tmp = (u8 *)arg0->f234;
    ((Sub_5fa54 *)tmp)->f1144 = 0;
    return 0;
}
