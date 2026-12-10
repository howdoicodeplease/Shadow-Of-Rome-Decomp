// Recovered from c_efc0c.cpp: efc0c00_throw_weapon_sight at 0x1cfaa0, 572 bytes.

#ifndef RECOVERED_EFC0C00_THROW_WEAPON_SIGHT_CPP
#define RECOVERED_EFC0C00_THROW_WEAPON_SIGHT_CPP

class classOBJ_MODEL;
class classWEAPON;
class classCHARACTER {
public:
    char pad0[0x20];
    unsigned long m20;
    char pad1[0x518 - 0x28];
    classOBJ_MODEL *m518;
    classWEAPON *m51c;
    classWEAPON *m520;
    void *weapon_throw_search(void);
    int weapon_throw_spd_set(classOBJ_MODEL *pObj, classWEAPON *pWep, float *pSpd, float *pPos);
};

extern classCHARACTER *DAT_004e6e60;
extern signed char DAT_004e6e70;
extern unsigned int DAT_004ea170;
extern unsigned int DAT_004bd318;

class classEFC0C {
public:
    char pad0[0x10];
    unsigned short m10;
    char pad1[0x18 - 0x12];
    int *mpAnm;
    int *mpCur;
    char pad2[0x2a - 0x20];
    unsigned char m2a;
    char pad3[0x94 - 0x2b];
    int m94;
    int m98;
    int m9c;
    int ma0;
    void anm_set(int no)
    {
        mpCur = mpAnm + mpAnm[no];
        m2a = ((unsigned char *)mpCur)[2];
    }
    void efc0c00_throw_weapon_sight();
};

void classEFC0C::efc0c00_throw_weapon_sight()
{
    int flag;

    if ((DAT_004e6e60->m20 & 0x8000000) && DAT_004e6e70 == 1) {
        if (ma0 == 0) {
            ma0 = 1;
            m10 |= 1;
        } else if (!(DAT_004ea170 & 0x80000000) && (DAT_004bd318 & 0x100000)) {
            m10 ^= 1;
        }
        flag = 0;
        if (DAT_004e6e60->weapon_throw_search()) {
            if (m98) {
                if (DAT_004e6e60->m51c && DAT_004e6e60->weapon_throw_spd_set(DAT_004e6e60->m518, DAT_004e6e60->m51c, 0, 0) >= 0) {
                    flag = 1;
                }
            } else {
                if (DAT_004e6e60->m520 && DAT_004e6e60->weapon_throw_spd_set(DAT_004e6e60->m518, DAT_004e6e60->m520, 0, 0) >= 0) {
                    flag = 1;
                }
            }
        }
        if (flag) {
            if (m94 == 0) {
                m94 = 1;
                anm_set(m9c + 3 + m98 * 3);
            }
        } else if (m94) {
            m94 = 0;
            anm_set(m9c + 4 + m98 * 3);
        }
    } else {
        m94 = 0;
        ma0 = 0;
        mpCur = mpAnm + mpAnm[m9c + m98 * 3 + 2];
        m2a = ((unsigned char *)mpCur)[2];
        m10 &= ~1;
    }
}

#endif
