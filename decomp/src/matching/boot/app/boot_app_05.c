/* Merged Pure-C TU: boot/app/boot_app_05 (15 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_debug.h"

typedef struct { u8 pad[0x19a5c]; u32 flags; } GameState4954;
typedef struct {
    u8 pad[0x19a5c];
    u32 flags;
} GameState4a20;
typedef struct {
    u8 pad[0x19a5c];
    u32 flags;
} GameState4a6c;
typedef struct {
    u8 pad[0x19a5c];
    u32 flags;
} GameState4be4;
typedef struct {
    u8 pad[0x19a5c];
    u32 flags;
} GameState4c6c;
typedef struct { s32 off; s32 len; } Entry4c9c;
typedef struct FileEntry {
    s32 off;
    s32 size;
} FileEntry;

extern u8 *D_80012860;
extern s32 D_80012864;
extern s32 D_80012868;
extern u8 *D_8001286c;
extern s32 D_80012870;
extern s32 D_80012884;
extern s32 D_80012878;
extern u8 D_80012888;
extern u8 D_8012a28f;
extern u16 *D_8012a718;
extern void (*D_8001288c[])(void);
extern void *D_8010b6f8;

extern s32 *func_80001180(s32);
extern u8 *func_8008af80(s32);
extern s32 func_800b3704(u32, s32, s32, u8, s32, s32, s32);
extern s32 func_800b431c();
extern s32 func_800b43a0();
extern void func_800044f0(void *);
extern void func_80004594(void *, s32);
extern s32 func_80004fb4(void *, void *);
extern s32 func_80005074(void *, void *);
extern s32 func_80005134(void *, void *);
extern s32 func_800045dc(void *, u32, void *, s32);
void func_80004bac(void);

s32 func_80004930(s32 arg0) {
    extern s32 D_80012874;
    extern s32 D_800128a8;

    return D_800128a8 + (*(s32 *)(((arg0 * 8) + D_80012874)));
}

void func_80004954(void) {
    extern void func_800888ec(s32, void *, s32);
    extern u8 *D_80012874;
    extern s32 D_800128a8;
    extern GameState4954 D_800c76b0;

    s32 buf[64];
    s32 *p = (s32 *)((u32)buf | (((u32)buf << 1) & 1U));
    s32 rom = *func_80001180(0x43);
    s32 count;
    s32 sz;

    D_800128a8 = rom;
    func_800888ec(rom, p, 0x28);
    count = *p;
    sz = count * 8 + 0x28;
    D_80012868 = count;
    D_80012864 = sz;
    D_80012860 = func_8008af80(sz);
    func_800888ec(D_800128a8, D_80012860, sz);
    D_80012870 = 0;
    D_80012874 = D_80012860 + 0x28;
    D_8001286c = D_80012860 + 8;
    D_800c76b0.flags &= ~0x20;
}

void func_80004a20(void) {
    extern GameState4a20 D_800c76b0;

    D_80012884 = 0;
    D_800c76b0.flags &= ~0x20;
}

void func_80004a50(void) {
    func_80004bac();
}

void func_80004a6c(s32 arg0, s32 arg1) {
    extern GameState4a6c D_800c76b0;

    u16 val;
    if (D_8012a718 == NULL) {
        return;
    }
    D_800c76b0.flags |= 0x20;
    D_80012884 = 1;
    val = D_8012a718[arg1];
    if (val & 0x8000) {
        D_80012878 = func_800b3704(val & 0x7fff, 8000, 127, (u8)((u32)(D_80012888 * D_8012a28f) / 100U), 63, 0, 0);
    } else {
        D_80012878 = func_800b3704(val, 16000, 127, (u8)((u32)(D_80012888 * D_8012a28f) / 100U), 63, 0, 0);
    }
}

void func_80004b5c(void) {
    if (func_800b43a0(D_80012878) & 0xFF) {
        func_800b431c(D_80012878);
    }
    D_80012884 = 3;
}

void func_80004bac(void) {
    D_8001288c[D_80012884]();
}

void func_80004be4(void) {
    extern GameState4be4 D_800c76b0;

    D_80012884 = 0;
    D_800c76b0.flags &= ~0x20;
}

void func_80004c14(void) {
    D_80012884 = 2;
}

void func_80004c24(void) {

}

void func_80004c2c(void) {

}

void func_80004c34(void) {
    if (!(func_800b43a0(D_80012878) & 0xFF)) {
        D_80012884 = 3;
    }
}

void func_80004c6c(void) {
    extern GameState4c6c D_800c76b0;

    D_80012884 = 0;
    D_800c76b0.flags &= ~0x20;
}

s32 func_80004c9c(s32 arg0) {
    extern void func_800888ec(s32, void *, s32);
    extern Entry4c9c *D_80012874;
    extern s32 D_800128a8;

    s32 buf[2];
    Entry4c9c *e = (Entry4c9c *)((u32)(arg0 * 8) + (u32)D_80012874);
    s32 base = D_800128a8 + e->off;
    s32 len = e->len;
    if (len == 0) return 0;
    if (len & 1) len++;
    func_800888ec(base + len, buf, 8);
    return buf[1];
}

s32 func_80004cfc(s32 arg0, void *arg1) {
    extern u32 D_800128a8;
    extern FileEntry *D_80012874;
    extern void func_800888ec(u32, void *, s32);

    u8 ctx[0x58];
    u16 hdr[4];
    s32 size;
    s32 off;
    u32 base;

    func_800044f0(ctx);
    if (arg0 == 0xFFFF || arg0 == -1 || (size = D_80012874[arg0].size) == 0) {
        func_80004594(ctx, 2);
        return 0;
    }
    off = D_80012874[arg0].off;
    base = D_800128a8;
    if (off < 0) {
        RE2_BREAK0();
    }
    base += off;
    if (size & 1) {
        size++;
    }
    func_800888ec(base + size, hdr, 8);
    switch ((s16)(hdr[0] - 1)) {
        case 0:
            func_800888ec(base, arg1, size);
            size = D_80012874[arg0].size;
            break;
        case 1:
            func_800888ec(base, D_8010b6f8, size);
            size = func_80004fb4(arg1, D_8010b6f8);
            break;
        case 3:
            func_800888ec(base, D_8010b6f8, size);
            size = func_80005074(arg1, D_8010b6f8);
            break;
        case 7:
            func_800888ec(base, D_8010b6f8, size);
            size = func_80005134(arg1, D_8010b6f8);
            break;
        case 15:
            size = func_800045dc(ctx, base, arg1, D_80012874[arg0].size);
            break;
    }
    func_80004594(ctx, 2);
    return size;
}
