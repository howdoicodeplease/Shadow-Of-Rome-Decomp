// info_create  0x158960  (236 B)  from c_mdr_man.cpp
// Allocates a 32-byte node from the global classHEAP at 0x4bd6c0, clears it,
// appends it to the list (setting mpInfo_top/mpInfo_end for the first node),
// and seeds m8..m11 from the four byte arguments plus m18..m1a = 0xff and
// m1c = 0.  Returns the node, or 0 when the allocation fails.
//
// Retail calls the heap with (32,16): size 32, alignment 16.  Verified
// byte-exact.

extern unsigned char g_addr_4bd6c0[];
extern "C" void *retail_malloc__9classHEAPFUii(void *, int, int);
extern "C" void *retail_memset(void *, int, unsigned int);

struct MDR_MAN_INFO {
    MDR_MAN_INFO *mNext;
    int m4;
    unsigned char m8;
    unsigned char m9;
    unsigned char m10;
    unsigned char m11;
    unsigned char pad12[12];
    unsigned char m18;
    unsigned char m19;
    unsigned char m1a;
    unsigned char pad1b[1];
    int m1c;
};

class classMDR_MAN {
public:
    MDR_MAN_INFO *mpInfo_top;
    MDR_MAN_INFO *mpInfo_end;
    MDR_MAN_INFO *info_create(unsigned char group, unsigned char id,
                              unsigned char type, unsigned char extra);
};

MDR_MAN_INFO *classMDR_MAN::info_create(unsigned char group,
                                        unsigned char id,
                                        unsigned char type,
                                        unsigned char extra)
{
    MDR_MAN_INFO *pInfo =
        (MDR_MAN_INFO *)retail_malloc__9classHEAPFUii((void *)g_addr_4bd6c0,
                                                      32, 16);
    if (pInfo == 0)
        return 0;
    retail_memset(pInfo, 0, 32);
    if (mpInfo_top == 0) {
        mpInfo_top = pInfo;
        mpInfo_end = pInfo;
    } else {
        mpInfo_end->mNext = pInfo;
        mpInfo_end = pInfo;
    }
    pInfo->mNext = 0;
    pInfo->m8 = group;
    pInfo->m9 = id;
    pInfo->m10 = type;
    pInfo->m11 = extra;
    pInfo->m18 = 0xff;
    pInfo->m19 = 0xff;
    pInfo->m1a = 0xff;
    pInfo->m1c = 0;
    return pInfo;
}
