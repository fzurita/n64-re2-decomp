typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 pad00[0xA];
    s16 f0A;
    void *f0C;
    u8 pad10[4];
} Spr; /* size 0x14 */

typedef struct {
    u8 u, v, w, h;
} UVWH;

typedef struct {
    u8 u, v, w, h;
    u8 pad[0xC];
} Entry16;

typedef struct {
    Entry16 *ptr;
    u8 cnt;
    u8 pad[3];
} Table8;

extern void func_8004786c(Spr *, s32, s32, s32);
extern void func_800478ac(Spr *, u16, u16);
extern void func_800479bc(Spr *, u16, u16);
extern void func_80047b04(Spr *, s32);
extern void func_80090b3c(void);
extern u8 *D_800c52dc;
extern u8 D_8012bfb2;
extern s32 D_8012f584;
extern s32 D_8012f5a0;
extern UVWH D_8012fa10[2];
extern Table8 D_80130cb4[];

void func_80090e10(void) {
    s32 idx = D_8012bfb2;
    Spr *p = (Spr *)(D_800c52dc + 0x40800);
    s32 i, j;

    for (j = 2; j != 0; j--) {
        func_80047b04(p, 0);
        func_8004786c(p, 0x80, 0x80, 0x80);
        func_800478ac(p, 0, 0);
        func_800479bc(p, 12, 12);
        p->f0C = &D_8012f584;
        p->f0A = 32;
        p++;
    }
    for (i = 2; i != 0; ) {
        i--;
        for (j = 2; j != 0; j--) {
            func_80047b04(p, 1);
            func_8004786c(p, 0x80, 0x80, 0x80);
            func_800478ac(p, i * 14, 12);
            func_800479bc(p, 14, 12);
            p->f0C = &D_8012f584;
            p->f0A = 64;
            p++;
        }
    }
    for (i = 2; i != 0; ) {
        i--;
        for (j = 2; j != 0; j--) {
            func_80047b04(p, 1);
            func_8004786c(p, 0x80, 0x80, 0x80);
            func_800478ac(p, D_8012fa10[i].u, D_8012fa10[i].v);
            func_800479bc(p, D_8012fa10[i].w, D_8012fa10[i].h);
            p->f0C = &D_8012f5a0;
            p->f0A = 0;
            p++;
        }
    }
    {
        Entry16 *tbl = D_80130cb4[idx].ptr;
        s32 cnt = D_80130cb4[idx].cnt;
        do {
            cnt--;
            for (j = 2; j != 0; j--) {
                func_80047b04(p, 1);
                func_8004786c(p, 0x80, 0x80, 0x80);
                func_800478ac(p, tbl[cnt].u, tbl[cnt].v);
                func_800479bc(p, tbl[cnt].w, tbl[cnt].h);
                p->f0C = &D_8012f5a0;
                p->f0A = 32;
                p++;
            }
        } while (cnt != 0);
    }
    func_80090b3c();
}
