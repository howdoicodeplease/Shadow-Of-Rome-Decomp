// Recovered from c_water_ctrl.cpp: create at 0x361ae0, 244 bytes.
// small thread: classWATER_CTRL::create (pSurf local not in DWARF)

#ifndef RECOVERED_CREATE_CPP
#define RECOVERED_CREATE_CPP

// classWATER_CTRL::create  0x361ae0  (244 bytes)  from c_water_ctrl.cpp
// Takes the first free of the 16 water slots: allocates and clears its
// work, creates the water surface, stores the half extents of the surface bounds and
// builds the mesh. Returns the new work, or 0 when every slot is in use.

class classHEAP {
public:
    unsigned int *malloc(unsigned int size, int align);
};

struct WATER_SURFACE {
    unsigned char _pad_0[4];
    float mMin_x; // +0x4
    float mMin_z; // +0x8
    float mMax_x; // +0xc
    float mMax_z; // +0x10
};

class classWATER {
public:
    WATER_SURFACE *create_water(void);
};

struct WATER_CTRL_WORK {
    WATER_SURFACE *mpWater;      // +0x0
    unsigned char mType;         // +0x4
    unsigned char _pad_5[0x14 - 0x5];
    float mHalf_w;               // +0x14
    float mHalf_d;               // +0x18
};

typedef WATER_CTRL_WORK WATER_CTRL_INFO;

class classWATER_CTRL {
public:
    WATER_CTRL_WORK *mpWork[16]; // +0x0
    void update_mesh(WATER_CTRL_WORK *pWork);
    WATER_CTRL_INFO *create(void);
};

extern classHEAP DAT_004bd6c0;
extern classWATER DAT_005558a0;

extern "C" void memset(void *, int, unsigned int);

WATER_CTRL_INFO *classWATER_CTRL::create(void)
{
    unsigned int i;
    WATER_SURFACE *pSurf;

    for (i = 0; i < 16; i++) {
        if (mpWork[i] == 0) {
            mpWork[i] = (WATER_CTRL_WORK *)DAT_004bd6c0.malloc(644, 16);
            memset(mpWork[i], 0, 644);
            mpWork[i]->mpWater = DAT_005558a0.create_water();
            pSurf = mpWork[i]->mpWater;
            mpWork[i]->mType = 2;
            mpWork[i]->mHalf_w = 0.5f * (pSurf->mMax_x - pSurf->mMin_x);
            mpWork[i]->mHalf_d = 0.5f * (pSurf->mMax_z - pSurf->mMin_z);
            update_mesh(mpWork[i]);
            return mpWork[i];
        }
    }
    return 0;
}

#endif
