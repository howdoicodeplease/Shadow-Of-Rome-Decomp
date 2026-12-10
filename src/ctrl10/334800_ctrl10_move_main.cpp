// Recovered from ctrl10.cpp: ctrl10_move_main at 0x334800, 300 bytes.
// ctrl10_move_main: weapon OM joint reset loops (CTRL10_FREE from DWARF)

#ifndef RECOVERED_CTRL10_MOVE_MAIN_CPP
#define RECOVERED_CTRL10_MOVE_MAIN_CPP

class _JNT_WK {
public:
    char pad0[0xc0];
    short mRot[3];
    char padc6[0xe0 - 0xc6];
};

class classOM {
public:
    char pad0[9];
    unsigned char mType;
    char pada[0xb0 - 10];
    short mB0;
    short mB2;
    char padb4[0xba - 0xb4];
    unsigned short mJnt_num;
    char padbc[0xd0 - 0xbc];
    _JNT_WK *mpJnt;
};

class CTRL10_FREE {
public:
    classOM *pWep_om[3];
    classOM *pWep_om_now;
};

class classCTRL {
public:
    char pad0[22];
    unsigned char mRno2;
    char pad17[944 - 23];
    int mFree[32];
};

void Om_jnt_make_matrix(_JNT_WK *);

void ctrl10_move_main(classCTRL *pCtrl)
{
    CTRL10_FREE *pCf;
    classOM *pOm;
    _JNT_WK *pJnt;

    pCf = (CTRL10_FREE *)pCtrl->mFree;
    switch (pCtrl->mRno2) {
    case 0:
    case 1:
        {
            int i;
            for (i = 0; i < 3; i++) {
                pOm = pCf->pWep_om[i];
                if (pOm && pOm->mType == 5) {
                    int j;
                    for (j = 0; j < pOm->mJnt_num; j++) {
                        pJnt = &pOm->mpJnt[j];
                        pJnt->mRot[0] = 384;
                        pJnt->mRot[1] = 128;
                        pJnt->mRot[2] = 0;
                        Om_jnt_make_matrix(pJnt);
                    }
                }
            }
        }
        {
            int i;
            for (i = 0; i < 3; i++) {
                pOm = pCf->pWep_om[i];
                if (pOm) {
                    pOm->mB0 += 7;
                    pOm->mB2 += 16;
                }
            }
        }
        break;
    }
}

#endif
