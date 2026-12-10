// info_get_mot  0x158760  (128 B)  from c_mdr_man.cpp
// Returns the m4 value of the first info node with group 10, matching id and
// type 0, or 0.  This is search(10,id,0) inlined at the call site.
//
// As with info_get_mot_event, search must be inline and the null return must
// be the statement form; the ternary form is four words off.  Verified
// byte-exact.

struct MDR_MAN_INFO {
    MDR_MAN_INFO *mNext;
    int m4;
    unsigned char m8;
    unsigned char m9;
    unsigned char m10;
};

class classMDR_MAN {
public:
    MDR_MAN_INFO *mpInfo_top;
    MDR_MAN_INFO *mpInfo_end;
    MDR_MAN_INFO *search(unsigned char group, unsigned char id, short type);
    int info_get_mot(unsigned char id);
};

inline MDR_MAN_INFO *classMDR_MAN::search(unsigned char group,
                                          unsigned char id, short type)
{
    MDR_MAN_INFO *pInfo = mpInfo_top;
    while (pInfo != 0) {
        if (pInfo->m8 == group && pInfo->m9 == id
            && (pInfo->m10 == type || type < 0))
            return pInfo;
        pInfo = pInfo->mNext;
    }
    return 0;
}

int classMDR_MAN::info_get_mot(unsigned char id)
{
    MDR_MAN_INFO *pInfo = search(10, id, 0);
    if (pInfo == 0)
        return 0;
    return pInfo->m4;
}
