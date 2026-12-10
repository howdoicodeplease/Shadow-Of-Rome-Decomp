class classWORK_CORE;

class classADJ_OBJ {
public:
    char pad[0x40];
    void init(classWORK_CORE *, int, unsigned int);
    void work_set(float (*)[4], float (*)[4][4], float (*)[4]);
};

struct V4 {
    float f[4];
};

extern V4 DAT_004375c0;

class classOM {
public:
    char pad0[0x14];
    unsigned char m14;
    unsigned char m15;
    unsigned char m16;
    unsigned char m17;
    char pad1[0x270 - 0x18];
    short m270;
    char pad2[0x280 - 0x272];
    classADJ_OBJ mAdj;
};

void om07_init(classOM *p)
{
    p->m14 = 1;
    p->m15 = 1;
    p->m16 = 0;
    p->m17 = 0;
    p->m270 = 0;
    V4 v = DAT_004375c0;
    p->mAdj.init((classWORK_CORE *)p, 1, 4128);
    p->mAdj.work_set((float (*)[4])&v, 0, 0);
}
