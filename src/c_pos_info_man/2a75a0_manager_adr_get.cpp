struct POS_INFO_MAN_WORK {
    signed char mKind;
    signed char mType;
    signed char mNo;
    signed char _pad;
    POS_INFO_MAN_WORK* mpNext;
};

class classPOS_INFO_MAN {
public:
    POS_INFO_MAN_WORK* mpPos_info_man_work_tag;
    POS_INFO_MAN_WORK* mpPos_info_man_work_last;
    POS_INFO_MAN_WORK* manager_adr_get(int kind, int type, int no);
};

POS_INFO_MAN_WORK* classPOS_INFO_MAN::manager_adr_get(int kind, int type, int no)
{
    for (POS_INFO_MAN_WORK* p = mpPos_info_man_work_tag; p != 0; p = p->mpNext) {
        if (p->mKind == kind && p->mType == type && p->mNo == no) {
            return p;
        }
    }
    return 0;
}
