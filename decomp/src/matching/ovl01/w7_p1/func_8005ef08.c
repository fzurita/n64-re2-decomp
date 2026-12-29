typedef unsigned char u8;
typedef short s16;
typedef int s32;

typedef struct {
    u8 pad0[0x66];
    s16 f66;
    u8 pad68[0x181];
    u8 f1E9;
    u8 pad1EA[0x4A];
    s32 f234;
} Arg5ef08;

extern void func_80037780(s32, s32, s32, s16 *);

void func_8005ef08(Arg5ef08 *arg0) {
    s16 vec[3];

    if (arg0->f1E9 == 1) {
        s32 base = arg0->f234 + 0x1060;
        vec[0] = 0;
        vec[1] = 0x44C;
        vec[2] = 0;
        func_80037780(0x01002000, 0, base, vec);
        func_80037780(0x020D1000, arg0->f66, base, vec);
        func_80037780(0x030A1A00, 0, base, vec);
        vec[0] = 0x12C;
        vec[1] = -0x384;
        func_80037780(0x030A1500, 0, base, vec);
    }
}
