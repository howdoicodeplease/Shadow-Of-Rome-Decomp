// Recovered from com_damage.cpp: Com_damage_guard_efc_set(classCHARACTER*, int)
// at 0x1bbda0, 360 bytes.

#ifndef RECOVERED_COM_DAMAGE_GUARD_EFC_SET_INT_CPP
#define RECOVERED_COM_DAMAGE_GUARD_EFC_SET_INT_CPP

class classMOTION {
public:
    char pad0[0x30];
    float m30;
    float m34;
    float m38;
    char pad1[0xf0 - 0x3c];
    float mF0;
    float mF4;
    float mF8;
};
class classWEAPON {
public:
    char pad0[0xe0];
    classMOTION *mE0;
};
class classCHARACTER {
public:
    char pad0[0x51c];
    classWEAPON *m51c;
    classWEAPON *m520;
};

extern "C" unsigned long long guard_material_get(classCHARACTER *, int);
extern "C" void guard_efc_set5(classCHARACTER *, classWEAPON *, float *,
                               unsigned long long, int);

void Com_damage_guard_efc_set(classCHARACTER *pCom, int direction)
{
    classWEAPON *weapon = pCom->m51c;
    classWEAPON *weapon2 = pCom->m520;
    unsigned long long material = guard_material_get(pCom, direction);
    switch (material) {
    case 1ULL << 32:
    case 5ULL << 32: {
        float vec[4];
        vec[0] = (weapon->mE0->m30 + weapon->mE0->mF0) / 2.0f;
        vec[1] = (weapon->mE0->m34 + weapon->mE0->mF4) / 2.0f;
        vec[2] = (weapon->mE0->m38 + weapon->mE0->mF8) / 2.0f;
        vec[3] = 1.0f;
        guard_efc_set5(pCom, weapon, vec, material, 0);
        break;
    }
    case 2ULL << 32:
        guard_efc_set5(pCom, weapon, 0, material, 0);
        break;
    case 3ULL << 32:
        guard_efc_set5(pCom, 0, 0, material, 0);
        break;
    case 4ULL << 32:
        guard_efc_set5(pCom, weapon2, (float *)((char *)weapon2 + 0x90),
                       material, 0);
        break;
    }
}

#endif
