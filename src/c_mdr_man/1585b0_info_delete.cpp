// info_delete  0x1585b0  (172 B)  from c_mdr_man.cpp
// Unlinks the first node matching (group,id,type) exactly (no wildcard type),
// fixes mpInfo_end when the removed node was the tail, frees it through the
// global classHEAP at 0x4bd6c0, and returns 1.  Returns 0 when no node matches.
//
// pInfo must be initialised before prev: the opposite declaration order puts
// prev in the beqz delay slot and changes sixteen words.  Verified byte-exact.

extern unsigned char g_addr_4bd6c0[];
extern "C" void retail_free__9classHEAPFPv(void *, void *);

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
    int info_delete(unsigned char group, unsigned char id, unsigned char type);
};

int classMDR_MAN::info_delete(unsigned char group, unsigned char id,
                              unsigned char type)
{
    MDR_MAN_INFO *pInfo = mpInfo_top;
    MDR_MAN_INFO *prev = 0;
    while (pInfo != 0) {
        if (pInfo->m8 == group && pInfo->m9 == id && pInfo->m10 == type) {
            if (prev == 0)
                mpInfo_top = pInfo->mNext;
            else
                prev->mNext = pInfo->mNext;
            if (mpInfo_end == pInfo)
                mpInfo_end = prev;
            retail_free__9classHEAPFPv((void *)g_addr_4bd6c0, pInfo);
            return 1;
        }
        prev = pInfo;
        pInfo = pInfo->mNext;
    }
    return 0;
}
