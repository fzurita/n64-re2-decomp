typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 pad0[0x1A4];
    u8 *f1A4;
    u8 pad1A8[0x8C];
    u8 *f234;
    u8 pad238[0x20];
    u8 *f258;
} Arg0_66288;

typedef struct {
    u8 pad0[0xC];
    s32 f0C;
} SubC8;

typedef struct {
    s16 w;
    s16 idx;
} BlendEntry;

typedef struct {
    s32 f00;
    u32 f04;
    BlendEntry entries[1];
} Sub120;

typedef struct {
    u8 pad0[0xC8];
    SubC8 *fC8;
    u8 padCC[0x44];
    u8 f110;
    u8 pad111[0xF];
    Sub120 *f120;
} Arg1_66288;

typedef struct {
    u8 pad0[0x1C];
    s32 x;
    s32 y;
    s32 z;
    u8 pad28[0x150];
} Bone178;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern void func_80065f50(Arg1_66288 *, void *);
extern void func_80066048(Arg1_66288 *, void *, s32, s32);
extern s32 D_80112560;

void func_80066288(Arg0_66288 *arg0, Arg1_66288 *arg1) {
    s32 count;
    s32 frame_stride;
    u16 *base;
    u8 *list_ptr;
    Sub120 *sub120;
    s32 out_of_range;
    u8 *p258;
    u32 t;
    u8 *p1a4;
    u8 *tbl;
    u8 *lp1;
    u32 entry;
    u32 idx;
    u32 limit;
    s32 rem;
    Bone178 *bones;
    Bone178 *bn;
    u32 b;
    u8 *frames;
    u32 stride;
    s32 i = 1;
    u32 off;
    s32 pad[2];
    (void)&pad;

    if (arg1->fC8->f0C == 0) {
        if (D_80112560 == 0) {
            D_80112560 = 1;
        }
        return;
    }
    sub120 = arg1->f120;
    p258 = arg0->f258;
    t = (u32)sub120->f00 + (u32)p258;
    base = (u16 *)(t | ((t << 1) & 1U));
    func_80065f50(arg1, (void *)t);

    p1a4 = arg0->f1A4;
    idx = arg1->f110;
    tbl = p1a4 + (*(u16 *)(p1a4 + 2) & 0xFFFC);
    entry = *(u32 *)((u32)tbl + (idx << 2));
    rem = ((u16 *)sub120)[5];
    stride = sub120->f04 >> 1;
    lp1 = tbl + (entry >> 16);
    list_ptr = (u8 *)((u32)lp1 | (((u32)lp1 << 1) & 1U));
    frames = (u8 *)((u32)*(s32 *)(p258 + 4) + (u32)p258);
    limit = *(u16 *)(p1a4 + 6);
    bones = (Bone178 *)arg0->f234;

    if (((u32)idx << 1) & 1U) { t = *(u32 *)(idx + 104); *(u32 *)(idx + 108) = t; *(u32 *)(idx + 0) = idx; *(u32 *)(idx + 4) = idx; *(u32 *)(idx + 8) = idx; *(u32 *)(idx + 12) = idx; *(u32 *)(idx + 16) = idx; *(u32 *)(idx + 20) = idx; *(u32 *)(idx + 24) = idx; *(u32 *)(idx + 28) = idx; *(u32 *)(idx + 32) = limit; *(u32 *)(idx + 36) = limit; *(u32 *)(idx + 40) = limit; *(u32 *)(idx + 44) = limit; *(u32 *)(idx + 48) = limit; *(u32 *)(idx + 52) = limit; *(u32 *)(idx + 56) = limit; *(u32 *)(idx + 60) = limit; }
    if (idx < limit) {
        s32 n;
        n = entry & 0xFFFF;
        count = n | ((n << 1) & 1);
        while (--n != -1) {
            Vec3s *v;
            b = *(u8 *)((u32)lp1 ^ 3);
            bn = &bones[b];
            v = (Vec3s *)((u32)(b * 6) + (u32)frames);
            bn->x = v->x;
            bn->y = v->y;
            bn->z = v->z;
            lp1++;
        }
    }
    frame_stride = *(s32 *)(p258 + 8);
    out_of_range = (limit < idx + 1);
    off = i * stride;
outer_loop:
    {
        u8 *ep = (u8 *)((u32)(i * 4) + (u32)sub120);
        BlendEntry *be;
        s32 w;
        s32 inv_w;
        s32 m1 = -1;
        do { be = (BlendEntry *)(ep + 8); } while (0);
        w = *(s16 *)(ep + 8);
        do { do { inv_w = 0x1000 - w; } while (0); } while (0);
        if (w != 0) {
            func_80066048(arg1, base + off, inv_w, w);
            if (!out_of_range) {
                u8 *lp = list_ptr;
                u8 *fbase;
                s32 n = count;
                fbase = frames + frame_stride * be->idx;
                loop2:
                do { do { do { n--; } while (0); } while (0); } while (0);
                if (n != m1) {
                    do {
                        s16 *vp;
                        s16 t0, t1, t2;
                        s32 x, y, z;
                        b = *(u8 *)((u32)lp ^ 3);
                        bn = &bones[b];
                        vp = (s16 *)(fbase + b * 6);
                        t0 = *vp++;
                        x = bn->x * inv_w + t0 * w;
                        t1 = *vp++;
                        y = bn->y * inv_w + t1 * w;
                        t2 = *vp;
                        bn->x = x >> 12;
                        z = bn->z * inv_w + t2 * w;
                        bn->y = y >> 12;
                        bn->z = z >> 12;
                        lp++;
                    } while (0);
                    goto loop2;
                }
                if (((u32)w << 1) & 1U) { *(u32 *)(w + 0) = (u32)lp; *(u32 *)(w + 4) = (u32)lp; }
            }
        }
        do { do { do { off += stride; } while (0); } while (0); } while (0);
        do { i++; } while (0);
        do { rem--; } while (0);
        if (rem != 0) {
            goto outer_loop;
        }
    }
    if (((u32)off << 1) & 1U) { *(u32 *)off = (u32)frames; }
}
