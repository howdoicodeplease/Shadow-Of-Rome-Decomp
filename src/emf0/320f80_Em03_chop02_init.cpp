// Em03_chop02_init  0x320f80  (304 B)  from emf0.cpp
// Chop init: rotates mB2 by +1024, applies the shared
// (rng<<1 + rng>>31 + 1) ^ 0x873ca9e5 jitter, resolves the base
// direction via Dir_base_get, calls com_damage_init(p,52,flag,0,-1,0),
// stores mB2/m306=300/m46e, then seeds (when m11 == 0) the blood-neck vector
// {16,0,2,1} with id 337.  Verified byte-exact.

extern unsigned int g_rng;

class classEMNPC_CORE {
public:
    char pad[0x1000];
};

extern "C" int Dir_base_get__FPA4_fi(void *, int);
extern "C" void com_damage_init__14classCHARACTERFiiiiSc(void *, int, int,
                                                         int, int, signed char);
extern "C" void Set_blood_neck__FP14classCHARACTERPfUiUi(void *, float *,
                                                         unsigned int,
                                                         unsigned int);
extern "C" void Set_blood_neck2__FP14classCHARACTERPfUiUi(void *, float *,
                                                          unsigned int,
                                                          unsigned int);

void Em03_chop02_init(classEMNPC_CORE *p)
{
    unsigned char *q = (unsigned char *)p;
    short angle = (short)((*(short *)(q + 0xb2) + 1024) & 0xfff);
    unsigned int rng = g_rng;
    rng = ((rng << 1) + (rng >> 31) + 1) ^ 0x873ca9e5u;
    g_rng = rng;
    short jitter = (short)(((rng & 0x3f) - 31) << 4);
    short dir = (short)(angle + jitter);
    int flag = Dir_base_get__FPA4_fi(*(void **)(q + 0xe0), dir) ^ 1;
    com_damage_init__14classCHARACTERFiiiiSc(p, 52, flag, 0, -1, 0);
    *(short *)(q + 0xb2) = (short)(dir + (flag ? 0 : 2048));
    *(short *)(q + 0x306) = 300;
    q[0x46e] = 0;
    float vec[4];
    vec[0] = 16.0f;
    vec[1] = 0.0f;
    vec[2] = 2.0f;
    vec[3] = 1.0f;
    if (q[0x11] == 0) {
        Set_blood_neck__FP14classCHARACTERPfUiUi(p, vec, 90, 337);
        Set_blood_neck2__FP14classCHARACTERPfUiUi(p, vec, 90, 337);
    }
}
