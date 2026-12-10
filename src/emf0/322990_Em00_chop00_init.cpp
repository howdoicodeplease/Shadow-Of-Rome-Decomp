// Recovered from emf0.cpp: Em00_chop00_init at 0x322990, 304 bytes.
// Em00_chop00_init matched (group2)

#ifndef RECOVERED_EM00_CHOP00_INIT_CPP
#define RECOVERED_EM00_CHOP00_INIT_CPP

// Em00_chop00_init at 0x322990 (304 bytes, emf0.cpp).

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x90];
    float mPos_x;              // +0x90
    float _pad_94;
    float mPos_z;              // +0x98
    unsigned char _pad_9c[0xb2 - 0x9c];
    short mDir;                // +0xb2
    unsigned char _pad_b4[0xe0 - 0xb4];
    void * mpBase;             // +0xe0
    unsigned char _pad_e4[0x306 - 0xe4];
    short m306;                // +0x306
    unsigned char _pad_308[0x46e - 0x308];
    unsigned char m46e;        // +0x46e
    unsigned char _pad_46f[0x6dc - 0x46f];
    void (*mpDead_reaction)(void); // +0x6dc
};

extern unsigned int DAT_004ec270;
extern float DAT_004c8b40;
extern float DAT_004c8b48;

#define RAND_STEP() (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

extern "C" short Dir_get(float, float, float, float);
extern "C" int Dir_base_get(void *, int);
extern "C" void com_damage_init(void *, int, int, int, int, signed char);
extern "C" unsigned int Set_blood_neck(void *, float *, unsigned int, unsigned int);
extern "C" unsigned int Set_blood_neck2(void *, float *, unsigned int, unsigned int);
extern "C" void emf000_dead_reaction_set(void);

void Em00_chop00_init(classEMNPC_CORE * pEm)
{
    short dir;
    int flag;
    float vec[4];

    dir = Dir_get(pEm->mPos_x, pEm->mPos_z, DAT_004c8b40, DAT_004c8b48);
    dir += (short)(((RAND_STEP() & 0x3f) - 31) << 5);
    flag = Dir_base_get(pEm->mpBase, dir) ^ 1;
    com_damage_init(pEm, 36, flag, 0, -1, 0);
    pEm->mDir = dir + (flag ? 0 : 2048);
    pEm->m306 = 200;
    pEm->m46e = 0;
    vec[0] = 0.0f;
    vec[1] = 0.0f;
    vec[2] = 0.0f;
    vec[3] = 1.0f;
    Set_blood_neck(pEm, vec, 90, 265);
    Set_blood_neck2(pEm, vec, 90, 265);
}

#endif
