// Recovered from c_anm_spr.c: classANM_SPR::work_kill at 0x3354f0, 136 bytes.
// Clamps work_no to [-1,32), then clears the +0 flag of every listed work
// slot in [start, end], counting the slots that were set.  The
// `end_i = ...; stt_i = ...;` assignment order in each branch is what makes
// MWCC coalesce end_i with the incoming work_no register (a1) and stt_i with
// a3; a dedicated flag pointer keeps a2 free for the same reason.

struct ANM_WORK {
    unsigned char mBe_flag;
    char pad[0x3c - 1];
};

class classANM_SPR {
public:
    char pad0[0x82c];
    ANM_WORK mAnm_work[32];

    int work_kill(int work_no);
};

int classANM_SPR::work_kill(int work_no)
{
    int ret = 0;
    int i;
    int stt_i;
    int end_i;
    unsigned char *pFlag;

    if (work_no < 0) {
        stt_i = 0;
        end_i = 31;
    }
    else if (work_no < 32) {
        end_i = work_no;
        stt_i = work_no;
    }
    else {
        end_i = -1;
        stt_i = -1;
    }
    if (stt_i < 0)
        goto done;
    for (i = stt_i; i <= end_i; i++) {
        pFlag = &mAnm_work[i].mBe_flag;
        if (*pFlag != 0) {
            *pFlag = 0;
            ret++;
        }
    }
done:
    return ret;
}
