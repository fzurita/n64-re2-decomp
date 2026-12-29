typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 id;
    u8 qty;
    u8 pad[2];
} Slot;

typedef struct {
    u8 pad00[0x398];
    Slot inv[11];
    Slot box[64];
} Ovl07Dat;

extern Ovl07Dat ovl07_D_80171e80;

s32 ovl07_801707d8(u8 arg0) {
    s32 i;
    u8 id;

    i = 11;
    do {
        i--;
        id = ovl07_D_80171e80.inv[i].id;
        if (id == arg0 && ((id != 17 && id != 15) || ovl07_D_80171e80.inv[i].qty == 255)) {
            return ++i;
        }
    } while (i != 0);
    i = 64;
    do {
        i--;
        id = ovl07_D_80171e80.box[i].id;
        if (id == arg0 && ((id != 17 && id != 15) || ovl07_D_80171e80.box[i].qty == 255)) {
            return (++i) << 16;
        }
    } while (i != 0);
    return 0;
}
