// Recovered from com_damage.cpp: Com_damage_guard_efc_set at 0x1bbb10, 656 bytes.

#ifndef RECOVERED_COM_DAMAGE_GUARD_EFC_SET_CPP
#define RECOVERED_COM_DAMAGE_GUARD_EFC_SET_CPP

class classHIT {
public:
    char pad0[0xb8];
    unsigned long long mB8;
};
class classCHARACTER {
public:
    char pad0[0x430];
    classHIT mHit;
};
class classWEAPON {
public:
    char pad0[2];
    unsigned char m2;
};

extern "C" void *get_hit_work_adr__8classHITFi(void *, int);
extern "C" void Set_hit_particle__FPf(float *);
extern "C" void guard_se_call_main__14classCHARACTERFUcUc(
    classCHARACTER *, unsigned char, unsigned char);
extern "C" void Set_all_tbl_efc_pos__FUsUiPf(
    unsigned short, unsigned int, float *);
extern "C" void se_call__FUiUiPfUiScUc(
    unsigned int, unsigned int, float *, unsigned int, signed char,
    unsigned char);

void Com_damage_guard_efc_set(classCHARACTER *pCom, classWEAPON *weapon,
                              float *vec, unsigned long material, int index)
{
    unsigned long long hit =
        *(unsigned long long *)((char *)get_hit_work_adr__8classHITFi(
            &pCom->mHit, index) + 0xb8);
    unsigned long long kind = hit & (7ULL << 32);

    switch (material) {
    case 1ULL << 32:
        if (kind == (1ULL << 32) || kind == (4ULL << 32)) {
            Set_hit_particle__FPf(vec);
            guard_se_call_main__14classCHARACTERFUcUc(
                pCom, weapon->m2, 0);
            if ((*(unsigned long long *)((char *)get_hit_work_adr__8classHITFi(
                    &pCom->mHit, index) + 0xb8) & 2) != 0)
                se_call__FUiUiPfUiScUc(
                    0x2490b00, (unsigned int)pCom, vec, 0, 0, 0);
        }
        break;
    case 2ULL << 32:
        if (kind == (2ULL << 32) || kind == (3ULL << 32))
            guard_se_call_main__14classCHARACTERFUcUc(
                pCom, weapon->m2, 0);
        break;
    case 3ULL << 32:
        if (kind == (3ULL << 32))
            guard_se_call_main__14classCHARACTERFUcUc(pCom, 47, 0);
        break;
    case 4ULL << 32:
        Set_all_tbl_efc_pos__FUsUiPf(11, 1024, vec);
        guard_se_call_main__14classCHARACTERFUcUc(pCom, weapon->m2, 0);
        if ((*(unsigned long long *)((char *)get_hit_work_adr__8classHITFi(
                &pCom->mHit, index) + 0xb8) & 2) != 0)
            se_call__FUiUiPfUiScUc(
                0x2490b00, (unsigned int)pCom, vec, 0, 0, 0);
        break;
    case 5ULL << 32:
        if (kind == (1ULL << 32) || kind == (4ULL << 32)) {
            Set_all_tbl_efc_pos__FUsUiPf(10, 1024, vec);
            guard_se_call_main__14classCHARACTERFUcUc(
                pCom, weapon->m2, 0);
            if ((*(unsigned long long *)((char *)get_hit_work_adr__8classHITFi(
                    &pCom->mHit, index) + 0xb8) & 2) != 0)
                se_call__FUiUiPfUiScUc(
                    0x2490b00, (unsigned int)pCom, vec, 0, 0, 0);
        }
        else if (kind == (5ULL << 32)) {
            Set_all_tbl_efc_pos__FUsUiPf(11, 1024, vec);
            guard_se_call_main__14classCHARACTERFUcUc(
                pCom, weapon->m2, 0);
        }
        break;
    }
}

#endif
