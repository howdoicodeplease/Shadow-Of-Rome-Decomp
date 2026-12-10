extern "C" int FUN_001548d0(void *, float *, int);
extern "C" int FUN_001547a0(void *, unsigned int, float *, float *);
extern "C" void FUN_002703a0(void *);

class classWEAPON {
public:
    unsigned char pad0[0x94];
    float m94;
    unsigned char pad1[0x399 - 0x98];
    signed char m399;
    unsigned char pad2[0x3f0 - 0x39a];
    float m3f0[4];
    unsigned char pad3[0x4bc - 0x400];
    int m4bc;
};

void Wp0f_after_prog(classWEAPON* w)
{
    if (*(int *)0x4ea170 & 0x00400000) {
        return;
    }
    if (w->m399 != 6) {
        return;
    }
    float v2[4];
    float v1[4];
    int r = FUN_001548d0(w->m3f0, v1, 4);
    w->m4bc = r;
    if (r != 0) {
        FUN_002703a0(w);
    } else {
        if (FUN_001547a0(w->m3f0, 14, v2, v1) != 0) {
            w->m94 = v2[1];
            FUN_002703a0(w);
        }
    }
}
