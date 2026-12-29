typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;

typedef struct {
    u8 pad0[8];
    u16 f8;
    u16 fA;
    u8 padC[4];
} Vtx341f4;

typedef struct {
    u8 pad0[8];
    s32 f8;
} Mat341f4;

typedef struct {
    Vtx341f4 *f0;
    s32 f4;
    Mat341f4 *f8;
    s16 fC;
    s16 fE;
} Ent341f4;

typedef struct {
    s32 f0;
    Ent341f4 *f4;
} Sub341f4;

typedef struct {
    u8 pad0[0xC8];
    Sub341f4 *fC8;
} Arg341f4;

void func_800341f4(Arg341f4 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg3 >= 0) {
        Sub341f4 *s = arg0->fC8;
        Ent341f4 *e = s->f4;
        s32 cnt = s->f0;
        for (;;) {
            cnt--;
            if (cnt == -1) {
                return;
            }
            if (e->f8->f8 == arg3) {
                s32 n = e->fE;
                Vtx341f4 *v = e->f0;
                while (--n != -1) {
                    v->f8 += arg1 << 8;
                    v->fA += arg2 << 8;
                    v++;
                }
            }
            e++;
        }
    }
}
