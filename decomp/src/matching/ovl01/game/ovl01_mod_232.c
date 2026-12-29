/* Merged Pure-C TU: ovl01/game/ovl01_mod_232 (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0x1E8];
    u8 unk1E8;
    u8 unk1E9;
    u8 unk1EA;
    u8 pad1EB[0x49];
    void *unk234;
    u8 pad238[0x42];
    s16 unk27A;
} Actor89;
typedef struct {
    u8 pad0[0x18288];
    Actor89 *unk18288;
} S_800c76b0;
typedef struct {
    u16 unk0;
    u16 unk2;
    u32 unk4;
} AnimHdr;
typedef struct {
    u32 unk0;
    s32 unk4;
    s32 unk8[5];
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    u8 pad2E[0x2A];
    union {
        u32 w;
        struct { s16 x; s16 y; } s;
    } unk58;
    s16 unk5C;
    u8 pad5E[0xB6];
    union {
        u32 w;
        struct { s16 x; s16 y; } s;
    } unk114;
    s16 unk118;
    u8 pad11A[0x5E];
} Part89;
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
typedef struct {
    u8 pad0[0x1E8];
    u8 f1e8;
    u8 f1e9;
    u8 pad1[0x214 - 0x1EA];
    void *f214;
} S8a994;

extern s32 D_8012bd70[3];

extern void func_80040e58(void *, void *);
extern void func_8008aa08(s32, void *, void *, u32);

s32 func_80089dc8(AnimHdr *arg0, u8 *arg1, u32 *arg2, u16 arg3) {
    extern S_800c76b0 D_800c76b0;

    u8 pad_stack[0x40];
    Actor89 *actor;
    Part89 *part;
    Part89 *part0;
    u32 *p;
    u32 count;
    u32 count2;
    u32 lerp_cnt;
    s32 weight;
    s32 inv_w;
    u32 max_frame;
    u32 cur_frame;

    actor = D_800c76b0.unk18288;
    {
        u32 off = (arg0->unk4 >> 18) * (*arg2 & 0xFFF);
        p = (u32 *)((u8 *)arg0 + arg0->unk0);
        max_frame = *(u16 *)(arg1 + actor->unk1E8 * 4 + 2);
        part = (Part89 *)actor->unk234;
        p += off;
    }
    part->unk1C = ((s16 *)p)[1];
    weight = ((s16 *)p)[0];
    weight *= actor->unk27A;
    part->unk20 = weight >> 12;
    part0 = part;
    part->unk24 = ((s16 *)p)[3];
    count = *(u16 *)((u8 *)arg0 + 6);
    lerp_cnt = actor->unk1EA;
    count2 = count;
    if (lerp_cnt != 0) {
        s32 x0;
        weight = arg3 * lerp_cnt;
        x0 = part->unk28;
        D_8012bd70[0] = x0;
        D_8012bd70[1] = part->unk2A;
        D_8012bd70[2] = part->unk2C;
        inv_w = 0x1000 - weight;
        part->unk1C = (part->unk1C * inv_w + x0 * weight) >> 12;
        part->unk20 = (part->unk20 * inv_w + D_8012bd70[1] * weight) >> 12;
        part->unk24 = (part->unk24 * inv_w + D_8012bd70[2] * weight) >> 12;
    }
    p += 3;
    part->unk28 = (s16)part->unk1C;
    part->unk2A = (s16)part->unk20;
    part->unk2C = (s16)part->unk24;
L_unpack:
    part->unk114.w = ((*p & 0xFFF) << 16) | ((*p & 0x00FFF000) >> 12);
    {
        u32 b = *p >> 24;
        p++;
        part->unk118 = (s16)(b | ((*p & 0xF) << 8));
    }
    part++;
    if (--count == 0) goto L_unpack_done;

    part->unk114.w = ((*p & 0xFFF0) << 12) | ((*p & 0x0FFF0000) >> 16);
    {
        u32 b = *p >> 28;
        p++;
        part->unk118 = (s16)(b | ((*p & 0xFF) << 4));
    }
    part++;
    if (--count == 0) goto L_unpack_done;

    part->unk114.w = ((*p & 0x000FFF00) << 8) | (*p >> 20);
    p++;
    part->unk118 = (s16)(*p & 0xFFF);
    part++;
    if (--count == 0) goto L_unpack_done;
    {
        u32 v = *p++;
        part->unk114.w = ((v & 0x00FFF000) << 4) | ((v >> 24) | ((*p & 0xF) << 8));
        part->unk118 = (s16)((*p & 0xFFF0) >> 4);
        part++;
        if (--count == 0) goto L_unpack_done;
    }
    {
        u32 v = *p++;
        part->unk114.w = (v & 0x0FFF0000) | ((v >> 28) | ((*p & 0xFF) << 4));
        part->unk118 = (s16)((*p & 0x000FFF00) >> 8);
        part++;
        if (--count == 0) goto L_unpack_done;
    }
    {
        u32 v = *p++;
        part->unk114.w = ((v >> 4) & 0x0FFF0000) | (*p & 0xFFF);
        part->unk118 = (s16)((*p & 0x00FFF000) >> 12);
        part++;
        if (--count == 0) goto L_unpack_done;
    }
    {
        u32 v = *p++;
        part->unk114.w = ((v >> 8) & 0x0FFF0000) | ((*p & 0xF) << 24) | ((*p & 0xFFF0) >> 4);
        part->unk118 = (s16)((*p & 0x0FFF0000) >> 16);
        part++;
        if (--count == 0) goto L_unpack_done;
    }
    {
        u32 v = *p++;
        part->unk114.w = ((v >> 12) & 0x0FFF0000) | ((*p & 0xFF) << 20) | ((*p & 0x000FFF00) >> 8);
        part->unk118 = (s16)(*p++ >> 20);
        part++;
        if (--count != 0) goto L_unpack;
    }
L_unpack_done:

    count = count2;
    part = part0;
    if (lerp_cnt == 0) {
    L_copy:
        part0->unk58.w = part0->unk114.w;
        part0->unk5C = part0->unk118;
        part0++;
        if (--count2 != 0) goto L_copy;
    } else {
        actor->unk1EA--;
    L_lerp:
        {
            u32 dx, dy, dz;
            s32 x1;
            part0->unk58.w &= 0x0FFF0FFF;
            part0->unk5C &= 0xFFF;
            x1 = part0->unk114.s.x;
            dx = (x1 - part0->unk58.s.x) + 0x800;
            dy = (part0->unk114.s.y - part0->unk58.s.y) + 0x800;
            dz = (part0->unk118 - part0->unk5C) + 0x800;
            if (dx > 0x1000) {
                part0->unk114.s.x = (dx & 0x8000) ? (x1 + 0x1000) : (x1 - 0x1000);
            }
            if (dy > 0x1000) {
                s32 y1 = part0->unk114.s.y;
                part0->unk114.s.y = (dy & 0x8000) ? (y1 + 0x1000) : (y1 - 0x1000);
            }
            if (dz > 0x1000) {
                s32 z1 = part0->unk118;
                part0->unk118 = (dz & 0x8000) ? (z1 + 0x1000) : (z1 - 0x1000);
            }
            part0->unk58.s.x = (part0->unk58.s.x * weight + part0->unk114.s.x * (0x1000 - weight)) >> 12;
            part0->unk58.s.y = (part0->unk58.s.y * weight + part0->unk114.s.y * (0x1000 - weight)) >> 12;
            part0->unk5C = (part0->unk5C * weight + part0->unk118 * (0x1000 - weight)) >> 12;
            part0++;
            if (--count2 != 0) goto L_lerp;
        }
    }

L_rot:
    if (!(part->unk0 & 0x200)) {
        func_80040e58(&part->unk58, &part->unk8);
    }
    part++;
    if (--count != 0) goto L_rot;

    cur_frame = ++actor->unk1E9;
    if (cur_frame >= max_frame) {
        actor->unk1E9 = 0;
        return 1;
    }
    return 0;
}

s32 func_8008a348(AnimArg0 *arg0, u8 *arg1, u8 *arg2, u32 arg3) {
    extern GlobalC76B0 D_800c76b0;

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

void func_8008a994(S8a994 *arg0, s32 arg1, u8 *arg2, u32 arg3) {
    u32 val;
    u32 cnt;
    u8 *base;
    s32 idx;
    u8 *ptr;

    ptr = arg2 + arg0->f1e8 * 4;
    val = *(u32 *)ptr;
    cnt = val & 0xFFFF;
    if ((arg3 & 0xFFFF0000U) != 0) {
        base = arg2 + (val >> 16);
        idx = cnt - arg0->f1e9 - 1;
    } else {
        val >>= 16;
        idx = arg0->f1e9;
        base = arg2 + val;
    }
    idx <<= 2;
    ptr = base + idx;
    arg0->f214 = ptr;
    func_8008aa08(arg1, arg2, ptr, arg3);
}
