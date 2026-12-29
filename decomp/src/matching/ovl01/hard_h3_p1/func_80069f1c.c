typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3i;

typedef struct {
    s16 x;
    s16 z;
    u16 w;
    u16 h;
    u16 attr;
    u16 floor;
    u32 mask;
} ScaEntry;

typedef struct {
    s16 cx;
    s16 cz;
    s32 count;
    s32 base_y;
    s32 padC;
} ScaHead;

typedef struct {
    u8 pad0[0x20];
    ScaHead *f20;
} StagePtr;

typedef struct {
    u32 f0;
    u8 pad4[0x24];
    Vec3i pos;
    u8 pad34[0xF0];
    s32 f124;
    u8 pad128[0x12];
    u16 f13A;
    u8 pad13C[0x22C];
} Obj69;

typedef struct {
    u8 pad0[0x1827C];
    StagePtr *f1827C;
    u8 pad18280[0x8CC8];
    Obj69 *f20F48;
} GlobalC76B0;

typedef struct {
    u8 pad0[0xF48];
    Obj69 *fF48;
} GlobalE76B0;

extern s32 func_8004f774(Vec3i *, Obj69 *, s32, s32);
extern void func_80050eb8(Obj69 *);
extern s32 func_800667b0(s32, s32, s16, s16);
extern s32 func_80067578(Vec3i *, s32, ScaEntry *);
extern s32 func_800679f0(Vec3i *, s32, ScaEntry *);
extern s32 func_80067e6c(Vec3i *, s32, ScaEntry *);
extern s32 func_800682dc(Vec3i *, s32, ScaEntry *);
extern s32 func_80068e4c(Vec3i *, s32, ScaEntry *);
extern s32 func_800691c0(Vec3i *, s32, ScaEntry *);
extern s32 func_80069338(Vec3i *, s32, ScaEntry *);
extern s32 func_8006956c(Vec3i *, s32, ScaEntry *);
extern s32 func_80069c60(s32, s32, s32, ScaEntry *);
extern s32 func_80069dac(Vec3i *, s32, s32, ScaEntry *);
extern s32 func_80069ebc(Vec3i *, s32, s32, ScaEntry *);

extern GlobalC76B0 D_800c76b0;
extern Obj69 D_800e18f8[];
extern GlobalE76B0 D_800e76b0;
extern s32 D_80112708;
extern s32 D_8011270c;
extern s32 D_80112710;
extern s32 D_80112714;
extern s16 D_80139e42;

s16 func_80069f1c(Vec3i *arg0, s32 arg1, s32 arg2, s32 arg3) {
    ScaEntry *end;
    s32 area;
    s32 px = arg0->x;
    s32 pz = arg0->z;
    ScaHead *head = D_800c76b0.f1827C->f20;
    ScaEntry *sca = (ScaEntry *)head;

    end = sca + head->count;
    area = func_800667b0(px, pz, head->cx, head->cz);
    px += arg1;
    pz += arg1;
    D_80112708 = head->base_y;
    D_80112714 = head->base_y;
    D_8011270c = 0;
    D_80139e42 = 0;
    D_80112710 = 0;

    if (arg0->y > 0) {
        D_8011270c = 1;
    }

    if (arg3 == 0) {
        Obj69 *obj;
        for (obj = D_800e18f8; obj != D_800c76b0.f20F48; obj++) {
                do { if ((obj->f0 & 1) && arg0 != &obj->pos) {
                    func_80050eb8(obj);
                    if (func_8004f774(arg0, obj, arg1, 0) != 0) {
                        s32 cy;
                        if ((obj->f124 - obj->f13A) < arg0->y) {
                            goto check_bot;
                        }
                        cy = obj->f124 - obj->f13A;
                        goto set_min;
check_bot:
                        if ((obj->f124 + obj->f13A) >= arg0->y) {
                            if (((u32)obj << 1) & 1U) { obj->f124 = 0; }
                            cy = obj->f124 - obj->f13A;
                            do { D_8011270c |= 1;
                            if (cy < D_80112710) {
                                D_80112710 = cy;
                            } } while (0);
                            cy = arg0->y - 1;
set_min:
                            do { if (cy < D_80139e42) {
                                D_80139e42 = cy;
                            } } while (0);
                        }
                    }
                }
                } while (0);
        }
    }

    goto next_sca;
    do {
        s32 d = arg1 * 2;
        if ((sca->floor & area) &&
            (u32)(px - sca->x) < (u32)(sca->w + d) &&
            (u32)(pz - sca->z) < (u32)(sca->h + d)) {
            u16 attr = sca->attr;
            if ((attr & arg2) && (attr & 0xF) != 0xA) {
                s32 m = sca->mask;
                s32 flr = 0;
                s32 ceil_y;

                while (!(m & 1)) {
                    m >>= 1;
                    flr -= 0x708;
                }
                ceil_y = -(((sca->floor >> 6) & 0x1F) * 0x708);
                switch (sca->attr & 0xF) {
                    case 0:
                        if (((u32)arg0 << 1) & 1U) { D_80112708 = m; }
                        goto def_y;
                    case 1:
                        if (!func_80067578(arg0, arg1, sca)) goto next_sca;
                        goto def_y;
                    case 2:
                        if (!func_800679f0(arg0, arg1, sca)) goto next_sca;
                        goto def_y;
                    case 3:
                        if (!func_80067e6c(arg0, arg1, sca)) goto next_sca;
                        goto def_y;
                    case 4:
                        if (!func_800682dc(arg0, arg1, sca)) goto next_sca;
                        goto def_y;
                    case 5:
                        if (!func_80068e4c(arg0, arg1, sca)) goto next_sca;
                        goto def_y;
                    case 6:
                        if (!func_800691c0(arg0, arg1, sca)) goto next_sca;
                        goto def_y;
                    case 7:
                        if (!func_80069338(arg0, arg1, sca)) goto next_sca;
                        goto def_y;
                    case 8:
                        if (!func_8006956c(arg0, arg1, sca)) goto next_sca;
                        goto def_y;
                    case 10:
                        goto next_sca;
                    case 11:
                        ceil_y += func_80069c60(arg0->x, arg0->z, arg1, sca);
                        goto apply_y;
                    case 12:
                        ceil_y += func_80069dac(arg0, flr, ceil_y, sca);
                        goto apply_y;
                    case 13:
                        ceil_y = func_80069ebc(arg0, flr, ceil_y, sca);
                        goto apply_y;
                    default:
def_y:
                        ceil_y -= ((sca->floor >> 11) * 0x64);
apply_y:
                        if (flr >= arg0->y) {
                            if (ceil_y < arg0->y) {
                                D_8011270c |= 1;
                                if (ceil_y < D_80112710) {
                                    D_80112710 = ceil_y;
                                }
                            } else {
                                if (ceil_y < D_80139e42) {
                                    D_80139e42 = ceil_y;
                                }
                                if (arg0->y < ceil_y) {
                                    goto next_sca;
                                }
                            }
                        }
                        if (arg0->y < flr) {
                            D_8011270c |= 2;
                            if (D_80112714 < flr) {
                                D_80112714 = flr;
                            }
                        } else if (D_80112708 < flr) {
                            D_80112708 = flr;
                        }
                        break;
                }
            }
        }
next_sca:
        sca++;
    } while (sca != end);
    return D_80139e42;
}
