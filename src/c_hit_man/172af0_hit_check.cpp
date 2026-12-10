// Recovered from c_hit_man.cpp: hit_check at 0x172af0, 760 bytes.

#ifndef RECOVERED_HIT_CHECK_CPP
#define RECOVERED_HIT_CHECK_CPP

class classOBJ_MODEL {
public:
    unsigned char mBe_flag;         // +0x0
    unsigned char mGroup;           // +0x1
    unsigned char _pad_2[0x382];
    classOBJ_MODEL *m384;           // +0x384
};

struct HIT_WORK {
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1;
    unsigned char mGroup;           // +0x2
    unsigned char mStatus;          // +0x3
    classOBJ_MODEL *pParent;        // +0x4
    unsigned char _pad_8[0x58];
    int m60;                        // +0x60
    unsigned char _pad_64[0xc];
    unsigned long m70;              // +0x70
};

class classHIT;

struct HIT_WORK_QUE {
    classHIT *pHit;                 // +0x0
    HIT_WORK *pHit_wk;              // +0x4
};

class classHIT_MAN {
public:
    signed char mQue_entry_num;     // +0x0

    void hit_check(void);
    int rel_weapon_enable_check(HIT_WORK *pHit_wk0, HIT_WORK *pHit_wk1);
    int hit_check_main(HIT_WORK_QUE *pQue0, HIT_WORK_QUE *pQue1);
};

extern HIT_WORK_QUE DAT_004e6e80[64];
extern signed char DAT_0042bd10[][16];

void classHIT_MAN::hit_check(void)
{
    HIT_WORK_QUE *pQue_main;
    HIT_WORK_QUE *pQue_sub;
    HIT_WORK *pHit_wk_m;
    HIT_WORK *pHit_wk_s;
    int main_cnt;
    int sub_cnt;
    int m_grp;
    int s_grp;
    int rep0;
    int rep1;

    if (!(mQue_entry_num > 1)) return;
    pQue_main = DAT_004e6e80;
    for (main_cnt = 0; main_cnt < mQue_entry_num - 1; main_cnt++, pQue_main++) {
        if (pQue_main->pHit == 0) continue;
        if ((pHit_wk_m = pQue_main->pHit_wk) == 0) continue;
        if (pHit_wk_m->mFlag == 0) continue;
        if (pHit_wk_m->pParent == 0) continue;
        if (pHit_wk_m->pParent->mBe_flag == 0) continue;
        for (sub_cnt = main_cnt + 1, pQue_sub = &DAT_004e6e80[sub_cnt]; sub_cnt < mQue_entry_num; sub_cnt++, pQue_sub++) {
            if (pQue_sub->pHit == 0) continue;
            if ((pHit_wk_s = pQue_sub->pHit_wk) == 0) continue;
            if (pHit_wk_s->mFlag == 0) continue;
            if (pHit_wk_s->pParent == 0) continue;
            if (pHit_wk_s->pParent->mBe_flag == 0) continue;
            m_grp = pHit_wk_m->mGroup;
            s_grp = pHit_wk_s->mGroup;
            if ((m_grp == 7 || s_grp == 7) && m_grp != s_grp) {
                rep1 = 0;
                rep0 = 0;
                if (m_grp == 7) {
                    rep0 = rel_weapon_enable_check(pHit_wk_m, pHit_wk_s);
                    if (rep0 < 0) m_grp = 4;
                }
                if (s_grp == 7) {
                    rep1 = rel_weapon_enable_check(pHit_wk_s, pHit_wk_m);
                    if (rep1 <= 0) s_grp = 4;
                }
                if (rep0 == 0 && rep1 == 0) continue;
                if (rep0 < 0 || rep1 < 0) {
                    if (DAT_0042bd10[m_grp][s_grp] == 0) continue;
                }
            } else {
                if (DAT_0042bd10[m_grp][s_grp] == 0) continue;
            }
            if (pHit_wk_m->m60 == pHit_wk_s->m60) continue;
            if (pHit_wk_m->pParent && pHit_wk_m->pParent->mGroup == 4 && pHit_wk_m->pParent->m384 == pHit_wk_s->pParent) continue;
            if (pHit_wk_s->pParent && pHit_wk_s->pParent->mGroup == 4 && pHit_wk_s->pParent->m384 == pHit_wk_m->pParent) continue;
            if (hit_check_main(pQue_main, pQue_sub) && ((pHit_wk_m->m70 | pHit_wk_s->m70) & 0x1000000000000000UL)) break;
        }
    }
}

#endif
