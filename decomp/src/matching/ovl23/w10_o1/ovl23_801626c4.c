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
    u8 pad0[0xC];
    s16 fC;
} Sub120;

typedef struct {
    u8 pad0[0x120];
    Sub120 *f120;
    u8 pad124[0x54];
} Part;

typedef struct {
    u8 pad0[0x234];
    Part *f234;
    u8 pad238[0x82];
    s8 f2BA;
} Work;

extern void func_80066288(void *, void *);
extern u32 ovl23_D_80166650;

void ovl23_801626c4(Work *arg0) {
    Part *part = &arg0->f234[5];

    switch (arg0->f2BA) {
    case 0:
        ovl23_D_80166650 = 0;
        arg0->f2BA++;
    case 1:
        part->f120->fC = (ovl23_D_80166650 * (ovl23_D_80166650 << 11)) / 100U;
        func_80066288(arg0, part);
        if (++ovl23_D_80166650 == 10) {
            arg0->f2BA++;
        }
        break;
    case 2:
        if (--ovl23_D_80166650 == 0) {
            arg0->f2BA++;
        }
        part->f120->fC = 0x1000 - (ovl23_D_80166650 * (ovl23_D_80166650 << 11)) / 100U;
        func_80066288(arg0, part);
        break;
    case 3:
        part->f120->fC = 0x1000 - (ovl23_D_80166650 * (ovl23_D_80166650 << 11)) / 100U;
        func_80066288(arg0, part);
        if (++ovl23_D_80166650 == 10) {
            arg0->f2BA++;
        }
        break;
    case 4:
        if (--ovl23_D_80166650 == 0) {
            arg0->f2BA = 1;
        }
        part->f120->fC = (ovl23_D_80166650 * (ovl23_D_80166650 << 11)) / 100U;
        func_80066288(arg0, part);
        break;
    }
}
