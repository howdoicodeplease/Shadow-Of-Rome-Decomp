// Recovered from c_emnpc_core.cpp: Emnpc_damage_blood_set at 0x24b360, 552 bytes.

#ifndef RECOVERED_EMNPC_DAMAGE_BLOOD_SET_CPP
#define RECOVERED_EMNPC_DAMAGE_BLOOD_SET_CPP

class classCHARACTER;
class classWEAPON;
class classEMNPC_CORE {
public:
    char pad0[0x90];
    float m90[4];
};
struct HIT_WORK {
    char pad0[0x88];
    classWEAPON *pWep;
};

extern unsigned char DAT_004be2fd;

void se_call(unsigned int id, unsigned int owner, float *pos, unsigned int prm, signed char vol, unsigned char flag);
void Set_SOR_blood(classCHARACTER *pCh, classWEAPON *pWep, unsigned int type, float *pos, unsigned short no);

static inline void em_blood_set(classEMNPC_CORE *pEm, HIT_WORK *pHit_wk)
{
    if (DAT_004be2fd == 1) {
        Set_SOR_blood((classCHARACTER *)pEm, pHit_wk->pWep, 0x601250, 0, 0xffff);
    } else {
        Set_SOR_blood((classCHARACTER *)pEm, pHit_wk->pWep, 0, 0, 0xffff);
    }
}

void Emnpc_damage_blood_set(classEMNPC_CORE *pEm, HIT_WORK *pHit_wk, int type)
{
    switch (type) {
    case 0:
        Set_SOR_blood((classCHARACTER *)pEm, pHit_wk->pWep, 24, 0, 0xffff);
        se_call(0x2000400, (unsigned int)pEm, pEm->m90, 0, 0, 0);
        break;
    case 1:
        em_blood_set(pEm, pHit_wk);
        se_call(0x2000400, (unsigned int)pEm, pEm->m90, 0, 0, 0);
        break;
    case 2:
        em_blood_set(pEm, pHit_wk);
        se_call(0x1000400, (unsigned int)pEm, pEm->m90, 0, 0, 0);
        break;
    case 3:
        em_blood_set(pEm, pHit_wk);
        se_call(0x400, (unsigned int)pEm, pEm->m90, 0, 0, 0);
        break;
    case 4:
        Set_SOR_blood((classCHARACTER *)pEm, pHit_wk->pWep, 0, 0, 0xffff);
        se_call(0x400, (unsigned int)pEm, pEm->m90, 0, 0, 0);
        break;
    }
}

#endif
