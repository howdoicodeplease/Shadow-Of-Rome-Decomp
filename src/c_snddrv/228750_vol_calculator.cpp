// Recovered from c_snddrv.cpp: vol_calculator at 0x228750, 2032 bytes.
// classSNDDRV::vol_calculator: distance curve, doppler, pan, wall and fade volume

// Recovered from c_snddrv.cpp: classSNDDRV::vol_calculator at 0x228750, 2032 bytes.
// Works out the left/right volume of a positional sound: distance curve
// lookup, doppler pitch, stereo pan by angle to the camera, wall damping,
// fade and clamp. Returns (L << 16) | R.

#ifndef RECOVERED_VOL_CALCULATOR_CPP
#define RECOVERED_VOL_CALCULATOR_CPP

#include "include/vu0.h"

class classNOISE_SPOT_MAN;

class VCH_MANAGER {
public:
    float Pro_pos[4];
    unsigned int G_I_T_R;
    unsigned int Dis_id;
    unsigned int Flg;
    unsigned char Slot_id;
    unsigned char Priority;
    unsigned char Status;
    unsigned char Key_on_flg;
    float Old_dist;
    float Old_diff;
    float In_range;
    signed char Prog;
    signed char Split;
    signed char Data_flg;
    signed char Data_flg2;
    signed char Monopoly;
    signed char Base_pitch;
    signed char Base_tune;
    signed char Add_pitch;
    signed char Add_tune;
    unsigned char Flanging_timer;
    unsigned char Vol_curb_index_no;
    unsigned char Voice_prio;
    unsigned char fade_max;
    unsigned char fade_cnt;
    unsigned char fade_add;
    unsigned char _pad2_5[5];
};

class classSNDDRV {
public:
    unsigned char _pad_0[12640];
    float (*mpLis_pos)[4];
    float (*mpLis_pos2)[4];
    float (*mpLis_pos3)[4];
    unsigned char mSE_master_vol;
    unsigned char mSQ_master_vol;
    unsigned char mCD_master_vol;
    unsigned char mOld_SE_master_vol;
    unsigned char mDop_flg;
    unsigned char mSe_entry_num;
    unsigned char mListening_mode;
    unsigned char mBack_voltbl_flg;
    signed char mOutput_mode;
    unsigned char mDivide_rno;
    unsigned char mFree_ID;
    unsigned char mKill_entry_num;
    unsigned char Dummy;
    unsigned char _pad3_3[3];
    unsigned int mN_free_block;
    unsigned int mSpu2_freebuff_addr;
    unsigned short mSe_obj_block;
    unsigned short mSe_obj_block_num;
    unsigned int mFree_Vch_core0;
    unsigned int mFree_Vch_core1;
    int mMax_dist;
    float mUnit_distance;
    unsigned int mTrans_tmp_addr;
    unsigned int mTrans_tmp_size;
    unsigned int mTrans_data_size;
    unsigned int mTrans_sendAddr;
    unsigned int mTrans_spu_buff;
    unsigned char *mpTrans_buff;
    signed char *mpVolume_curv;

    unsigned int vol_calculator(float *snd_pos, VCH_MANAGER *pVm, unsigned int vol_mode,
                                unsigned char Pattern, unsigned char flg, unsigned int par);
};

extern float DAT_004242f0[];
extern float DAT_004232f0[];
extern classNOISE_SPOT_MAN DAT_00503b00;

extern "C" float FUN_0011f840(float, float);
extern "C" float Fpu_distance(float *, float *);
extern "C" float obstruct_check_sub(classNOISE_SPOT_MAN *, float *, float *, float);

// Direction (0..0xfff) from point b to point a in the XZ plane.
static inline int dir_get(float *b, float *a)
{
    return (int)(651.8986f * FUN_0011f840(a[0] - b[0], a[2] - b[2])) & 0xfff;
}

unsigned int classSNDDRV::vol_calculator(float *snd_pos, VCH_MANAGER *pVm, unsigned int vol_mode,
                                         unsigned char Pattern, unsigned char flg, unsigned int par)
{
    sceVu0FVECTOR ris_pos;
    float dist;
    float diff_dist;
    float before_dist;
    float after_dist;
    unsigned int cnt0;
    int diff_angle;
    int itmp;
    int ang;
    int cam_ang;
    int before_per;
    int after_per;
    int diff_per;
    int calc_per;
    int actVolL;
    int actVolR;
    short actVol;
    float wall_vol;

    if (vol_mode == 1) {
        actVolL = (mSE_master_vol << 11) / 255;
        actVolR = actVolL;
        return (actVolL << 16) | actVolR;
    }
    if (!snd_pos) {
        actVolL = (mSE_master_vol << 11) / 255;
        actVolR = actVolL;
        return (actVolL << 16) | actVolR;
    }
    sceVu0CopyVector(ris_pos, *mpLis_pos);
    snd_pos[3] = 1.0f;
    ris_pos[3] = 1.0f;
    ang = (int)(651.8986f * FUN_0011f840(snd_pos[0] - ris_pos[0], snd_pos[2] - ris_pos[2])) & 0xfff;
    dist = Fpu_distance(ris_pos, snd_pos);
    cam_ang = dir_get(*mpLis_pos3, *mpLis_pos2);
    diff_dist = dist - pVm->Old_dist;
    if (diff_dist == dist || mDop_flg == 1) {
        pVm->Add_tune = 0;
        pVm->Add_pitch = 0;
    } else {
        if (diff_dist < pVm->Old_diff) {
            if (diff_dist * pVm->Old_diff < 0.0f) {
                diff_dist = diff_dist * mUnit_distance / 266.0f;
                pVm->Add_pitch = (int)(100.0f * (-1.0f * diff_dist));
            } else {
                diff_dist = diff_dist * mUnit_distance / 266.0f;
                pVm->Add_pitch = (int)(100.0f * diff_dist);
            }
        } else {
            if (diff_dist * pVm->Old_diff < 0.0f) {
                diff_dist = diff_dist * mUnit_distance / 266.0f;
                pVm->Add_pitch = (int)(100.0f * (-1.0f * diff_dist));
            } else {
                diff_dist = diff_dist * mUnit_distance / 266.0f;
                pVm->Add_pitch = (int)(100.0f * (-1.0f * diff_dist));
            }
        }
        pVm->Add_tune = pVm->Add_pitch % 100;
        pVm->Add_pitch = (int)((float)pVm->Add_tune / 100.0f);
    }
    diff_dist = (diff_dist < 0.0f) ? -diff_dist : diff_dist;
    pVm->Old_diff = diff_dist;
    pVm->Old_dist = dist;
    diff_angle = cam_ang - ang;
    diff_angle = (diff_angle + 4096) & 0xfff;
    diff_angle = (diff_angle / 2 + 512) & 0x7ff;
    actVol = 2048;
    if (mBack_voltbl_flg == 1) {
        Pattern = Pattern + 16;
    }
    if (diff_angle > 1024) {
        Pattern = Pattern + 8;
    }
    cnt0 = 1;
    do {
        if (mpVolume_curv[cnt0 * 2 + Pattern * 20 + 1] == 0) {
            calc_per = mpVolume_curv[cnt0 * 2 + Pattern * 20 - 2];
            break;
        }
        if (dist < (float)(mMax_dist * mpVolume_curv[cnt0 * 2 + Pattern * 20 + 1] / 100)) {
            before_dist = (float)mMax_dist * (float)mpVolume_curv[cnt0 * 2 + Pattern * 20 - 1] / 100.0f;
            after_dist = (float)mMax_dist * (float)mpVolume_curv[cnt0 * 2 + Pattern * 20 + 1] / 100.0f;
            before_per = mpVolume_curv[cnt0 * 2 + Pattern * 20 - 2];
            after_per = mpVolume_curv[cnt0 * 2 + Pattern * 20];
            diff_per = after_per - before_per;
            diff_dist = after_dist - before_dist;
            calc_per = (int)((float)before_per + (float)diff_per * (dist - before_dist) / diff_dist);
            break;
        }
    } while (++cnt0 < 32);
    actVol = actVol * calc_per / 100;
    if (diff_angle > 1024) {
        itmp = 1024 - (diff_angle - 1024);
        actVolL = (int)((float)actVol * -DAT_004242f0[itmp]);
        actVolR = (int)((float)actVol * DAT_004232f0[itmp]);
    } else {
        actVolL = (int)((float)actVol * DAT_004242f0[diff_angle]);
        actVolR = (int)((float)actVol * DAT_004232f0[diff_angle]);
    }
    switch (mOutput_mode) {
    case 1:
        actVolL = (actVolL < 0) ? -actVolL : actVolL;
        actVolR = (actVolR < 0) ? -actVolR : actVolR;
        break;
    case 0:
        actVolR = (actVolR < 0) ? -actVolR : actVolR;
        actVolL = (actVolL < 0) ? -actVolL : actVolL;
        actVolL = (actVolL + actVolR) / 2;
        actVolR = actVolL;
        break;
    case 2:
        break;
    }
    if (actVolL >= 16 || actVolR >= 16) {
        wall_vol = obstruct_check_sub(&DAT_00503b00, ris_pos, snd_pos, 100.0f);
        actVolL = actVolL * (unsigned short)wall_vol / 100;
        actVolR = actVolR * (unsigned short)wall_vol / 100;
    }
    if (pVm->fade_max != 0) {
        actVolL = actVolL * pVm->fade_cnt / pVm->fade_max;
        actVolR = actVolR * pVm->fade_cnt / pVm->fade_max;
        pVm->fade_cnt += pVm->fade_add;
    }
    if (actVolL > 32767) actVolL = 32767;
    if (actVolR > 32767) actVolR = 32767;
    if (actVolL < -32768) actVolL = -32768;
    if (actVolR < -32768) actVolR = -32768;
    return ((short)actVolL << 16) | (short)actVolR;
}

#endif
