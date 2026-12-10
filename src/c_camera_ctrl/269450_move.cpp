// Recovered from c_camera_ctrl.cpp: move at 0x269450, 5736 bytes.

// Recovered from c_camera_ctrl.cpp: classCAMERA_CTRL::move at 0x269450,
// 5736 bytes. The per-frame camera update: reads the pad, smooths the analog
// sticks, tracks the player's facing, then either follows the stage camera
// data (crane, spiral, point and ladder hit areas) or falls back to
// free_move, and eases the camera towards the result.

#ifndef RECOVERED_MOVE_CPP
#define RECOVERED_MOVE_CPP

#include "include/vu0.h"

class classPAD;

class CAMERA_INFO {
public:
    float Pos_x;
    float Pos_y;
    float Pos_z;
    short Roll;
    unsigned char Cut_in_flg;
    unsigned char Cut_out_flg;
    float Des_x;
    float Des_y;
    float Des_z;
    float Prj;
};

class CAMERA_AT_EDGE {
public:
    float V[2][4];
    CAMERA_INFO Cam_info;
};

class CAMERA_CTRL_DATA_CRANE {
public:
    CAMERA_AT_EDGE *pEdge;
    float H;
    unsigned char Edge_num;
    unsigned char Attribute;
    unsigned char Pos_type;
    unsigned char Des_type;
    unsigned char Prj_type;
    signed char Ex_no;
    short Chase_ofs;
};

class CAMERA_CTRL_DATA_SPIRAL {
public:
    CAMERA_AT_EDGE *pEdge;
    float H;
    unsigned char Edge_num;
    unsigned char Attribute;
    unsigned char dummy[2];
    float Center_x;
    float Center_z;
    float Pos_ofs;
    float Des_ofs;
    int Dir_ofs;
};

class CAMERA_CTRL_DATA_POINT {
public:
    CAMERA_AT_EDGE *pEdge;
    float H;
    unsigned char Edge_num;
    unsigned char Attribute;
    unsigned char Pos_type;
    unsigned char Des_type;
    unsigned char Prj_type;
    unsigned char dummy[1];
    short Chase_ofs;
};

class CAMERA_CTRL_DATA_LADDER {
public:
    CAMERA_AT_EDGE *pEdge;
    float H;
    unsigned char Edge_num;
    unsigned char Attribute;
    unsigned char dummy[6];
};

class CAMERA_HIT_DATA {
public:
    unsigned char Ctrl_type;
    unsigned char Be_flg;
    unsigned char dummy8[2];
    void *pCtrl_data;
    unsigned int dummy32[2];
};

class classCAMERA_CTRL_DATA {
public:
    unsigned int mNum;
    unsigned int mDummy[3];
    CAMERA_HIT_DATA mHit_data[1024];

    int hit_ck(float * pos, unsigned int edge_num, CAMERA_AT_EDGE * pEdge, unsigned int height);
};

class classCAMERA {
public:
    float mPos_x;
    float mPos_y;
    float mPos_z;
    float mPos_w;
    float mDes_x;
    float mDes_y;
    float mDes_z;
    float mDes_w;
    short mDir_x;
    short mDir_y;
    short mDir_z;
    short mType;
    float mDir_xF;
    float mDir_yF;
    float mDir_zF;
    float mTypeF;
    float mDis;
    float mPrj;

    void set(unsigned short type);
};

struct PL_JNT {
    unsigned char _pad_0[0x34];
    float mPos_y;                   // +0x34
    unsigned char _pad_38[0x188];
    sceVu0FMATRIX mMtx;             // +0x1c0
};

class classPLAYER {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x68];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x12];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0x2c];
    PL_JNT *mpJnt;                  // +0xe0
};

class classWORK_MAN {
public:
    classPLAYER *get_pl_work_adr(int, void *);
};

class classCAMERA_CTRL {
public:
    void *mpCam_data;
    classCAMERA_CTRL_DATA *mpData;
    classCAMERA *mpCamera;
    unsigned char mBe_flg;
    unsigned char mAux_ex_flag;
    unsigned char mPad_anarog_lock;
    unsigned char mAux_type;
    float mPos[4];
    float mPos_old[4];
    float mPos_now[4];
    float mDes[4];
    float mDes_old[4];
    float mDes_now[4];
    float mAux_throw_pos[4];
    float mAux_pos_tmp[4];
    float mAux_pos[4];
    float mAux_tgt_pos[4];
    float mPrj;
    float mPrj_old;
    float mPrj_now;
    float mPrj_min;
    float mPrj_max;
    float mHead_y;
    float mHead_y_old;
    short mDir_x_old;
    short mDir_y_old;
    short mDir_x_diff;
    short mDir_y_diff;
    float mDef_dir_x;
    short mPad_delay_start_y;
    short mPad_delay_y;
    short mPad_delay_timer;
    unsigned char _pad1_2[2];
    unsigned int mPad_key_on;
    unsigned int mPad_key_trg;
    short mCenter_cam_timer;
    short mCenter_cam_dir_y;
    short mPad_analog_rx;
    short mPad_analog_ry;
    short mPad_analog_lx;
    short mPad_analog_ly;
    short mCam_analog_rx;
    short mCam_analog_ry;
    short mCam_analog_lx;
    short mCam_analog_ly;
    short mAux_dir_x;
    short mAux_dir_y;
    int mHit_no_now;
    int mHit_at_no_now;
    int mHit_no_old;
    int mCut_out_flg;
    int mPoint_in_flg;
    int mOnce_flg;
    int mCut_out_timer;
    float mAux_dis;
    float mDis_old;
    float mDis_hit;
    float mAt_chg_t;
    float mSp_chg_t;
    float mLock_pri;
    float mHeight_ofs_d;
    float mAux_dis_rate;
    float mAux_pos_rate;
    float mCam_delay_rate;
    unsigned char _pad2_12[12];
    float mCam_target_pos[4];
    float mCam_target_pos_old[4];
    short mCam_target_dir_y;
    unsigned char _pad3_2[2];
    unsigned int mPl_camera_ctrl_flag;
    short mCtrl_timer0;
    short mCtrl_timer1;
    unsigned char mCtrl_cnt0;
    unsigned char mCtrl_cnt1;
    signed char mCtrl_rno0;
    signed char mCtrl_rno1;
    unsigned char mCtrl_type;
    unsigned char mCtrl_type_old;
    unsigned char mStatus_flg;
    unsigned char mAdmin;
    unsigned int mFree[4];
    unsigned char _pad4_12[12];

    void move(void);
    void free_move(void);
    unsigned char get_normal_cam_type(unsigned short mode);
};

extern unsigned short DAT_004be338;
extern unsigned short DAT_004be2e8;
extern unsigned short DAT_004ea102;
extern unsigned int DAT_004ea168;
extern unsigned int DAT_004ea16c;
extern unsigned int DAT_004ea170;
extern unsigned int DAT_004bd310;
extern unsigned int DAT_004bd318;
extern unsigned char DAT_004bd30d;
extern unsigned char DAT_0055140d;
extern classPAD DAT_004bc400;
extern classWORK_MAN DAT_004e69e0;
extern unsigned char DAT_00459358[];
extern unsigned char DAT_0045935e[];
extern sceVu0FVECTOR DAT_005233d0[];
extern sceVu0FVECTOR DAT_00459390;

extern "C" float sqrtf(float);
extern "C" void analog_cross_get(classPAD *, int, int, short *, short *, short);
extern "C" float FUN_0011f840(float, float);
extern "C" short Dir_ck(short, short, short);
float Get_param(float * Pos, CAMERA_AT_EDGE * pEdge);
extern "C" void get_des(classCAMERA_CTRL_DATA *pData, CAMERA_AT_EDGE *pEdge, int unused, int e_no,
                        float t, float *pDes, int type, int chase_ofs);
float Vu0_distance(float *v0, float *v1);
extern "C" void Get_spline_pos(CAMERA_AT_EDGE *pEdge, int num, sceVu0FVECTOR *pOut);
void RotVectorY(float *, float *, short);

static inline int cam_mode_get(void)
{
    return (DAT_004be338 >> 4) & 0xf;
}

static inline unsigned char cam_mode_check(void)
{
    unsigned char ret = 1;

    if (cam_mode_get() != 0 && cam_mode_get() != 3) {
        ret = 0;
    }
    return ret;
}

static inline unsigned char cam_type_get(void)
{
    int type;

    if (cam_mode_check()) {
        return 0;
    }
    if (cam_mode_get() == 1) {
        type = 1;
    } else {
        type = 2;
    }
    return type;
}

static inline void cam_rate_move(classCAMERA_CTRL * pCc, float rate)
{
    if (pCc->mCam_delay_rate < rate) {
        pCc->mCam_delay_rate += 1.0f;
        if (pCc->mCam_delay_rate > rate) {
            pCc->mCam_delay_rate = rate;
        }
    } else {
        pCc->mCam_delay_rate -= 1.0f;
        if (pCc->mCam_delay_rate < rate) {
            pCc->mCam_delay_rate = rate;
        }
    }
    if (pCc->mCam_delay_rate > 1.0f) {
        pCc->mCam_delay_rate = 1.0f;
    } else if (pCc->mCam_delay_rate < 0.0f) {
        pCc->mCam_delay_rate = 0.0f;
    }
}

static inline void analog_delay(short * pCam, short * pPad)
{
    short diff = *pPad - *pCam;

    if ((diff < 0 ? -diff : diff) > 64) {
        *pCam = *pPad;
    } else {
        if (!(diff >> 4)) {
            diff >>= 2;
        } else {
            diff >>= 4;
        }
        *pCam += diff;
    }
}

static inline void crane_pos_get(float *pPos, CAMERA_AT_EDGE *pEdge, int at, int num, int type, float t)
{
    switch (DAT_00459358[type]) {
    case 0:
        if (Vu0_distance(&pEdge[at + 1].Cam_info.Pos_x, &pEdge[at].Cam_info.Pos_x) < 1.0f) {
            sceVu0CopyVector(pPos, &pEdge[at].Cam_info.Pos_x);
        } else {
            int n;
            float f8 = 8.0f * t;
            float f;
            n = (int)f8;
            f = f8 - (float)n;
            Get_spline_pos(pEdge, num, DAT_005233d0);
            sceVu0InterVector(pPos, DAT_005233d0[at * 8 + n + 1], DAT_005233d0[at * 8 + n], f);
            pPos[3] = 1.0f;
        }
        break;
    case 1:
        sceVu0CopyVector(pPos, &pEdge->Cam_info.Pos_x);
        break;
    }
}

void classCAMERA_CTRL::move(void)
{
    unsigned int Direct_flg;
    unsigned int Scr_adj_flg;
    CAMERA_HIT_DATA * pHit_data;
    classCAMERA_CTRL_DATA * pCtrl_data;
    CAMERA_CTRL_DATA_CRANE * pCrane;
    CAMERA_CTRL_DATA_SPIRAL * pSpiral;
    CAMERA_CTRL_DATA_POINT * pPoint;
    CAMERA_CTRL_DATA_LADDER * pLadder = 0;
    sceVu0FVECTOR Cam_pos_old;
    sceVu0FVECTOR pl_pos;

    mAdmin = cam_type_get();
    if (DAT_004ea170 & 0x8000000) {
        return;
    }
    DAT_004ea16c |= 0x100000;
    DAT_004ea16c &= ~0x10000000;
    sceVu0CopyVector(Cam_pos_old, &mpCamera->mPos_x);
    sceVu0CopyVector(mPos_now, mPos);
    sceVu0CopyVector(mDes_now, mDes);
    sceVu0CopyVector(mPos_old, mPos);
    sceVu0CopyVector(mDes_old, mDes);
    sceVu0CopyVector(mCam_target_pos_old, mCam_target_pos);
    mDir_x_old = mpCamera->mDir_x;
    mDir_y_old = mpCamera->mDir_y;
    mDis_old = mpCamera->mDis;
    mHead_y_old = mHead_y;
    if (!(DAT_004ea168 & 0x400)) {
        mPad_key_on = DAT_004bd310;
        mPad_key_trg = DAT_004bd318;
        mPad_anarog_lock = DAT_004bd30d;
        analog_cross_get(&DAT_004bc400, 0, 1, &mPad_analog_rx, &mPad_analog_ry, 128);
        analog_cross_get(&DAT_004bc400, 0, 0, &mPad_analog_lx, &mPad_analog_ly, 128);
    } else {
        mPad_key_on = 0;
        mPad_key_trg = 0;
        mPad_anarog_lock = 0;
        mPad_analog_rx = 0;
        mPad_analog_ry = 0;
        mPad_analog_lx = 0;
        mPad_analog_ly = 0;
    }
    if (DAT_0055140d & 1) {
        mPad_analog_rx = -mPad_analog_rx;
        mPad_analog_lx = -mPad_analog_lx;
    }
    if (DAT_0055140d & 2) {
        mPad_analog_ry = -mPad_analog_ry;
        mPad_analog_ly = -mPad_analog_ly;
    }
    analog_delay(&mCam_analog_rx, &mPad_analog_rx);
    analog_delay(&mCam_analog_ry, &mPad_analog_ry);
    analog_delay(&mCam_analog_lx, &mPad_analog_lx);
    analog_delay(&mCam_analog_ly, &mPad_analog_ly);
    {
    classPLAYER * pPl = DAT_004e69e0.get_pl_work_adr(0, 0);
    if (pPl) {
        mHead_y = (mAdmin == 1) ? 50.0f + (DAT_004e69e0.get_pl_work_adr(0, 0)->mpJnt->mPos_y - DAT_004e69e0.get_pl_work_adr(0, 0)->mPos[1])
                                : 50.0f + (DAT_004e69e0.get_pl_work_adr(0, 0)->mpJnt->mPos_y - DAT_004e69e0.get_pl_work_adr(0, 0)->mPos[1]);
        sceVu0CopyVector(pl_pos, pPl->mPos);
        if (mPl_camera_ctrl_flag & 8) {
            sceVu0FMATRIX pl_mat;
            sceVu0FVECTOR pl_vec = { 0.0f, 0.0f, 1.0f, 0.0f };
            sceVu0FVECTOR pos0;
            sceVu0FVECTOR pos1;

            sceVu0CopyMatrix(pl_mat, pPl->mpJnt->mMtx);
            sceVu0ApplyMatrix(pl_vec, pl_mat, pl_vec);
            sceVu0ScaleVector(pl_vec, pl_vec, 50.0f);
            sceVu0CopyVector(pos0, pPl->mPos);
            pos0[1] += 100.0f;
            sceVu0CopyVector(pos1, pos0);
            sceVu0AddVector(pos1, pos0, pl_vec);
            mCam_target_dir_y = (short)(651.8986f * FUN_0011f840(pl_vec[0], pl_vec[2]));
        } else {
            mCam_target_dir_y = pPl->mDir_y;
        }
        if (pPl->mCondition & 0x1a) {
            short dir_y_diff_tmp = mDir_y_diff & 0xfff;
            if (dir_y_diff_tmp > 2047) {
                dir_y_diff_tmp -= 4096;
            }
            if ((dir_y_diff_tmp < 0 ? -dir_y_diff_tmp : dir_y_diff_tmp) > 256) {
                mPad_delay_y = dir_y_diff_tmp;
                mPad_delay_timer = 0;
            }
            if ((mPad_delay_y < 0 ? -mPad_delay_y : mPad_delay_y) > 16) {
                if (Dir_ck(mCam_target_dir_y, mPad_delay_start_y, 512) == 0) {
                    mPad_delay_y -= (short)(mPad_delay_y >> 4);
                } else if (mPad_delay_timer > 180) {
                    mPad_delay_y -= (short)(mPad_delay_y >> 6);
                }
                mPad_delay_timer++;
            }
        } else {
            mPad_delay_y = 0;
            mPad_delay_timer = 0;
        }
    } else {
        pl_pos[0] = 0.0f;
        pl_pos[1] = 0.0f;
        pl_pos[2] = 0.0f;
        pl_pos[3] = 1.0f;
        mCam_target_dir_y = 0;
    }
    }
    if (((mPl_camera_ctrl_flag & 4) && get_normal_cam_type(DAT_004be2e8) != 5)
        || (mPl_camera_ctrl_flag & 0x40) || (mPl_camera_ctrl_flag & 0x300)
        || (DAT_004e69e0.get_pl_work_adr(0, 0) && (DAT_004e69e0.get_pl_work_adr(0, 0)->mCondition & 0x10000000000000))
        || (DAT_004ea168 & 0x800) || mpCam_data == 0 || (pCtrl_data = mpData) == 0) {
        goto free_mv;
    }
    {
        int i;
        int No;
        int Data_num;
        int Hit_num;
        int Hit_no;
        int Hit_at_no;
        float t;
        sceVu0FVECTOR dir_v;
        float a;
        sceVu0FVECTOR tmp_pos;

        if (mBe_flg == 0) {
            mHit_no_old = -1;
            mPoint_in_flg = 0;
            mOnce_flg = 0;
            mCut_out_flg = 0;
            mHit_no_now = -1;
        }
        Scr_adj_flg = 0;
        Direct_flg = 0;
        Hit_num = -1;
        Data_num = pCtrl_data->mNum;
        for (i = 0; i < Data_num; i++) {
            pHit_data = &pCtrl_data->mHit_data[i];
            if (pHit_data->Be_flg == 0) {
                continue;
            }
            switch (pHit_data->Ctrl_type) {
            case 0:
                pCrane = (CAMERA_CTRL_DATA_CRANE *)pHit_data->pCtrl_data;
                if ((No = pCtrl_data->hit_ck(pl_pos, pCrane->Edge_num, pCrane->pEdge, (unsigned int)pCrane->H)) >= 0) {
                    break;
                }
                continue;
            case 1:
                pSpiral = (CAMERA_CTRL_DATA_SPIRAL *)pHit_data->pCtrl_data;
                if ((No = pCtrl_data->hit_ck(pl_pos, pSpiral->Edge_num, pSpiral->pEdge, (unsigned int)pSpiral->H)) >= 0) {
                    break;
                }
                continue;
            case 2:
                pPoint = (CAMERA_CTRL_DATA_POINT *)pHit_data->pCtrl_data;
                if ((No = pCtrl_data->hit_ck(pl_pos, 2, pPoint->pEdge + 2, (unsigned int)pPoint->H)) < 0) {
                    continue;
                }
                if (mPoint_in_flg == 0) {
                    if ((No = pCtrl_data->hit_ck(pl_pos, 2, pPoint->pEdge, (unsigned int)pPoint->H)) < 0) {
                        continue;
                    }
                }
                Hit_at_no = No;
                Hit_no = i;
                mHit_no_old = mHit_no_now;
                mPoint_in_flg = 1;
                goto hit_one;
            case 3:
                pLadder = (CAMERA_CTRL_DATA_LADDER *)pHit_data->pCtrl_data;
                if (pLadder->pEdge[0].V[0][1] < pl_pos[1] && pLadder->pEdge[1].V[0][1] > pl_pos[1]
                    && sqrtf((pLadder->pEdge[0].V[0][2] - pl_pos[2]) * (pLadder->pEdge[0].V[0][2] - pl_pos[2])
                           + (pLadder->pEdge[0].V[0][0] - pl_pos[0]) * (pLadder->pEdge[0].V[0][0] - pl_pos[0])) < 60.0f) {
                    Hit_at_no = No;
                    Hit_no = i;
                    mHit_no_old = mHit_no_now;
                    goto hit_one;
                }
                continue;
            default:
                break;
            }
            mHit_no_old = mHit_no_now;
            Hit_no = i;
            Hit_num++;
            Hit_at_no = No;
        }
        if (Hit_num >= 0) {
        if (Hit_num == 0) {
hit_one:
            mCtrl_rno0 = 0;
            mCtrl_rno1 = 0;
            mPrj = DAT_004ea102;
            mpCamera->mPrj = mPrj;
            if (Hit_no != mHit_no_now) {
                mHit_no_now = Hit_no;
                mAt_chg_t = 100.0f;
                sceVu0CopyVector(mPos_old, mPos);
                sceVu0CopyVector(mDes_old, mDes);
                mPrj_old = mPrj;
                if (mOnce_flg && mHit_no_old >= 0) {
                    pCtrl_data->mHit_data[mHit_no_old].Be_flg = 0;
                }
                mOnce_flg = 0;
                switch (pCtrl_data->mHit_data[Hit_no].Ctrl_type) {
                case 0:
                    pCrane = (CAMERA_CTRL_DATA_CRANE *)pCtrl_data->mHit_data[Hit_no].pCtrl_data;
                    mOnce_flg = pCrane->Attribute & 2;
                    if (pCrane->pEdge[Hit_at_no].Cam_info.Cut_in_flg || mCut_out_flg) {
                        mAt_chg_t = 0.0f;
                        Direct_flg = 1;
                        DAT_004ea16c |= 0x10000000;
                    }
                    mPoint_in_flg = 0;
                    break;
                case 1:
                    if (mHit_no_now >= 0) {
                        pSpiral = (CAMERA_CTRL_DATA_SPIRAL *)pCtrl_data->mHit_data[mHit_no_now].pCtrl_data;
                        if (pSpiral->Attribute & 1) {
                            mAt_chg_t = 0.0f;
                            Direct_flg = 1;
                            DAT_004ea16c |= 0x10000000;
                        }
                        mPoint_in_flg = 0;
                    }
                    break;
                case 2:
                    if (mHit_no_now >= 0) {
                        pPoint = (CAMERA_CTRL_DATA_POINT *)pCtrl_data->mHit_data[mHit_no_now].pCtrl_data;
                        mOnce_flg = pPoint->Attribute & 2;
                        if (pPoint->Attribute & 1) {
                            mAt_chg_t = 0.0f;
                            Direct_flg = 1;
                            DAT_004ea16c |= 0x10000000;
                        }
                    }
                    break;
                case 3:
                    if (pLadder->Attribute & 1) {
                        mAt_chg_t = 0.0f;
                        Direct_flg = 1;
                        DAT_004ea16c |= 0x10000000;
                    }
                    break;
                }
            }
            mHit_at_no_now = Hit_at_no;
        }
        if (mHit_no_now >= 0) {
            switch (pCtrl_data->mHit_data[mHit_no_now].Ctrl_type) {
            case 0:
                pCrane = (CAMERA_CTRL_DATA_CRANE *)pCtrl_data->mHit_data[mHit_no_now].pCtrl_data;
                mCut_out_flg = pCrane->pEdge[mHit_at_no_now].Cam_info.Cut_out_flg;
                t = Get_param(pl_pos, &pCrane->pEdge[mHit_at_no_now]);
                get_des(pCtrl_data, pCrane->pEdge, mHit_no_now, mHit_at_no_now, t, mDes, pCrane->Des_type, pCrane->Chase_ofs);
                crane_pos_get(mPos, pCrane->pEdge, mHit_at_no_now, pCrane->Edge_num, pCrane->Pos_type, t);
                {
                    CAMERA_AT_EDGE *pEdge = pCrane->pEdge;
                    int at = mHit_at_no_now;
                    switch (DAT_0045935e[pCrane->Prj_type]) {
                    case 0:
                        mPrj = pEdge[at].Cam_info.Prj + t * (pEdge[at + 1].Cam_info.Prj - pEdge[at].Cam_info.Prj);
                        break;
                    case 1:
                        mPrj = pEdge->Cam_info.Prj;
                        break;
                    }
                }
                break;
            case 1:
                pSpiral = (CAMERA_CTRL_DATA_SPIRAL *)pCtrl_data->mHit_data[mHit_no_now].pCtrl_data;
                mCut_out_flg = 0;
                dir_v[0] = pl_pos[0] - pSpiral->Center_x;
                dir_v[1] = 0.0f;
                dir_v[2] = pl_pos[2] - pSpiral->Center_z;
                dir_v[3] = 1.0f;
                RotVectorY(dir_v, dir_v, pSpiral->Dir_ofs);
                mPos[0] = pSpiral->Center_x + dir_v[0];
                mPos[1] = pl_pos[1] + pSpiral->Pos_ofs;
                mPos[2] = pSpiral->Center_z + dir_v[2];
                mPos[3] = 1.0f;
                mDes[0] = pl_pos[0];
                mDes[1] = pl_pos[1] + pSpiral->Des_ofs;
                mDes[2] = pl_pos[2];
                mDes[3] = 1.0f;
                break;
            case 2:
                pPoint = (CAMERA_CTRL_DATA_POINT *)pCtrl_data->mHit_data[mHit_no_now].pCtrl_data;
                mCut_out_flg = pPoint->Attribute & 1;
                t = Get_param(pl_pos, pPoint->pEdge + 2);
                get_des(pCtrl_data, pPoint->pEdge + 2, mHit_no_now, 0, t, mDes, pPoint->Des_type, pPoint->Chase_ofs);
                {
                    unsigned char type = pPoint->Pos_type;
                    CAMERA_AT_EDGE *pEdge = pPoint->pEdge + 2;
                    switch (DAT_00459358[type]) {
                    case 0:
                        if (Vu0_distance(&pEdge[1].Cam_info.Pos_x, &pEdge[0].Cam_info.Pos_x) < 1.0f) {
                            sceVu0CopyVector(mPos, &pEdge[0].Cam_info.Pos_x);
                        } else {
                            int n;
                            float f8 = 8.0f * t;
                            float f;
                            n = (int)f8;
                            f = f8 - (float)n;
                            Get_spline_pos(pEdge, 2, DAT_005233d0);
                            sceVu0InterVector(mPos, DAT_005233d0[n + 1], DAT_005233d0[n], f);
                            mPos[3] = 1.0f;
                        }
                        break;
                    case 1:
                        sceVu0CopyVector(mPos, &pEdge->Cam_info.Pos_x);
                        break;
                    }
                }
                {
                    unsigned char type = pPoint->Prj_type;
                    CAMERA_AT_EDGE *pEdge = pPoint->pEdge + 2;
                    switch (DAT_0045935e[type]) {
                    case 0:
                        mPrj = pEdge[0].Cam_info.Prj + t * (pEdge[1].Cam_info.Prj - pEdge[0].Cam_info.Prj);
                        break;
                    case 1:
                        mPrj = pEdge->Cam_info.Prj;
                        break;
                    }
                }
                break;
            case 3:
                pLadder = (CAMERA_CTRL_DATA_LADDER *)pCtrl_data->mHit_data[mHit_no_now].pCtrl_data;
                t = (pl_pos[1] - pLadder->pEdge[0].V[0][1]) / (pLadder->pEdge[1].V[0][1] - pLadder->pEdge[0].V[0][1]);
                if (t < 0.0f) {
                    t = 0.0f;
                }
                if (t > 1.0f) {
                    t = 1.0f;
                }
                sceVu0InterVector(mDes, &pLadder->pEdge[1].Cam_info.Des_x, &pLadder->pEdge[0].Cam_info.Des_x, t);
                sceVu0InterVector(mPos, &pLadder->pEdge[1].Cam_info.Pos_x, &pLadder->pEdge[0].Cam_info.Pos_x, t);
                mpCamera->mPrj = pLadder->pEdge[0].Cam_info.Prj + t * (pLadder->pEdge[1].Cam_info.Prj - pLadder->pEdge[0].Cam_info.Prj);
                mPrj = pLadder->pEdge[0].Cam_info.Prj + t * (pLadder->pEdge[1].Cam_info.Prj - pLadder->pEdge[0].Cam_info.Prj);
                break;
            }
        }
        if (mBe_flg == 0) {
            mBe_flg |= 1;
            Direct_flg = 1;
        }
        } else {
            if (mBe_flg == 0) {
                mBe_flg |= 1;
            }
            if (mOnce_flg && mHit_no_old >= 0) {
                pCtrl_data->mHit_data[mHit_no_old].Be_flg = 0;
            }
            if (mHit_no_now != -1) {
                cam_rate_move(this, 0.0f);
            }
            mHit_no_now = -1;
            mHit_no_old = -1;
            if (mCut_out_flg) {
                mAt_chg_t = 0.0f;
            }
            mCut_out_flg = 0;
            mOnce_flg = 0;
free_mv:
            free_move();
            goto end;
        }
        if (Direct_flg) {
            sceVu0CopyVector(&mpCamera->mPos_x, mPos);
            sceVu0CopyVector(&mpCamera->mDes_x, mDes);
            sceVu0CopyVector(mPos_now, mPos);
            sceVu0CopyVector(mDes_now, mDes);
            sceVu0CopyVector(mPos_old, mPos);
            sceVu0CopyVector(mDes_old, mDes);
            mPrj_now = mPrj_old = mPrj;
        } else {
            sceVu0CopyVector(mPos_now, mPos);
            sceVu0CopyVector(mDes_now, mDes);
            mPrj_now = mPrj;
            if (mAt_chg_t > 0.0f) {
                a = mAt_chg_t / 5.5f;
                if (a > 5.0f) {
                    a = 5.0f;
                }
                mAt_chg_t -= a;
                sceVu0InterVector(mPos_now, mPos_old, mPos_now, mAt_chg_t / 100.0f);
                sceVu0InterVector(mDes_now, mDes_old, mDes_now, mAt_chg_t / 100.0f);
                mPrj_now = mPrj_now + mAt_chg_t * (mPrj_old - mPrj_now) / 100.0f;
            }
            sceVu0SubVector(tmp_pos, mDes_now, &mpCamera->mDes_x);
            sceVu0ScaleVector(tmp_pos, tmp_pos, 0.05f);
            sceVu0AddVector(&mpCamera->mDes_x, &mpCamera->mDes_x, tmp_pos);
            sceVu0SubVector(tmp_pos, mPos_now, &mpCamera->mPos_x);
            sceVu0ScaleVector(tmp_pos, tmp_pos, 0.05f);
            sceVu0AddVector(&mpCamera->mPos_x, &mpCamera->mPos_x, tmp_pos);
        }
        if (Scr_adj_flg) {
            mpCamera->mPos_w = 1.0f;
        }
        mpCamera->set(0);
    }
end:
    mDir_x_diff = mpCamera->mDir_x - mDir_x_old;
    mDir_y_diff = mpCamera->mDir_y - mDir_y_old;
}

#endif
