// Recovered from em42.cpp: em42_damage_blood_set at 0x38e4c0, 448 bytes.
// em42_damage_blood_set

#ifndef RECOVERED_EM42_DAMAGE_BLOOD_SET_CPP
#define RECOVERED_EM42_DAMAGE_BLOOD_SET_CPP

class classWEAPON;

class classCHARACTER {
public:
    char pad0[0x90];
    float mPos[4];
};

class classEMNPC_CORE : public classCHARACTER {
};

struct HIT_WORK {
    char pad0[0x88];
    classWEAPON *pWep;
};

void Set_SOR_blood(classCHARACTER *, classWEAPON *, unsigned int, float *, unsigned short);
void se_call(unsigned int G_I_T_R, unsigned int dis_id, float *Fv, unsigned int flg, signed char Par0, unsigned char Par1);

void em42_damage_blood_set(classEMNPC_CORE *pEm, HIT_WORK *pHit_wk, int type, short hit_wk_no)
{
    switch (type) {
    case 0:
        Set_SOR_blood(pEm, pHit_wk->pWep, ((hit_wk_no & 0xf) << 16) | 0x18, 0, 0xffff);
        se_call(0x2000400, (unsigned int)pEm, pEm->mPos, 0, 0, 0);
        break;
    case 1:
        Set_SOR_blood(pEm, pHit_wk->pWep, ((hit_wk_no & 0xf) << 16), 0, 0xffff);
        se_call(0x2000400, (unsigned int)pEm, pEm->mPos, 0, 0, 0);
        break;
    case 2:
        Set_SOR_blood(pEm, pHit_wk->pWep, ((hit_wk_no & 0xf) << 16), 0, 0xffff);
        se_call(0x1000400, (unsigned int)pEm, pEm->mPos, 0, 0, 0);
        break;
    case 3:
        Set_SOR_blood(pEm, pHit_wk->pWep, ((hit_wk_no & 0xf) << 16), 0, 0xffff);
        se_call(0x400, (unsigned int)pEm, pEm->mPos, 0, 0, 0);
        break;
    case 4:
        Set_SOR_blood(pEm, pHit_wk->pWep, ((hit_wk_no & 0xf) << 16), 0, 0xffff);
        se_call(0x400, (unsigned int)pEm, pEm->mPos, 0, 0, 0);
        break;
    }
}

#endif
