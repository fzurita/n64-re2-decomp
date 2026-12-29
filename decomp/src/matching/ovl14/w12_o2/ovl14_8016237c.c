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
    s16 val;
    s16 pad;
} Val4;

typedef struct {
    s32 f00;
    u8 pad04[0x11C];
    Val4 *f120;
    u8 pad124[0x54];
} Part;

typedef struct {
    u8 pad00[0x234];
    Part *f234;
    u8 pad238[0x7E];
    u8 f2B6;
    u8 pad2B7[0x25];
    u8 f2DC;
} Work;

extern void func_80066288(Work *, Part *);
extern s32 ovl14_D_80168d60;

s32 ovl14_8016237c(Work *arg0) {
    Part *p = &arg0->f234[22];

    switch (arg0->f2B6) {
    case 0:
        break;
    case 1:
        arg0->f2DC = 0;
        arg0->f2B6++;
    case 2:
        if (++arg0->f2DC == 0x11) {
            arg0->f2B6++;
        }
        break;
    case 3:
        p->f00 = 1;
        p->f120[3].val += 0x800;
        func_80066288(arg0, p);
        if (p->f120[3].val >= 0x1000) {
            arg0->f2B6++;
        }
        break;
    case 4:
        p->f120[4].val += 0x400;
        func_80066288(arg0, p);
        if (p->f120[4].val >= 0x1000) {
            arg0->f2DC = 4;
            arg0->f2B6++;
        }
        break;
    case 5:
        p->f120[arg0->f2DC + 1].val += 0x1000;
        func_80066288(arg0, p);
        if (p->f120[arg0->f2DC + 1].val >= 0x1000) {
            if (++arg0->f2DC == 0xB) {
                arg0->f2B6++;
                p->f120[3].val = 0;
                p->f120[4].val = 0;
                p->f120[5].val = 0;
                p->f120[6].val = 0;
                p->f120[7].val = 0;
                p->f120[8].val = 0;
                p->f120[9].val = 0;
                p->f120[10].val = 0;
            }
        }
        break;
    case 6:
        p->f120[11].val -= 0x1000;
        func_80066288(arg0, p);
        if (p->f120[11].val <= 0) {
            arg0->f2B6 = 0;
            ovl14_D_80168d60 = 0;
            p->f00 = 0;
        }
        break;
    }
    return 0;
}
