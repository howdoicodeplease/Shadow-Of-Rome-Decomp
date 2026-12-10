// Recovered from c_character.cpp: weapon_blow_auto_set at 0x1b7ba0, 608 bytes.
// group3 clean C

#ifndef RECOVERED_WEAPON_BLOW_AUTO_SET_CPP
#define RECOVERED_WEAPON_BLOW_AUTO_SET_CPP

class classOBJ_MODEL;

class classWEAPON {
public:
    char pad0[0xb2];
    short mDir;
    char pad1[0x4e8 - 0xb4];
    unsigned long m4e8;
    int throw_param_set(int, classOBJ_MODEL *);
};

class classCHARACTER {
public:
    char pad0[0x30];
    unsigned long m30;
    char pad1[0x90 - 0x38];
    float mPos[4];
    char pad1a[0xb2 - 0xa0];
    short mDir;
    char pad1b[0x478 - 0xb4];
    classCHARACTER *mpTarget;
    char pad2[0x51c - 0x47c];
    classWEAPON *mp51c;
    classWEAPON *mp520;
    void weapon_blow_auto_set(int dmg_dir);
};

extern unsigned int DAT_004ec270;
short Dir_get(float, float, float, float);

#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + ((unsigned int)DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5)

void classCHARACTER::weapon_blow_auto_set(int dmg_dir)
{
    int done = 0;
    classWEAPON *p51c = mp51c;
    classWEAPON *p520 = mp520;
    int r;

    if (!p51c && !p520) return;
    {
        do {

            if ((RAND_STEP() & 0xf) < 11) {
                if (p51c) {
                    classWEAPON *pW = mp51c;
                    if (pW) {
                        if (mpTarget)
                        pW->mDir = Dir_get(mpTarget->mPos[0], mpTarget->mPos[2], mPos[0], mPos[2]);
                    else
                        pW->mDir = mDir + ((RAND_STEP() & 0x3ff) - 0x1ff) + ((dmg_dir & 1) ^ 1) * 0x800;
                        if (mp51c->m4e8 & 3)
                        r = mp51c->throw_param_set(-1, 0);
                        else
                        r = mp51c->throw_param_set(2, 0);
                        if (r)
                            m30 |= 0x100;
                    }
                    done = 1;
                }
            } else if (p520) {
                classWEAPON *pW = mp520;
                if (pW) {
                    if (mpTarget)
                        pW->mDir = Dir_get(mpTarget->mPos[0], mpTarget->mPos[2], mPos[0], mPos[2]);
                    else
                        pW->mDir = mDir + ((RAND_STEP() & 0x3ff) - 0x1ff) + ((dmg_dir & 1) ^ 1) * 0x800;
                    if (mp520->m4e8 & 3)
                    r = mp520->throw_param_set(-1, 0);
                    else
                    r = mp520->throw_param_set(2, 0);
                    if (r)
                        m30 |= 0x100;
                }
                done = 1;
            }
        } while (!done);
    }
}

#endif
