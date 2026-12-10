// Em43_init  0x36a0d0  (212 B)  from em43.cpp
// EMF43 initialiser.  Human_init first, then six function pointers at
// +0x698/+0x69c/+0x6c8/+0x6a0/+0x6d0/+0x6dc (0x369f30, 0x364a90, 0x364af0,
// 0x364750, 0x3642f0, 0x3644d0), OR 0x1041000a into +0x710, set +0x720 =
// 0x08000000, clear +0x71e, OR 0x48 into m21c+0x34, seed +0x15..+0x17 to
// 1/0/0, call motion f2(0x1e01,80), then frame_add_set(0x100,0).
//
// The first pointer is 0x369f30 (lui 0x37 + negative addiu), not 0x379f30.
// Verified byte-exact.

class classMOTION_SPLINE {
public:
    virtual void f0();
    virtual int f1(int);
    virtual void f2(int, int);
    void frame_add_set(int, unsigned int);
};

class classEMNPC_CORE {
public:
    char pad[0x1000];
};

extern char g_em43_fn_698;
extern char g_em43_fn_69c;
extern char g_em43_fn_6c8;
extern char g_em43_fn_6a0;
extern char g_em43_fn_6d0;
extern char g_em43_fn_6dc;
extern "C" void Human_init(void *);

void Em43_init(classEMNPC_CORE *p)
{
    char *q = (char *)p;
    Human_init(p);
    *(void **)(q + 0x698) = &g_em43_fn_698;
    *(void **)(q + 0x69c) = &g_em43_fn_69c;
    *(void **)(q + 0x6c8) = &g_em43_fn_6c8;
    *(void **)(q + 0x6a0) = &g_em43_fn_6a0;
    *(void **)(q + 0x6d0) = &g_em43_fn_6d0;
    *(void **)(q + 0x6dc) = &g_em43_fn_6dc;
    *(int *)(q + 0x710) |= 0x1041000a;
    *(int *)(q + 0x720) = 0x08000000;
    q[0x71e] = 0;
    *(unsigned int *)((char *)*(void **)(q + 0x21c) + 0x34) |= 0x48;
    q[0x15] = 1;
    q[0x16] = 0;
    q[0x17] = 0;
    (*(classMOTION_SPLINE **)(q + 0x21c))->f2(0x1e01, 80);
    (*(classMOTION_SPLINE **)(q + 0x21c))->frame_add_set(0x100, 0);
}
