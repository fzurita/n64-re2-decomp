typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 pad0[0x4C];
    s32 f4C;
    s32 f50;
    s32 f54;
    u8 pad58[0x120];
} Part178;

typedef struct {
    u32 f0;
    s32 f4;
    u8 f8;
    u8 pad9[7];
    u8 f10[0x18];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0xB8];
    s32 f120;
    s32 f124;
    s32 f128;
    u8 pad12C[0xA];
    u16 f136;
    u8 pad138[0x72];
    u16 f1AA;
    u8 pad1AC[0x41];
    s8 f1ED;
    s8 f1EE;
    s8 f1EF;
    u8 pad1F0[2];
    s16 f1F2;
    u8 pad1F4[0x40];
    Part178 *f234;
    u8 pad238[0x25];
    u8 f25D;
    u8 pad25E[0xE];
    u16 f26C;
    s8 f26E;
    u8 f26F;
    u8 pad270[0x18];
    u8 f288;
    u8 f289;
    s16 f28A;
    u8 pad28C[0xC];
    s32 f298;
} Obj5A;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u8 f4[4];
    u16 f8;
    u16 fA;
    u8 fC[6];
    u16 f12;
    u8 f14[6];
    u16 f1A;
} AtkEntry;

typedef struct {
    u8 f0;
    u8 f1;
} SeqPair;

typedef struct {
    AtkEntry *f0;
    SeqPair *f4;
} AtkArg2;

typedef struct {
    u32 f0;
    u32 f4;
    s16 f8;
    s16 fA;
    s16 fC;
    s16 fE;
    s16 f10;
    s16 f12;
} DmgEntry;

typedef struct {
    u8 pad0[0x1828C];
    Obj5A **f1828C;
    u8 pad18290[0x17E6];
    u8 f19A76;
} GlobalC76B0;

extern s16 func_80032d14(s16, s16, s16, s16);
extern u32 func_80040bb4(s32);
extern s32 func_8005b4d8(DmgEntry *, u8, s32 *, s32 *);
extern s32 func_8005b69c(void *, void *, void *);
extern s32 func_8006ab40(s32 *, s32 *, s32, s32);

extern GlobalC76B0 D_800c76b0;
extern Obj5A *D_800e13f0[];
extern DmgEntry *D_80110538[];
extern u8 D_80110e60[];

s32 func_8005ab48(Obj5A *arg0, u32 arg1, AtkArg2 *arg2) {
    GlobalC76B0 *g = &D_800c76b0;
    s32 sp10[3];
    s32 sp20[3];
    s32 min_y;
    s32 max_y;
    s32 best_hit;
    Obj5A **ptr;
    DmgEntry *dmg;
    DmgEntry *best_dmg;
    u32 best_dist;
    u32 best_part;
    s32 saved_136;
    s32 *src_pos;
    Obj5A *best;
    u32 part;

    best_dist = 0x7FFFFFFF;
    best_hit = 0;
    best = NULL;

    if (g->f19A76 == 0) {
        return (s32)best;
    }

    if (arg0->f288 == 0) {
        arg0->f289++;
        arg0->f288 = arg2->f4[arg0->f289].f1;
    }
    {
        u32 idx = arg2->f4[arg0->f289].f0;
        if (idx == 0xFF) {
            arg0->f288--;
            return 0;
        }
        if (idx == 0xFE) {
            arg0->f289 = 0;
            arg0->f288 = arg2->f4[0].f1;
            idx = arg2->f4[arg0->f289].f0;
            if (idx == 0xFF) {
                return 0;
            }
        }
        if (arg0->f288 == 0xFF) {
            return 0;
        }

        ptr = D_800e13f0;
        {
            AtkEntry *atk = &arg2->f0[idx];
            src_pos = &arg0->f234[arg0->f25D].f4C;
            do {
                Obj5A *e = *ptr;
                if (!(e->f0 & 1) || e->f26F != 0) {
                    ptr++;
                    continue;
                }
                if (e->f1F2 < 0) {
                    ptr++;
                    continue;
                }
                {
                    s32 hit;
                    s32 dy;
                    s32 mask;
                    s32 off;
                    s32 row;
                    s32 flag8;
                    s32 step;
                    u32 range;

                    if ((e->f1AA & 0xC000) ||
                        (sp10[0] = e->f120,
                         sp10[1] = e->f234[e->f25D].f50,
                         sp10[2] = e->f128,
                         func_8006ab40(src_pos, sp10, 0x80, 1) != 0)) {
                        ptr++;
                        continue;
                    }
                    hit = 0;

                    saved_136 = e->f136;
                    off = saved_136 >> 2;
                    atk->fA += off;
                    atk->f12 += off;
                    atk->f1A += off;
                    atk->f8 += e->f28A >> 2;

                    sp20[0] = e->f28;
                    sp20[2] = e->f30;
                    e->f28 = e->f120;
                    e->f30 = e->f128;
                    e->f26C &= 0xFF00;

                    dmg = D_80110538[e->f8 - 0x10];
                    dmg += (arg1 >> 16);
                    dy = e->f2C - arg0->f2C;
                    mask = (e->f0 >> 26) & 7;

                    if (mask != 0) {
                        if (atk->f1 != 0) {
                            step = func_8005b4d8(dmg, atk->f1, &min_y, &max_y);
                            range = max_y - min_y;
                            if ((u32)(dy - min_y) <= range) {
                                u32 t = atk->f1 & 8;
                                flag8 = (t != 0);
                                row = 6;
                                if (dy >= max_y + step * 2) {
                                    row = 3;
                                }
                                if (dy >= max_y + step) {
                                    row = 0;
                                }
                                if (func_8005b69c(arg0->f10, e->f10, atk->f4) != 0) {
                                    s32 base = flag8 * 9;
                                    s32 k;
                                    u8 v;
                                    k = base + 2;
                                    v = D_80110e60[row + k];
                                    if (v & mask) {
                                        part = v >> 1;
                                        hit = part * 8 + 1;
                                    }
                                    k = base + 1;
                                    v = D_80110e60[row + k];
                                    if (v & mask) {
                                        part = v >> 1;
                                        hit = part * 8 + 1;
                                    }
                                    v = D_80110e60[row + base];
                                    if (v & mask) {
                                        part = v >> 1;
                                        hit = part * 8 + 1;
                                    }
                                }
                            }
                        }
                        if (atk->f2 != 0) {
                            step = func_8005b4d8(dmg, atk->f2, &min_y, &max_y);
                            range = max_y - min_y;
                            if ((u32)(dy - min_y) <= range) {
                                u32 t = atk->f2 & 8;
                                flag8 = (t != 0);
                                row = 6;
                                if (dy >= max_y + step * 2) {
                                    row = 3;
                                }
                                if (dy >= max_y + step) {
                                    row = 0;
                                }
                                if (func_8005b69c(arg0->f10, e->f10, atk->fC) != 0) {
                                    s32 base = flag8 * 9;
                                    s32 k;
                                    u8 v;
                                    hit = 0;
                                    k = base + 2;
                                    v = D_80110e60[row + k];
                                    if (v & mask) {
                                        part = v >> 1;
                                        hit = part * 8 + 2;
                                    }
                                    k = base + 1;
                                    v = D_80110e60[row + k];
                                    if (v & mask) {
                                        part = v >> 1;
                                        hit = part * 8 + 2;
                                    }
                                    v = D_80110e60[row + base];
                                    if (v & mask) {
                                        part = v >> 1;
                                        hit = part * 8 + 2;
                                    }
                                }
                            }
                        }
                        if (atk->f3 != 0) {
                            step = func_8005b4d8(dmg, atk->f3, &min_y, &max_y);
                            range = max_y - min_y;
                            if ((u32)(dy - min_y) <= range) {
                                u32 t = atk->f3 & 8;
                                flag8 = (t != 0);
                                row = 6;
                                if (dy >= max_y + step * 2) {
                                    row = 3;
                                }
                                if (dy >= max_y + step) {
                                    row = 0;
                                }
                                if (func_8005b69c(arg0->f10, e->f10, atk->f14) != 0) {
                                    s32 base = flag8 * 9;
                                    s32 k;
                                    u8 v;
                                    hit = 0;
                                    k = base + 2;
                                    v = D_80110e60[row + k];
                                    if (v & mask) {
                                        part = v >> 1;
                                        hit = part * 8 + 4;
                                    }
                                    k = base + 1;
                                    v = D_80110e60[row + k];
                                    if (v & mask) {
                                        part = v >> 1;
                                        hit = part * 8 + 4;
                                    }
                                    v = D_80110e60[row + base];
                                    if (v & mask) {
                                        part = v >> 1;
                                        hit = part * 8 + 4;
                                    }
                                }
                            }
                        }
                        e->f26C |= hit;
                        if (hit != 0) {
                            s32 dx = arg0->f28 - e->f28;
                            s32 dz = arg0->f30 - e->f30;
                            u32 dist = func_80040bb4(dx * dx + dz * dz);
                            if (dist < best_dist) {
                                best = e;
                                best_dist = dist;
                                best_hit = hit;
                                best_part = part;
                                best_dmg = dmg;
                            }
                        }
                    }

                    off = saved_136 >> 2;
                    atk->fA -= off;
                    atk->f12 -= off;
                    atk->f1A -= off;
                    atk->f8 -= e->f28A >> 2;
                    e->f28 = sp20[0];
                    ptr++;
                    e->f30 = sp20[2];
                }
            } while (ptr != g->f1828C);
        }
    }

    arg0->f288--;
    if (arg1 & 0x8000) {
        return (s32)best;
    }
    if (best != NULL) {
        u32 t = best_hit & 2;
        s32 zone = (t != 0);
        s32 ang;
        s32 old_f4;
        if (best_hit & 4) {
            zone = 2;
        }
        old_f4 = best->f4;
        best->f1F2 -= (best_dmg->f0 >> (zone * 10)) & 0x3FF;
        best->f4 = 0x02000000;
        best->f298 = old_f4;
        if (best->f1F2 < 0) {
            best->f4 = 0x03000000;
        }
        if (best_part == 0) {
            best->f1EF -= (best_dmg->f4 >> (zone * 3)) & 7;
            if (best->f1EF < 0) {
                best->f1EF = -1;
            }
        }
        if (best_part == 1) {
            best->f1EE -= (best_dmg->f4 >> (zone * 3)) & 7;
            if (best->f1EE < 0) {
                best->f1EE = -1;
            }
        }
        if (best_part == 2) {
            best->f1ED -= (best_dmg->f4 >> (zone * 3)) & 7;
            if (best->f1ED < 0) {
                best->f1ED = -1;
            }
        }
        ang = func_80032d14((s16)arg0->f28, (s16)arg0->f30, (s16)best->f28, (s16)best->f30);
        ang -= best->f66;
        if (((ang + 0x400) & 0xFFF) < 0x800) {
            best->f26C |= 0x20;
        }
        if (((ang + 0x600) & 0xFFF) < 0x400) {
            best->f26C |= 0x40;
        }
        if (((ang - 0x200) & 0xFFF) < 0x400) {
            best->f26C |= 0x80;
        }
        best->f26E = zone * 3 + best_part;
        ((s8 *)&best->f4)[1] = (arg1 >> 16) + 1;
        best->f26F &= 0x80;
        best->f26F |= (best_dmg->f4 >> (zone * 7 + 9)) & 0x7F;
        return part + 1;
    }
    return 0xFF;
}
