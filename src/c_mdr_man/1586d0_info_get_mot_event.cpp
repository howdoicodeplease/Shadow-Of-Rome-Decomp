// info_get_mot_event  0x1586d0  (144 B)  from c_mdr_man.cpp
// Returns the m4 value of the first info node with group 22, id 1 and a
// matching (or wildcard) type, or 0.  group/id are fixed, so this is
// search(22,1,type) inlined at the call site.
//
// search must be declared inline (or built with -inline all) or MWCC emits an
// out-of-line call and the function shrinks to 56 bytes.  The null return must
// be the statement form `if (pInfo == 0) return 0; return pInfo->m4;`; the
// equivalent ternary merges the null branch into the epilogue and loses the
// nop before jr ra (140 B, four words off).  Verified byte-exact.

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
    int info_get_mot_event(unsigned char type);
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

int classMDR_MAN::info_get_mot_event(unsigned char type)
{
    MDR_MAN_INFO *pInfo = search(22, 1, type);
    if (pInfo == 0)
        return 0;
    return pInfo->m4;
}
