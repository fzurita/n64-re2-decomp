typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 id;
    u8 cnt;
    u8 flg;
    u8 pad;
} Slot95c34;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 pad[5];
} ItemInfo95c34;

typedef struct {
    s16 x;
    s16 y;
} Pos95c34;

typedef struct {
    u8 pad0[2];
    u8 f02;
    u8 pad3[5];
    u8 f08;
    u8 pad9[7];
    u8 f10;
    u8 pad11[0x13];
    u8 f24;
    s8 f25;
    u8 pad26[0xE];
    s16 f34;
    s16 f36;
} Menu95c34;

typedef struct {
    u8 pad0[0x1488];
    u8 max_slots;
    u8 pad1489[0x38F];
    Slot95c34 slots[11];
    Slot95c34 box[64];
} Save95c34;

extern u32 func_80095fb0(u32, u32, s32, u32);
extern u32 D_800c52dc;
extern Save95c34 D_800e76b0;
extern Menu95c34 D_8012bf98;
extern ItemInfo95c34 D_8012ffa8[];
extern Pos95c34 D_801310b4[];

void func_80095c34(void) {
    u32 a1;
    u32 v1;
    u32 i;
    s32 s4;
    Slot95c34 *s0;
    ItemInfo95c34 *t0;
    Menu95c34 *menu;
    u32 info;
    s32 a3;
    s32 s7;
    u8 mode;

    v1 = D_800c52dc + 0x3C004;
    a1 = D_800c52dc + 0x3BB64;
    if (a1 < v1) {
        a1 = v1;
    }
    menu = &D_8012bf98;
    info = (u32)D_8012ffa8;
    i = 13;
    s4 = 0;
    for (; i != 0; ) {
        i--;
        s0 = &D_800e76b0.slots[i];
        t0 = (ItemInfo95c34 *)((s0->id << 3) + info);
        a3 = 0;
        if (t0->f2 & 0x80) {
            a3 = 10;
        }
        if (s0->flg == 2) {
            a1 += 0x50;
        } else if (i >= D_800e76b0.max_slots) {
            a1 += 0x50;
        } else {
            a1 = func_80095fb0(a1, s0->cnt, ((D_801310b4[i].x + menu->f34) << 16) + D_801310b4[i].y + menu->f36, (a3 << 16) | t0->f2);
        }
    }

    s0 = &D_800e76b0.slots[menu->f08];
    if (menu->f08 != 0x80) {
        t0 = (ItemInfo95c34 *)((s0->id << 3) + info);
        a3 = 0;
        if (t0->f2 & 0x80) {
            a3 = 10;
        }
        if (s0->flg == 0) {
            s4 = 0x14;
        }
        if (menu->f10 == 1) {
            s4 += 0x36;
        }
        a1 = func_80095fb0(a1, s0->cnt, ((D_801310b4[11].x + menu->f34 + s4) << 16) + (D_801310b4[11].y + menu->f36), (a3 << 16) | t0->f2);
    } else {
        a1 += 0x50;
    }

    if (menu->f10 == 1) {
        mode = menu->f02;
        if (mode == 3) {
            s7 = 0x52;
            s0 = &D_800e76b0.box[(menu->f24 + 5) & 0x3F];
        }
        if (mode == 2) {
            s7 = -0x26;
            s0 = &D_800e76b0.box[(menu->f24 - 1) & 0x3F];
        }
        t0 = (ItemInfo95c34 *)((s0->id << 3) + info);
        a3 = 0;
        if (t0->f2 & 0x80) {
            a3 = 10;
        }
        if (mode == 2 || mode == 3) {
            a1 = func_80095fb0(a1, s0->cnt, ((D_801310b4[i + 12].x + menu->f34) << 16) + (menu->f36 + menu->f25 + s7), (a3 << 16) | t0->f2);
        }
        for (i = 5; i != 0; ) {
            i--;
            s0 = &D_800e76b0.box[(menu->f24 + i) & 0x3F];
            t0 = (ItemInfo95c34 *)((s0->id << 3) + info);
            a3 = 0;
            if (t0->f2 & 0x80) {
                a3 = 10;
            }
            a1 = func_80095fb0(a1, s0->cnt, ((D_801310b4[i + 13].x + menu->f34) << 16) + D_801310b4[i + 13].y + menu->f36 + menu->f25, (a3 << 16) | t0->f2);
        }
    }
}
