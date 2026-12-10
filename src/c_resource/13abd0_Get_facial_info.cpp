// Get_facial_info  0x13abd0  (112 B)  from c_resource.cpp
// classRESOURCE::Get_facial_info.  Scans the 16 facial records (12 bytes each)
// at this+0x184 and returns the first whose group/id match and whose event
// byte is zero or equal to event_no.  `pFacial` is a result local initialised
// to 0 before the loop and cleared again after each failed record, so a miss
// returns null.
//
// The event comparison must mask the member explicitly:
//     (pFacial->mEventNo & 0xff) == event_no
// Even though mEventNo is an unsigned char, the explicit mask is what emits
// retail's redundant `andi v1,v1,0xff` after the `lbu`; a plain comparison (or
// an explicit unsigned-char cast) lets MWCC drop it and is two words off.
// Verified byte-exact.

struct RESOURCE_INFO {
    char pad1[1];
    unsigned char mGroup;
    unsigned char mId;
    unsigned char mEventNo;
    char pad[8];
};

class classRESOURCE {
public:
    char pad184[0x184];
    RESOURCE_INFO mFacial[16];
    int mFacialNum;
    RESOURCE_INFO *Get_facial_info(unsigned char group, unsigned char id,
                                   unsigned char event_no);
};

RESOURCE_INFO *classRESOURCE::Get_facial_info(unsigned char group,
                                              unsigned char id,
                                              unsigned char event_no)
{
    RESOURCE_INFO *pFacial = 0;
    int cnt;
    for (cnt = 0; cnt < mFacialNum; cnt++) {
        pFacial = &mFacial[cnt];
        if (pFacial->mGroup == group && pFacial->mId == id
            && (pFacial->mEventNo == 0
                || (pFacial->mEventNo & 0xff) == event_no))
            break;
        pFacial = 0;
    }
    return pFacial;
}
