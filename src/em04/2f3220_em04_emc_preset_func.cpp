// Recovered from em04.cpp: em04_emc_preset_func at 0x2f3220, 308 bytes.
// switch, absf inline

// em04_emc_preset_func at 0x2f3220, 308 bytes.

#ifndef RECOVERED_EM04_EMC_PRESET_FUNC_CPP
#define RECOVERED_EM04_EMC_PRESET_FUNC_CPP

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x90];
    float mPos[4];                  // +0x90
};

class classEM_CTRLCODE {
};

class classEM_CONTROLLER : public classEM_CTRLCODE {
public:
    unsigned char _pad_0[0x63c];
    signed char m63c;               // +0x63c
    unsigned char _pad_63d[3];
    classEMNPC_CORE *mpCtrl_env_class; // +0x640
};

extern unsigned int DAT_00552230;
extern "C" int Em01_preset(classEM_CTRLCODE *pEmc, int id, int arg0, int arg1, int arg2, int arg3);

static inline float absf(float f) { return f < 0.0f ? -f : f; }

int em04_emc_preset_func(classEM_CTRLCODE *pEmc, int id, int arg0, int arg1, int arg2, int arg3)
{
    classEM_CONTROLLER *pCtrl;
    classEMNPC_CORE *pEm;

    pCtrl = (classEM_CONTROLLER *)pEmc;
    pEm = pCtrl->mpCtrl_env_class;
    switch (id) {
    case 0:
        break;
    case 128:
        return Em01_preset(pEmc, id, arg0, arg1, arg2, arg3);
    case 240:
        if (pCtrl->m63c == 1) {
            if (absf(pEm->mPos[0] - 3304.0f) < 10000.0f) {
                if (absf(pEm->mPos[2] - 2834.0f) < 200.0f)
                    return 1;
            }
        }
        break;
    case 242:
        break;
    case 243:
        if (DAT_00552230 & 0x1000)
            return 1;
        break;
    }
    return 0;
}

#endif
