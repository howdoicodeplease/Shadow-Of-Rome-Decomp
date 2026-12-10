// Recovered from c_anm_spr.cpp: work_trans at 0x3353d0, 280 bytes.
// exact; work_kill sibling

#ifndef RECOVERED_WORK_TRANS_CPP
#define RECOVERED_WORK_TRANS_CPP

struct ANM_WORK {
    unsigned char mBe_flag;
    char pad1[3];
    short m4;
    short m6;
    int m8;
    unsigned int mc;
    char pad10[4];
    int m14;
    unsigned int m18;
    int m1c;
    int m20;
    char pad24[0x32 - 0x24];
    unsigned short m32;
    char pad34[4];
    int m38;
};

class classANM_SPR {
public:
    char pad0[0x82c];
    ANM_WORK mAnm_work[32];

    int work_trans(int work_no);
    void spr_gp_disp(unsigned int, unsigned int, int, int, int, int, unsigned int, int, int, unsigned short);
};

int classANM_SPR::work_trans(int work_no)
{
    int ret = -1;
    int i;
    int stt_i;
    int end_i;
    int cnt = 0;
    ANM_WORK *pAnm_w;

    if (work_no < 0) {
        stt_i = 0;
        end_i = 31;
    }
    else if (work_no < 32) {
        end_i = work_no;
        stt_i = work_no;
    }
    else {
        stt_i = end_i = -1;
    }
    if (stt_i < 0)
        goto done;
    for (i = stt_i; i <= end_i; i++) {
        pAnm_w = &mAnm_work[i];
        if (pAnm_w->mBe_flag && (pAnm_w->m38 || (pAnm_w->mc & 1))) {
            spr_gp_disp(pAnm_w->m32, pAnm_w->mc, pAnm_w->m4, pAnm_w->m6, pAnm_w->m8, pAnm_w->m14, pAnm_w->m18,
                        pAnm_w->m1c, pAnm_w->m20, 0);
            cnt++;
        }
    }
    ret = cnt;
done:
    return ret;
}

#endif
