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
    u32 w0;
    u32 w1;
} Gfx;

#define GBI(pkt, a, b) { Gfx *_g = (pkt); _g->w0 = (a); _g->w1 = (b); }

typedef struct {
    u8 pad0[0x18204];
    Gfx *gdl;
    u8 pad18208[0x88];
    s32 f18290;
    u8 pad18294[0x17A8];
    s32 f19A3C;
    u8 pad19A40[0x40];
    s32 f19A80;
} Sys33B7C;

typedef struct {
    u32 f00;
    u32 w;
    s32 h;
    u32 f0C;
    u32 f10;
    u32 img;
} Tex33B7C;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
    s32 w;
} Vec4i;

typedef struct {
    s32 m[5];
    Vec4i t;
} Mat33B7C;

typedef struct {
    s32 m[8];
} Mat32;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u16 flag;
    s16 tc0;
    s16 tc1;
    u32 col;
} Vtx33B7C;

typedef struct {
    s32 f00;
    u16 w;
    u16 h;
    s16 x;
    s16 y;
    s16 z;
    u8 flags;
    u8 pad0F;
    s16 ry;
    u8 pad12[6];
    u8 r;
    u8 g;
    u8 b;
    u8 mode;
    u8 pad1C[0x4C];
} Eff33B7C;

extern void func_800411b8(Mat33B7C *, void *);
extern void func_80041320(s32, Mat33B7C *);
extern void func_80041454(s32, Mat33B7C *);
extern void func_80041588(s32, Mat33B7C *);
extern Gfx *func_80042af4(Gfx *);
extern s32 func_80083d2c(Vec4i *, s32);

extern Sys33B7C D_800c76b0;
extern Eff33B7C D_800dfc14[50];
extern Mat32 D_800e9028;
extern s32 D_800eb294;
extern s32 D_800eb298;
extern s32 D_800eb29c;
extern Tex33B7C D_800eb960;
extern u8 D_80136d90[50][0x40];
extern Vtx33B7C D_80137a10[50][4];

void func_80033b7c(void) {
    Mat33B7C mat;
    s32 pad_stack[5];
    Vec4i pos;
    s32 sp60;
    s32 i;
    Eff33B7C *e;
    u8 (*mtx)[0x40];
    Vtx33B7C (*vtx)[4];

    if (!(D_800c76b0.f19A80 & 0x80000) || (D_800c76b0.f19A3C & 0x100)) {
        mtx = D_80136d90;
        vtx = D_80137a10;
        sp60 = D_800c76b0.f18290;
        GBI(D_800c76b0.gdl++, 0xE7000000, 0);
        e = D_800dfc14;
        D_800c76b0.gdl = func_80042af4(D_800c76b0.gdl);
        GBI(D_800c76b0.gdl++, 0xD9FDFFFF, 0);
        GBI(D_800c76b0.gdl++, 0xE2001D00, 0);
        GBI(D_800c76b0.gdl++, 0xD7000002, 0x80008000);
        GBI(D_800c76b0.gdl++, 0xE200001C, 0x504A50);
        GBI(D_800c76b0.gdl++, 0xFC119623, 0xFF2FFFFF);
        GBI(D_800c76b0.gdl++, 0xE3001001, 0);
        GBI(D_800c76b0.gdl++, 0xFD900000, D_800eb960.img);
        GBI(D_800c76b0.gdl++, 0xF5900000, 0x07080200);
        GBI(D_800c76b0.gdl++, 0xE6000000, 0);
        {
            Gfx *_g = D_800c76b0.gdl++;
            u32 _l;
            u32 _n;
            u32 _t;
            i = 50;
            _g->w0 = 0xF3000000;
            _l = D_800eb960.w >> 3;
            _n = _l ? (_l + 0x7FF) : 0x800;
            _t = ((D_800eb960.w * D_800eb960.h + 1) >> 1) - 1;
            if (_t >= 0x800) {
                _t = 0x7FF;
            }
            {
                u32 _w1 = 0x07000000 | ((_t & 0xFFF) << 12);
                u32 _w2 = _l ? (_w1 | ((_n / _l) & 0xFFF)) : (_w1 | (_n & 0xFFF));
                _g->w1 = _w2;
            }
        }
        GBI(D_800c76b0.gdl++, 0xE7000000, 0);
        GBI(D_800c76b0.gdl++, 0xF5880000 | ((((D_800eb960.w + 7) >> 3) & 0x1FF) << 9), 0x80200);
        GBI(D_800c76b0.gdl++, 0xF2000000, ((((D_800eb960.w - 1) * 4) & 0xFFF) << 12) | (((D_800eb960.h - 1) * 4) & 0xFFF));

        do {
            u8 fl = e->flags;
            if (!(fl & 4)) {
                goto skip;
            }
            if (fl & 8) {
            skip:
                do { mtx++; } while (0);
                do { vtx++; } while (0);
                e++;
            } else {
                s32 r, b, gv;
                u32 col, col2;
                u16 hw;
                *(Mat32 *)&mat = D_800e9028;
                func_80041320(D_800eb294, &mat);
                func_80041454(D_800eb298, &mat);
                func_80041588(D_800eb29c, &mat);
                func_80041454(e->ry, &mat);
                mat.t.x = e->x;
                mat.t.y = e->y - 6;
                mat.t.z = e->z;
                hw = e->w;
                do { (*vtx)[0].x = -hw; } while (0);
                (*vtx)[1].x = hw;
                (*vtx)[2].x = hw;
                (*vtx)[3].x = -hw;
                (*vtx)[0].z = -e->h;
                (*vtx)[1].z = -e->h;
                (*vtx)[2].z = e->h;
                (*vtx)[3].z = e->h;
                if (e->mode == 0) {
                    s32 c;
                    c = e->r;
                    if ((u8)c > 0xC0) {
                        r = 0xFF - c;
                    } else if ((u8)c > 0x80) {
                        r = 0xC0 - c;
                    } else {
                        r = 0x80 - c;
                    }
                    c = e->g;
                    if ((u8)c > 0xC0) {
                        gv = 0xFF - c;
                    } else if ((u8)c > 0x80) {
                        gv = 0xC0 - c;
                    } else {
                        gv = 0x80 - c;
                    }
                    c = e->b;
                    if ((u8)c > 0xC0) {
                        b = 0xFF - c;
                    } else if ((u8)c > 0x80) {
                        b = 0xC0 - c;
                    } else {
                        b = 0x80 - c;
                    }
                } else {
                    r = 0xC8 - e->r;
                    gv = 0xC8 - e->g;
                    b = 0xC8 - e->b;
                }
                col = (r << 24) | ((gv & 0xFF) << 16) | ((b & 0xFF) << 8);
                col2 = col | 0xFF;
                if (e->mode == 0) {
                    GBI(D_800c76b0.gdl++, 0xFA000000, col | 0x80);
                } else {
                    GBI(D_800c76b0.gdl++, 0xFA000000, col | e->r);
                }
                (*vtx)[0].col = col2;
                (*vtx)[1].col = col2;
                (*vtx)[2].col = col2;
                (*vtx)[3].col = col2;
                pos = mat.t;
                if (func_80083d2c(&pos, sp60) != 0) {
                    func_800411b8(&mat, mtx);
                    GBI(D_800c76b0.gdl++, 0xDA380003, (u32)mtx);
                    GBI(D_800c76b0.gdl++, 0x01004008, (u32)vtx);
                    GBI(D_800c76b0.gdl++, 0x07000204, 0x406);
                }
                e++;
                mtx++;
                vtx++;
            }
            i--;
        } while (i != 0);
    }
}
