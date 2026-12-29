typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 flags;
    u8 pad[0x1B];
} Entry4FC44;

typedef struct {
    Entry4FC44 entries[0x1E];
    u8 pad_348[2];
    u8 count;
} Table4FC44;

typedef struct {
    u8 pad[0x18538];
    u8 val_18538;
} SysC76B0;

extern Table4FC44 D_8010bc34;
extern SysC76B0 D_800c76b0;
extern void func_8004fd1c(void *, void *, s32);
extern void func_8004fea4(void *, void *, s32);

void func_8004fc44(void) {
    u32 i;
    Entry4FC44 *p;
    u32 count;
    s32 off;

    count = D_8010bc34.count;
    if (count != 0) {
        off = D_800c76b0.val_18538 * 8 + 8;
        p = D_8010bc34.entries;
        i = 0;
        do {
            void *a1 = (u8 *)p + off;
            if (p->flags & 0x80) {
                func_8004fd1c(p, a1, p->flags & ~0x80);
            } else if (p->flags & 0x40) {
                func_8004fea4(p, a1, p->flags & ~0x40);
            }
            p++;
            i++;
        } while (i < count);
    }
}
