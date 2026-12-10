// Recovered from om9d.cpp: om9d_efc_set at 0x386040, 336 bytes.
// exact

#ifndef RECOVERED_OM9D_EFC_SET_CPP
#define RECOVERED_OM9D_EFC_SET_CPP

// om9d_efc_set (0x386040): every 1000 frames spawns the om9d effect,
// picked by the object's model kind.

class classEFFECT;

class classOBJ_MODEL {
public:
    unsigned char _pad_0[2];
    unsigned char mKind;                // +0x02
    unsigned char _pad_3[0x272 - 3];
    short mEfc_timer;                   // +0x272
};

class classOM : public classOBJ_MODEL {
};

classEFFECT *Set_all_tbl_efc_obj(unsigned short, classOBJ_MODEL *, float *, unsigned char, unsigned char, unsigned int);

void om9d_efc_set(classOM *pOm)
{
    float pos[4];

    if (--pOm->mEfc_timer != 0)
        return;
    pOm->mEfc_timer = 1000;
    switch (pOm->mKind) {
    case 170:
        pos[0] = 113.5f;
        pos[1] = 0.0f;
        pos[2] = 0.0f;
        pos[3] = 1.0f;
        Set_all_tbl_efc_obj(66, pOm, pos, 0, 9, 0x108000);
        pos[0] = -113.5f;
        Set_all_tbl_efc_obj(66, pOm, pos, 0, 9, 0x108000);
        break;
    case 155:
    case 145:
        pos[0] = 0.0f;
        pos[1] = 0.0f;
        pos[2] = 0.0f;
        pos[3] = 1.0f;
        Set_all_tbl_efc_obj(66, pOm, pos, 0, 9, 0x108000);
        break;
    default:
        pos[0] = 125.0f;
        pos[1] = 0.0f;
        pos[2] = 0.0f;
        pos[3] = 1.0f;
        Set_all_tbl_efc_obj(65, pOm, pos, 0, 9, 0x108000);
        break;
    }
}

#endif
