typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 pad00[0x38];
    u8 f38[0x178 - 0x38];
} Part178;

typedef struct {
    u8 pad00[0x14];
    u8 f14[0x234 - 0x14];
    Part178 *f234;
} Work;

typedef struct {
    u8 pad00[0x19D38];
    Work *f19D38[18];
} GState;

typedef struct {
    u8 data[0x368];
} Entry368;

extern GState D_800c76b0;
extern Entry368 D_800e193c[];
extern u8 D_800e9028[];

void *func_800717a0(s8 arg0, s8 arg1) {
    Work *w;

    if ((arg0 & 0x80) == 0) {
        switch (arg0) {
        case 0:
            return D_800e9028;
        case 1:
            return D_800c76b0.f19D38[0]->f14;
        case 2:
            return D_800c76b0.f19D38[1]->f14;
        case 3:
            return D_800c76b0.f19D38[arg1 + 2]->f14;
        case 4:
            return &D_800e193c[arg1];
        }
    } else {
        switch ((arg0 & 0x60) >> 5) {
        case 0:
            w = D_800c76b0.f19D38[0];
            break;
        case 1:
            w = D_800c76b0.f19D38[1];
            break;
        case 2:
            w = D_800c76b0.f19D38[arg1 + 2];
            break;
        }
        return w->f234[arg0 & 0x1F].f38;
    }
}
