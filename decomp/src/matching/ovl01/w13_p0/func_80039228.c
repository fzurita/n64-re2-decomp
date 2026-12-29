typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 f00;
    u8 f01;
    u8 pad02[0x16];
    u16 f18;
    u8 f1A;
    u8 pad1B;
    u8 f1C;
    u8 pad1D[0x5F];
} Obj7C;

typedef struct {
    u8 pad0[0x19A60];
    u32 f19A60;
} G800c76b0;

extern void func_8003954c(s32);
extern G800c76b0 D_800c76b0;
extern void (*D_800eb9b0[])(void);
extern Obj7C *D_800ebb94;
extern Obj7C D_800ebda8[96];

void func_80039228(void) {
    Obj7C *start = D_800ebda8;
    Obj7C *end = start + 96;

    if (D_800c76b0.f19A60 & 0x10000000) {
        D_800ebb94 = start;
        do {
            u8 t = D_800ebb94->f1C;
            if (t == 0x1A || t == 0x1C || t == 0x28 || t == 0x15 || t == 0x16) {
                Obj7C *p = D_800ebb94;
                if (p->f18 & 0x8000) {
                    if (p->f1A != 0 && D_800ebda8[p->f1A].f18 == 0) {
                        p->f01 = 0;
                        p->f00 = 0;
                        p->f18 = 0;
                    }
                    D_800eb9b0[D_800ebb94->f00]();
                }
            }
        } while (++D_800ebb94 < end);
        D_800ebb94 = start;
        do {
            u8 t = D_800ebb94->f1C;
            if (t == 0x1A || t == 0x1C || t == 0x28 || t == 0x15 || t == 0x16) {
                Obj7C *p = D_800ebb94;
                if (p->f18 & 0x4000) {
                    p->f18 = 0xA003;
                    D_800eb9b0[p->f00]();
                }
                if (D_800ebb94->f18 & 0x8000) {
                    func_8003954c(0);
                }
            }
        } while (++D_800ebb94 < end);
    } else {
        D_800ebb94 = start;
        do {
            Obj7C *p = D_800ebb94;
            if (p->f18 & 0x8000) {
                if (p->f1A != 0 && D_800ebda8[p->f1A].f18 == 0) {
                    p->f01 = 0;
                    p->f00 = 0;
                    p->f18 = 0;
                }
                D_800eb9b0[D_800ebb94->f00]();
            }
        } while (++D_800ebb94 < end);
        D_800ebb94 = start;
        do {
            Obj7C *p = D_800ebb94;
            if (p->f18 & 0x4000) {
                p->f18 = 0xA003;
                D_800eb9b0[p->f00]();
            }
            if (D_800ebb94->f18 & 0x8000) {
                func_8003954c(0);
            }
        } while (++D_800ebb94 < end);
    }
}
