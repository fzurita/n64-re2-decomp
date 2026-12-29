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

extern void func_80040e58(void *, void *);
extern S_800c76b0 D_800c76b0;
extern s32 D_8012bd70[3];

s32 func_80089dc8(AnimHdr *arg0, u8 *arg1, u32 *arg2, u16 arg3) {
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
