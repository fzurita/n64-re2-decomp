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
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u32 f4;
    u8 f8[0x18];
    s32 f20;
    u8 pad24[4];
    u32 f28;
    s16 f2C;
} AnimArg0;

typedef struct {
    u8 pad0[0x50];
    s16 rx;
    s16 ry;
    u16 rz;
    u8 pad56[0xB6];
    s16 tx;
    s16 ty;
    s16 tz;
    u8 pad112[0x5E];
} BoneSub;

typedef struct {
    u8 pad0[8];
    BoneSub sub;
} Bone178;

typedef struct {
    u8 pad0[0x234];
    Bone178 *f234;
    u8 pad238[0x42];
    s16 f27A;
} Obj8A348;

typedef struct {
    u8 pad0[0x18288];
    Obj8A348 *f18288;
} GlobalC76B0;

extern void func_80040e58(void *, void *);
extern GlobalC76B0 D_800c76b0;

s32 func_8008a348(AnimArg0 *arg0, u8 *arg1, u8 *arg2, u32 arg3) {
    u32 hdr;
    s32 blend_flag;
    u32 cnt_frames;
    s32 frame_idx;
    u8 *tbl;
    s32 root_idx;
    u32 mask;
    Obj8A348 *obj;
    Bone178 *bones;
    u8 *s1;
    u8 *p;
    s32 bone_cnt;
    s32 i;
    s32 w1, w2;
    s32 ret;

    u32 *entry;

    entry = (u32 *)(arg2 + arg0->f0 * 4);
    hdr = *entry;
    cnt_frames = hdr & 0xFFFF;
    if (arg3 & 0xFFFF0000) {
        hdr >>= 16;
        tbl = arg2 + hdr;
        frame_idx = (cnt_frames - arg0->f1) - 1;
    } else {
        hdr >>= 16;
        frame_idx = arg0->f1;
        tbl = arg2 + hdr;
    }
    entry = (u32 *)(tbl + frame_idx * 4);
    obj = D_800c76b0.f18288;
    blend_flag = arg0->f2;
    root_idx = arg0->f3;
    mask = arg0->f4;
    {
        s32 off = ((*(u32 *)(arg1 + 4) >> 18) * (*entry & 0xFFF));
        s16 scale;
        p = arg1 + *(u16 *)arg1;
        bones = obj->f234;
        scale = obj->f27A;
        s1 = (u8 *)bones + 0x118;
        p += off * 4;
        w1 = *(s16 *)p;
        cnt_frames = *(u16 *)(arg2 + arg0->f0 * 4 + 2);
        p += 12;
        w1 = w1 * scale;
        arg0->f20 = w1 >> 12;
    }
    bone_cnt = *(u16 *)(arg1 + 6);
    w1 = arg3 & 0xFFFF;
    i = bone_cnt;

    do {
        if (mask & 1) {
            u32 v = *(u32 *)p;
            *(u32 *)(s1 - 4) = ((v & 0xFFF) << 16) | ((v & 0x00FFF000) >> 12);
            *(s16 *)s1 = *(u8 *)p | ((*(u16 *)(p + 6) & 0xF) << 8);
        }
        if (root_idx == 0) {
            u32 v = *(u32 *)p;
            arg0->f28 = ((v & 0xFFF) << 16) | ((v & 0x00FFF000) >> 12);
            arg0->f2C = *(u8 *)p | ((*(u16 *)(p + 6) & 0xF) << 8);
            root_idx = -1;
            func_80040e58(&arg0->f28, arg0->f8);
        }
        mask >>= 1;
        s1 += 0x178;
        p += 4;
        if (--i == 0) {
            break;
        }

        {
            u32 b = mask & 1;
            mask >>= 1;
            if (b) {
                u32 v = *(u32 *)p;
                *(u32 *)(s1 - 4) = ((v & 0xFFF0) << 12) | ((v & 0x0FFF0000) >> 16);
                *(s16 *)s1 = (*(u32 *)p >> 28) | (*(u8 *)(p + 7) << 4);
            }
        }
        p += 4;
        s1 += 0x178;
        if (--i == 0) {
            break;
        }

        {
            u32 b = mask & 1;
            mask >>= 1;
            if (b) {
                u32 v = *(u32 *)p;
                *(u32 *)(s1 - 4) = ((v & 0x000FFF00) << 8) | (v >> 20);
                *(s16 *)s1 = *(u16 *)(p + 6) & 0xFFF;
            }
        }
        p += 4;
        s1 += 0x178;
        if (--i == 0) {
            break;
        }

        {
            u32 b = mask & 1;
            mask >>= 1;
            if (b) {
                u32 v = *(u32 *)p;
                *(u32 *)(s1 - 4) = ((v & 0x00FFF000) << 4) | ((v >> 24) | ((*(u32 *)(p + 4) & 0xF) << 8));
                *(s16 *)s1 = (*(u32 *)(p + 4) & 0xFFF0) >> 4;
            }
        }
        p += 4;
        s1 += 0x178;
        if (--i == 0) {
            break;
        }

        {
            u32 b = mask & 1;
            mask >>= 1;
            if (b) {
                u32 v = *(u32 *)p;
                *(u32 *)(s1 - 4) = (v & 0x0FFF0000) | ((v >> 28) | (*(u8 *)(p + 7) << 4));
                *(s16 *)s1 = (*(u32 *)(p + 4) & 0x000FFF00) >> 8;
            }
        }
        p += 4;
        s1 += 0x178;
        if (--i == 0) {
            break;
        }

        {
            u32 b = mask & 1;
            mask >>= 1;
            if (b) {
                *(u32 *)(s1 - 4) = ((*(u32 *)p >> 4) & 0x0FFF0000) | (*(u32 *)(p + 4) & 0xFFF);
                *(s16 *)s1 = (*(u32 *)(p + 4) & 0x00FFF000) >> 12;
            }
        }
        p += 4;
        s1 += 0x178;
        if (--i == 0) {
            break;
        }

        p += 4;
        if (mask & 1) {
            u32 v = *(u32 *)p;
            *(u32 *)(s1 - 4) = ((*(u32 *)(p - 4) >> 8) & 0x0FFF0000) | ((v & 0xF) << 24) | ((v & 0xFFF0) >> 4);
            *(s16 *)s1 = (*(u32 *)p & 0x0FFF0000) >> 16;
        }
        mask >>= 1;
        s1 += 0x178;
        if (--i == 0) {
            break;
        }

        p += 4;
        if (mask & 1) {
            u32 v = *(u32 *)p;
            *(u32 *)(s1 - 4) = ((*(u32 *)(p - 4) >> 12) & 0xF0000) | ((v & 0xFF) << 20) | ((v & 0x000FFF00) >> 8);
            *(s16 *)s1 = *(u32 *)p >> 20;
        }
        mask >>= 1;
        p += 4;
        i -= 1;
        s1 += 0x178;
    } while (i != 0);

    if (((u32)bone_cnt << 1) & 1U) { bones->sub.rz = bone_cnt; }
    mask = arg0->f4;
    if (blend_flag == 0) {
        do {
            if (mask & 1) {
                *(u32 *)&bones->sub.rx = *(u32 *)&bones->sub.tx;
                bones->sub.rz = bones->sub.tz;
                func_80040e58(&bones->sub.tx, &bones->sub);
            }
            mask >>= 1;
            bones++;
            bone_cnt -= 1;
        } while (bone_cnt != 0);
    } else {
        w2 = 0x1000 - w1;
        do {
            if (mask & 1) {
                s32 tx;
                u16 rz;
                u32 dx, dy, dz;
                *(u32 *)&bones->sub.rx &= 0x0FFF0FFF;
                rz = bones->sub.rz & 0xFFF;
                bones->sub.rz = rz;
                tx = bones->sub.tx;
                dx = (tx - bones->sub.rx) + 0x800;
                dy = (bones->sub.ty - bones->sub.ry) + 0x800;
                dz = (bones->sub.tz - rz) + 0x800;
                if (dx >= 0x1001U) {
                    if (dx & 0x8000) {
                        bones->sub.tx = tx + 0x1000;
                    } else {
                        bones->sub.tx = tx - 0x1000;
                    }
                }
                if (dy >= 0x1001U) {
                    s32 ty = bones->sub.ty;
                    if (dy & 0x8000) {
                        bones->sub.ty = ty + 0x1000;
                    } else {
                        bones->sub.ty = ty - 0x1000;
                    }
                }
                if (dz >= 0x1001U) {
                    s32 tz = bones->sub.tz;
                    if (dz & 0x8000) {
                        bones->sub.tz = tz + 0x1000;
                    } else {
                        bones->sub.tz = tz - 0x1000;
                    }
                }
                bones->sub.rx = (bones->sub.rx * w1 + bones->sub.tx * w2) >> 12;
                bones->sub.ry = (bones->sub.ry * w1 + bones->sub.ty * w2) >> 12;
                bones->sub.rz = ((s16)bones->sub.rz * w1 + bones->sub.tz * w2) >> 12;
                func_80040e58(&bones->sub.rx, &bones->sub);
            }
            mask >>= 1;
            bones++;
            bone_cnt -= 1;
            arg0->f2--;
        } while (bone_cnt != 0);
    }

    arg0->f1++;
    if (arg0->f1 >= cnt_frames) {
        arg0->f1 = 0;
        return 1;
    }
    return 0;
}
