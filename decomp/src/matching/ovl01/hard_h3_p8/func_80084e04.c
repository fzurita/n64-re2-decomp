typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    u32 tag;
    u32 xy0;
    u32 uv0;
    u32 xy1;
    u32 uv1;
    u32 xy2;
    u32 uv2;
    u32 xy3;
    u32 uv3;
    void *tex;
} QuadPkt;

typedef struct {
    u8 pad0[4];
    u16 f04;
    u16 f06;
    u8 pad08[0x14];
    u8 f1C;
    u8 pad1D[0x15];
    u16 f32;
    u8 pad34[6];
    u16 f3A;
    u8 pad3C[0x38];
    u8 *f74;
} Arg84E04;

typedef struct {
    u8 u;
    u8 v;
    s8 x;
    s8 y;
} Entry4;

typedef struct {
    u8 pad0[0x18204];
    s32 f18204;
} G800c76b0;

typedef struct {
    u16 f0;
    u16 f2;
} Entry11c860;

typedef struct {
    u8 raw[0x1C];
} Entry124128;

extern void func_80042de0(SVECTOR *);
extern void func_80042f9c(SVECTOR *, SVECTOR *, SVECTOR *);
extern void func_8004341c(void *);
extern void func_80043460(void *, void *, void *);
extern s16 func_800434b8(void);
extern s32 func_80044fdc(s32, void *, s32);
extern G800c76b0 D_800c76b0;
extern Entry11c860 D_8011c860[];
extern Entry124128 D_80124128[];

void func_80084e04(Arg84E04 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    QuadPkt pkt;
    SVECTOR v[4];
    s32 sx, sy;
    u32 dx, dy;
    union {
        u16 s;
        u8 b[2];
    } clut;
    Entry4 *p;
    s32 tpage;
    QuadPkt *pp = &pkt;
    u32 a, d, c, b;

    {
        s32 tx, ty;
        c = arg0->f3A * (arg3 >> 4);
        p = (Entry4 *)arg0->f74 + arg6;
        tx = ((s32)c * arg0->f04) >> 12;
        tpage = arg0->f32 >> 1;
        tpage -= 0x20;
        tpage &= 0x60;
        ty = ((s32)c * arg0->f06) >> 12;
        clut.s = D_8011c860[arg0->f1C].f2;
        sx = tx;
        dx = (u32)(arg1 * tx) >> 12;
        v[0].vz = 0;
        v[1].vz = 0;
        v[2].vz = 0;
        v[3].vz = 0;
        sy = ty;
        dy = (u32)(arg1 * ty) >> 12;
        arg1--;
    }
loop:
    a = (p->x * sx) >> 12;
    c = (p->y * sy) >> 12;
    b = a + dx;
    d = c + dy;
    v[0].vx = a;
    v[2].vx = a;
    v[1].vx = b;
    v[3].vx = b;
    v[0].vy = c;
    v[1].vy = c;
    v[2].vy = d;
    v[3].vy = d;

    a = p->u << 24;
    c = p->v << 16;
    b = a + (arg1 << 24);
    d = c + (arg1 << 16);

    func_80042de0(&v[0]);
    if (((u32)p << 1) & 1U) { pp->uv2 = d; }
    func_8004341c(&pp->xy0);
    {
        s32 z = func_800434b8();
        if (func_800434b8() < 0) {
            return;
        }
        func_80042f9c(&v[1], &v[2], &v[3]);
        if (((u32)z >> 9) == 0) {
            return;
        }
        if ((u32)z > 0x7FFFU) {
            return;
        }
        pp->uv0 = a | c | tpage;
        pp->uv1 = b | c;
        pp->uv2 = a | d;
        pp->uv3 = b | d;
        pp->tag = arg5 | ~0xFF;
        ((s16 *)&pp->uv2)[1] = z;
        func_80043460(&pp->xy1, &pp->xy2, &pp->xy3);
        pp->tex = &D_80124128[arg0->f1C];
        ((s16 *)&pp->uv3)[1] = 1;
        ((u8 *)&pp->tag)[3] = clut.b[1];
        D_800c76b0.f18204 = func_80044fdc(D_800c76b0.f18204, pp, 0);
        p++;
        if (--arg2 != 0) {
            goto loop;
        }
    }
}
