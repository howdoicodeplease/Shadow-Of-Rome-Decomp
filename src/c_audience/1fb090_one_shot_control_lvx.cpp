// Recovered from c_audience.cpp: one_shot_control_lvx at 0x1fb090, 360 bytes.
// classAUDIENCE::one_shot_control_lvx: combo level SE (AUD_LEVEL_TBL from DWARF)

#ifndef RECOVERED_ONE_SHOT_CONTROL_LVX_CPP
#define RECOVERED_ONE_SHOT_CONTROL_LVX_CPP

class AUD_LEVEL_TBL {
public:
    unsigned int combo_1st;
    unsigned int pad1;
    unsigned long combo_1st_se;
    int combo_1st_pts;
    unsigned int combo_1st_flag;
    unsigned int combo_2nd;
    unsigned int pad2;
    unsigned long combo_2nd_se;
    int combo_2nd_pts;
    unsigned int combo_2nd_flag;
    unsigned int combo_3rd;
    unsigned int pad3;
    unsigned long combo_3rd_se;
    int combo_3rd_pts;
    unsigned int combo_3rd_flag;
};

class classAUDIENCE {
public:
    char pad0[0xc40];
    AUD_LEVEL_TBL *mpLevel_tbl;
    char padc44[0xc53 - 0xc44];
    unsigned char mFlag;
    char padc54[0xc74 - 0xc54];
    unsigned int mCombo;
    char padc78[0xc84 - 0xc78];
    int mC84;
    char padc88[0xc98 - 0xc88];
    int mC98;
    int one_shot_control_lvx(unsigned int level);
};

void se_call(unsigned int G_I_T_R, unsigned int dis_id, float *Fv, unsigned int flg, signed char Par0, unsigned char Par1);

int classAUDIENCE::one_shot_control_lvx(unsigned int level)
{
    AUD_LEVEL_TBL *pAt;
    unsigned int ret = 0;

    if (mpLevel_tbl == 0)
        return ret;
    pAt = &mpLevel_tbl[level];
    if (mC84 > 0 && (mFlag & 1)) {
        if (mCombo >= pAt->combo_3rd) {
            mFlag |= pAt->combo_3rd_flag;
            if (pAt->combo_3rd_se) {
                se_call(pAt->combo_3rd_se, (unsigned int)this, 0, 0, 0, 0);
                ret = -1;
            }
        } else if (mCombo >= pAt->combo_2nd) {
            mFlag |= pAt->combo_2nd_flag;
            if (pAt->combo_2nd_se) {
                se_call(pAt->combo_2nd_se, (unsigned int)this, 0, 0, 0, 0);
                ret = -1;
            }
        } else if (mCombo >= pAt->combo_1st) {
            mFlag |= pAt->combo_1st_flag;
            if (pAt->combo_1st_se) {
                se_call(pAt->combo_1st_se, (unsigned int)this, 0, 0, 0, 0);
                ret = -1;
            }
        }
    }
    if (mC98 < 0)
        mC98 = 0;
    return ret;
}

#endif
