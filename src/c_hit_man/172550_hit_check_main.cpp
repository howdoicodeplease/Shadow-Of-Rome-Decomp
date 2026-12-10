// Recovered from c_hit_man.cpp: hit_check_main at 0x172550, 1424 bytes.
// group2: Vu0IntToFloat for the InterVector rate puts div.s in the jal delay slot

// Recovered from c_hit_man.cpp: classHIT_MAN::hit_check_main at 0x172550, 1424 bytes.
// Swept-capsule test between two hit works: a quick bounding test on the
// mid points of the current and previous segments, then every time step and
// axis step of both segments; on the first contact both works get each
// other's parameters and the mid point of the two contact points.

#ifndef RECOVERED_HIT_CHECK_MAIN_CPP
#define RECOVERED_HIT_CHECK_MAIN_CPP

#include "include/vu0.h"

struct HIT_WORK {
    unsigned char _pad_0[0x14];
    float mR0;                      // +0x14
    float mR1;                      // +0x18
    signed char mAxis_num;          // +0x1c
    signed char mTime_num;          // +0x1d
    unsigned char _pad_1e[0x20 - 0x1e];
    sceVu0FVECTOR mPos0;            // +0x20
    sceVu0FVECTOR mPos1;            // +0x30
    sceVu0FVECTOR mOld_pos0;        // +0x40
    sceVu0FVECTOR mOld_pos1;        // +0x50
    unsigned char _pad_60[0x70 - 0x60];
    unsigned long m70;              // +0x70
    unsigned char _pad_78[0x90 - 0x78];
    sceVu0FVECTOR mHit_pos;         // +0x90
};

class classHIT;

struct HIT_WORK_QUE {
    classHIT *pHit;                 // +0x0
    HIT_WORK *pHit_wk;              // +0x4
};

class classHIT_MAN {
public:
    void set_param(HIT_WORK *pRec, HIT_WORK *pSend);
    int hit_check_main(HIT_WORK_QUE * pMain, HIT_WORK_QUE * pSub);
};

float Vu0_distance(float *v0, float *v1);

int classHIT_MAN::hit_check_main(HIT_WORK_QUE * pMain, HIT_WORK_QUE * pSub)
{
    int m_time_cnt;
    int m_axis_cnt;
    int m_time_max;
    int m_axis_max;
    sceVu0FVECTOR m_tpos0;
    sceVu0FVECTOR m_tpos1;
    sceVu0FVECTOR m_pos;
    int s_time_cnt;
    int s_axis_cnt;
    int s_time_max;
    int s_axis_max;
    sceVu0FVECTOR s_tpos0;
    sceVu0FVECTOR s_tpos1;
    sceVu0FVECTOR s_pos;
    sceVu0FVECTOR is_pos;
    HIT_WORK * pMain_wk;
    HIT_WORK * pSub_wk;
    float rr;
    float r0;
    float r1;
    int path_flag;

    pMain_wk = pMain->pHit_wk;
    pSub_wk = pSub->pHit_wk;
    path_flag = 0;
    if (pMain_wk->m70 & 0x0100000000000000UL) {
        if (pSub_wk->m70 & 0x0000020000000000UL) path_flag = 1;
    } else {
        if (pSub_wk->m70 & 0x0000010000000000UL) path_flag = 1;
    }
    if (pSub_wk->m70 & 0x0100000000000000UL) {
        if (pMain_wk->m70 & 0x0000020000000000UL) path_flag = 1;
    } else {
        if (pMain_wk->m70 & 0x0000010000000000UL) path_flag = 1;
    }
    if (!path_flag) return 0;

    sceVu0AddVector(m_pos, pMain_wk->mPos0, pMain_wk->mPos1);
    sceVu0ScaleVector(m_pos, m_pos, 0.5f);
    r0 = pMain_wk->mR1 + (pMain_wk->mR0 + Vu0_distance(m_pos, pMain_wk->mPos0));
    sceVu0AddVector(s_pos, pSub_wk->mPos0, pSub_wk->mPos1);
    sceVu0ScaleVector(s_pos, s_pos, 0.5f);
    r1 = pSub_wk->mR1 + (pSub_wk->mR0 + Vu0_distance(s_pos, pSub_wk->mPos0));
    if (pMain_wk->mTime_num > 1) {
        sceVu0AddVector(m_tpos0, pMain_wk->mOld_pos0, pMain_wk->mOld_pos1);
        sceVu0ScaleVector(m_tpos0, m_tpos0, 0.5f);
        sceVu0AddVector(m_pos, m_pos, m_tpos0);
        sceVu0ScaleVector(m_pos, m_pos, 0.5f);
        r0 += Vu0_distance(m_tpos0, pMain_wk->mOld_pos0);
    }
    if (pSub_wk->mTime_num > 1) {
        sceVu0AddVector(s_tpos0, pSub_wk->mOld_pos0, pSub_wk->mOld_pos1);
        sceVu0ScaleVector(s_tpos0, s_tpos0, 0.5f);
        sceVu0AddVector(s_pos, s_pos, s_tpos0);
        sceVu0ScaleVector(s_pos, s_pos, 0.5f);
        r1 += Vu0_distance(s_tpos0, pSub_wk->mOld_pos0);
    }
    if (!(Vu0_distance(m_pos, s_pos) <= r0 + r1)) return 0;

    m_time_max = pMain_wk->mTime_num - 1;
    if (m_time_max <= 0) m_time_max = 1;
    for (m_time_cnt = 0; m_time_cnt < pMain_wk->mTime_num; m_time_cnt++) {
        sceVu0InterVector(m_tpos0, pMain_wk->mOld_pos0, pMain_wk->mPos0, Vu0IntToFloat(m_time_cnt) / Vu0IntToFloat(m_time_max));
        sceVu0InterVector(m_tpos1, pMain_wk->mOld_pos1, pMain_wk->mPos1, Vu0IntToFloat(m_time_cnt) / Vu0IntToFloat(m_time_max));
        m_axis_max = pMain_wk->mAxis_num - 1;
        if (m_axis_max <= 0) m_axis_max = 1;
        for (m_axis_cnt = 0; m_axis_cnt < pMain_wk->mAxis_num; m_axis_cnt++) {
            sceVu0InterVector(m_pos, m_tpos1, m_tpos0, Vu0IntToFloat(m_axis_cnt) / Vu0IntToFloat(m_axis_max));
            s_time_max = pSub_wk->mTime_num - 1;
            if (s_time_max <= 0) s_time_max = 1;
            for (s_time_cnt = 0; s_time_cnt < pSub_wk->mTime_num; s_time_cnt++) {
                sceVu0InterVector(s_tpos0, pSub_wk->mOld_pos0, pSub_wk->mPos0, Vu0IntToFloat(s_time_cnt) / Vu0IntToFloat(s_time_max));
                sceVu0InterVector(s_tpos1, pSub_wk->mOld_pos1, pSub_wk->mPos1, Vu0IntToFloat(s_time_cnt) / Vu0IntToFloat(s_time_max));
                s_axis_max = pSub_wk->mAxis_num - 1;
                if (s_axis_max <= 0) s_axis_max = 1;
                for (s_axis_cnt = 0; s_axis_cnt < pSub_wk->mAxis_num; s_axis_cnt++) {
                    sceVu0InterVector(s_pos, s_tpos1, s_tpos0, Vu0IntToFloat(s_axis_cnt) / Vu0IntToFloat(s_axis_max));
                    rr = (pMain_wk->mR0 * (float)(m_axis_max - m_axis_cnt) + (float)m_axis_cnt * pMain_wk->mR1) / (float)m_axis_max;
                    rr += (pSub_wk->mR0 * (float)(s_axis_max - s_axis_cnt) + (float)s_axis_cnt * pSub_wk->mR1) / (float)s_axis_max;
                    if (Vu0_distance(m_pos, s_pos) <= rr) {
                        set_param(pMain_wk, pSub_wk);
                        set_param(pSub_wk, pMain_wk);
                        sceVu0AddVector(is_pos, m_pos, s_pos);
                        sceVu0ScaleVector(is_pos, is_pos, 0.5f);
                        sceVu0CopyVector(pMain_wk->mHit_pos, is_pos);
                        pMain_wk->mHit_pos[3] = 1.0f;
                        sceVu0CopyVector(pSub_wk->mHit_pos, is_pos);
                        pSub_wk->mHit_pos[3] = 1.0f;
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

#endif
