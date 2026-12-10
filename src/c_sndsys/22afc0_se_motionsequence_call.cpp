// Recovered from c_sndsys.cpp: se_motionsequence_call at 0x22afc0, 2500 bytes.
// Fable clean C

#ifndef RECOVERED_SE_MOTIONSEQUENCE_CALL_CPP
#define RECOVERED_SE_MOTIONSEQUENCE_CALL_CPP

#include "include/vu0.h"

class EM_FOOT_EFC_WORK {
public:
    signed char be_flag;
    signed char jnt_no;
    signed char effect_id;
    signed char effect_type;
    int se_no;
    unsigned char _pad_8[8];
    float offset[4];
};

struct SE_WEP {
    unsigned char _pad_0[2];
    unsigned char mId;                     // +0x2
};

struct SE_CHR {
    unsigned char _pad_0;
    unsigned char m1;                      // +0x1
    unsigned char m2;                      // +0x2
    unsigned char _pad_3[5];
    unsigned char mType;                   // +0x8
    unsigned char mId;                     // +0x9
    unsigned char _pad_a[0x90 - 0xa];
    sceVu0FVECTOR mPos;                    // +0x90
    unsigned char _pad_a0[0xe0 - 0xa0];
    float (*mpMtx)[4][4];                  // +0xe0
    unsigned char _pad_e4[0x448 - 0xe4];
    unsigned long mAttr;                   // +0x448
    unsigned char _pad_450[0x4ce - 0x450];
    unsigned char m4ce;                    // +0x4ce
    unsigned char _pad_4cf[0x51c - 0x4cf];
    SE_WEP * mpWep[2];                     // +0x51c
    unsigned char _pad_524[0x63c - 0x524];
    signed char mWep_hand;                 // +0x63c
    unsigned char _pad_63d[0x6e0 - 0x63d];
    EM_FOOT_EFC_WORK mFoot2[2];            // +0x6e0
    unsigned char _pad_720[0x920 - 0x720];
    EM_FOOT_EFC_WORK mFoot[4];             // +0x920
};

extern unsigned int DAT_004ea16c;
extern unsigned short DAT_004be2e8;

extern "C" unsigned char enemy_id_exchange_for_SE(unsigned char);
extern "C" int Get_sndatr_id(void *, float *, float);
extern "C" unsigned int Set_foot_efc(float *, unsigned int, unsigned int);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" unsigned char weapon_id_exchange_for_SE(unsigned char);

#define P ((SE_CHR *)dis_id)

void se_motionsequence_call(unsigned char no, unsigned int dis_id, float * Fv, unsigned int flg, signed char Par0, unsigned char Par1)
{
    unsigned long G_I_T_R;
    unsigned char id;
    unsigned char type;
    unsigned char res_group;
    unsigned char res_id;
    unsigned short noise_dist;
    unsigned char noise_type;
    EM_FOOT_EFC_WORK * pFoot;
    sceVu0FVECTOR pos;
    unsigned char sndatr[4] __attribute__((aligned(16)));
    signed char i;
    unsigned char joint_no;
    unsigned char foot_no;
    sceVu0FVECTOR foot_offset;
    unsigned char effect_type;
    signed char call_effect;

    if ((DAT_004ea16c & 0x8000000) && !P->m1) {
        return;
    }
    res_group = P->mType;
    res_id = P->mId;
    if (no < 128) {
        switch (res_group) {
        case 0:
            type = res_id & 0xf0;
            id = 5;
            break;
        case 1:
            type = res_id;
            id = 10;
            break;
        case 2:
            id = 9;
            type = enemy_id_exchange_for_SE(res_id);
            if (type == 53 && (DAT_004be2e8 == 16 || DAT_004be2e8 == 196) && (no == 40 || no == 41)) {
                return;
            }
            if (type == 64 && no >= 40 && no < 44) {
                pFoot = &P->mFoot[no - 40];
                sceVu0ApplyMatrix(pos, P->mpMtx[pFoot->jnt_no], pFoot->offset);
                Get_sndatr_id(sndatr, pos, 5.0f);
                Set_foot_efc(pos, sndatr[0], 2);
                return;
            }
            break;
        }
        G_I_T_R = (no << 24) | (type << 16) | (id << 8);
        se_call(G_I_T_R, dis_id, Fv, flg, Par1, Par1);
    } else if (no < 159) {
        no -= 128;
        if (no == 13) {
            return;
        }
        switch (res_group) {
        case 0:
            break;
        case 1:
        case 2:
            no += 30;
            break;
        }
        switch (P->mWep_hand) {
        case 0:
            id = 47;
            break;
        case 1:
            if (!P->mpWep[0]) {
                id = 47;
            } else {
                id = weapon_id_exchange_for_SE(P->mpWep[0]->mId);
                dis_id = (unsigned int)P->mpWep[0];
            }
            break;
        case 2:
        default:
            if (!P->mpWep[1]) {
                id = 47;
            } else {
                id = weapon_id_exchange_for_SE(P->mpWep[1]->mId);
                dis_id = (unsigned int)P->mpWep[1];
            }
            break;
        }
        G_I_T_R = (no << 24) | (id << 16) | 0x600;
        se_call(G_I_T_R, dis_id, Fv, flg, Par1, Par1);
    } else if (no < 200) {
        no -= 159;
        switch (res_group) {
        case 0:
            break;
        case 1:
        case 2:
            no += 30;
            break;
        }
        if (!P->mpWep[1]) {
            id = 47;
        } else {
            id = weapon_id_exchange_for_SE(P->mpWep[1]->mId);
        }
        G_I_T_R = (no << 24) | (id << 16) | 0x600;
        se_call(G_I_T_R, dis_id, Fv, flg, Par1, Par1);
    } else if (no < 239) {
        call_effect = 1;
        no -= 200;
        switch (res_group) {
        case 0:
            switch (no) {
            case 10:
                no = 9;
            case 0:
            case 1:
            case 2:
            case 9:
                Vu0CopyVector(pos, P->mPos);
                break;
            case 3:
                if ((res_id & 0xf0) == 16 && no == 3) {
                    no = 7;
                }
            case 4:
                if ((res_id & 0xf0) == 16 && no == 4) {
                    no = 8;
                }
            case 5:
            case 6:
            case 7:
            case 8:
                foot_offset[0] = 0.0f;
                foot_offset[1] = -7.0f;
                foot_offset[2] = 0.0f;
                foot_offset[3] = 1.0f;
                sceVu0ApplyMatrix(pos, P->mpMtx[((no + 1) % 2) * 3 + 3], foot_offset);
                break;
            }
            break;
        case 2:
            switch (no) {
            case 10:
                no = 9;
            case 0:
            case 1:
            case 2:
            case 9:
                Vu0CopyVector(pos, P->mPos);
                break;
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
                if (no % 2) {
                    foot_no = 0;
                } else {
                    foot_no = 1;
                }
                if (P->m1 == 3) {
                    pFoot = &P->mFoot2[foot_no];
                } else {
                    pFoot = &P->mFoot[foot_no];
                }
                joint_no = pFoot->jnt_no;
                sceVu0ApplyMatrix(pos, P->mpMtx[joint_no], pFoot->offset);
                break;
            }
            no += 10;
            switch (P->mAttr & 7) {
            case 0:
                effect_type = 0;
                break;
            case 1:
            case 3:
                effect_type = 1;
                break;
            case 2:
                effect_type = 2;
                break;
            }
            if (P->m2 == 64) {
                call_effect = 1;
            }
            break;
        case 1:
            switch (no) {
            case 10:
                no = 9;
            case 0:
            case 1:
            case 2:
            case 9:
                Vu0CopyVector(pos, P->mPos);
                break;
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
                Vu0CopyVector(pos, P->mpMtx[((no + 1) % 2) * 3 + 3][3]);
                break;
            }
            no += 10;
            break;
        }
        i = Get_sndatr_id(sndatr, pos, 5.0f);
        while (i >= 0) {
            if (sndatr[i] != 255) {
                if (sndatr[i] == 11) {
                    i--;
                    continue;
                }
                se_call((no << 24) | (sndatr[i] << 16) | 0x800, dis_id, pos, 0, 0, 0);
            }
            i--;
        }
    } else {
        no -= 239;
        switch (res_group) {
        case 0:
            switch (res_id) {
            case 1:
            case 19:
                id = 1;
                    G_I_T_R = (no << 24) | (id << 16) | 0xd00;
                se_call(G_I_T_R, dis_id, Fv, flg, Par1, Par1);
                break;
            case 17:
            case 20:
                id = 4;
                    G_I_T_R = (no << 24) | (id << 16) | 0xd00;
                se_call(G_I_T_R, dis_id, Fv, flg, Par1, Par1);
                break;
            }
            break;
        case 2:
            no += 12;
            switch (res_id) {
            case 4:
            case 9:
            case 10:
                if (P->m4ce) {
                    id = 1;
                    G_I_T_R = (no << 24) | (id << 16) | 0xd00;
                    se_call(G_I_T_R, dis_id, Fv, flg, Par1, Par1);
                }
                break;
            case 66:
            case 77:
                if (P->m4ce) {
                    id = 2;
                    G_I_T_R = (no << 24) | (id << 16) | 0xd00;
                    se_call(G_I_T_R, dis_id, Fv, flg, Par1, Par1);
                }
                break;
            }
            break;
        case 1:
            switch (res_id) {
            case 3:
                call_effect = 0;
                break;
            }
            break;
        }
    }
}

#endif
