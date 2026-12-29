typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 pad0[0x4C];
    s32 f4C;
    u8 pad50[0x128];
} Part178;

typedef struct {
    u32 flags;          /* 0x000 */
    u8 pad04[0x24];
    s32 x;              /* 0x028 */
    s32 y;              /* 0x02C */
    s32 z;              /* 0x030 */
    u8 pad34[0x176];
    u16 f1AA;           /* 0x1AA */
    u8 pad1AC[0x46];
    s16 f1F2;           /* 0x1F2 */
    u8 pad1F4[0x40];
    Part178 *f234;      /* 0x234 */
    u8 pad238[0x25];
    u8 f25D;            /* 0x25D */
    u8 pad25E[0x32];
    u32 f290;           /* 0x290 */
    s16 f294;           /* 0x294 */
} Obj807cc;

typedef struct {
    u8 pad0[0x1828C];
    Obj807cc **f1828C;
    u8 pad18290[0x17E6];
    u8 f19A76;
} GlobalC76B0;

extern u16 func_80032d14(s16, s16, s16, s16);
extern u32 func_80040bb4(s32);
extern s32 func_8006ab40(s32 *, s32 *, s32, s32);
extern void func_80082200(void *, s32, s32);

extern GlobalC76B0 D_800c76b0;
extern Obj807cc *D_800e13f0[];
extern Obj807cc *D_8011b54c[3];
extern u16 D_8011b558[3];
extern u16 D_8011b560[3];

void func_800807cc(Obj807cc *arg0) {
    Obj807cc *best[3];
    Obj807cc **pp;
    Obj807cc *obj;
    GlobalC76B0 *g = &D_800c76b0;
    u32 d0 = 0x7FFFFFFF;
    u32 d1 = 0x7FFFFFFF;
    u32 d2 = 0x7FFFFFFF;
    s32 dx;
    s32 dz;
    u32 dist;

    func_80082200(best, 0, sizeof(best));
    D_8011b54c[0] = 0;
    D_8011b54c[1] = 0;
    D_8011b54c[2] = 0;

    if (g->f19A76 == 0) {
        return;
    }

    pp = D_800e13f0;
    do {
        obj = *pp;
        if (!(obj->flags & 1)) {
            pp++;
            continue;
        }
        if (obj->f1AA & 0xC000) { pp++; continue; }
        {
            dx = obj->x - arg0->x;
            dz = obj->z - arg0->z;
            dist = func_80040bb4(dx * dx + dz * dz);
            obj->f290 = dist;
            if (func_8006ab40(&arg0->f234[arg0->f25D].f4C, &obj->f234[obj->f25D].f4C, 0x2080, 1) == 0 && obj->f1F2 >= 0) {
                if (dist < d0) {
                    d2 = d1;
                    d1 = d0;
                    pp++;
                    best[2] = best[1];
                    best[1] = best[0];
                    d0 = dist;
                    best[0] = obj;
                    continue;
                }
                if (dist < d1) {
                    d2 = d1;
                    pp++;
                    best[2] = best[1];
                    d1 = dist;
                    best[1] = obj;
                    continue;
                }
                if (dist < d2) {
                    pp++;
                    best[2] = obj;
                    d2 = dist;
                    continue;
                }
            }
        }
        pp++;
    } while (pp != g->f1828C);

    D_8011b560[0] = d0;
    D_8011b560[1] = d1;
    D_8011b560[2] = d2;
    D_8011b54c[0] = best[0];
    D_8011b54c[1] = best[1];
    D_8011b54c[2] = best[2];

    if (best[0] != 0) {
        D_8011b558[0] = func_80032d14(arg0->x, arg0->z, best[0]->x, best[0]->z);
        best[0]->f290 |= 0x40000000;
        best[0]->f294 = (D_8011b558[0] + 0x800) & 0xFFF;
    }
    if (best[1] != 0) {
        D_8011b558[1] = func_80032d14(arg0->x, arg0->z, best[1]->x, best[1]->z);
        best[1]->f290 |= 0x80000000;
        best[1]->f294 = (D_8011b558[1] + 0x800) & 0xFFF;
    }
    if (best[2] != 0) {
        D_8011b558[2] = func_80032d14(arg0->x, arg0->z, best[2]->x, best[2]->z);
        best[2]->f290 |= 0xC0000000;
        best[2]->f294 = (D_8011b558[2] + 0x800) & 0xFFF;
    }
}
