// Recovered from cms_ee.cpp: Cms_StrSetLoadReqData at 0x281140, 328 bytes.
// group3 clean C

#ifndef RECOVERED_CMS_STRSETLOADREQDATA_CPP
#define RECOVERED_CMS_STRSETLOADREQDATA_CPP

struct CMS_LOAD_REQ {
    unsigned char *mpAdrs;     // +0x0
    unsigned int mIndex;       // +0x4
    unsigned int mSect_size;   // +0x8
};

struct CMS_LOAD_HANDLE {
    unsigned char _pad_0[3];
    unsigned char mReq_num;    // +0x3
    short mReq_no[15];         // +0x4
};

extern int DAT_004b1d04 __attribute__((section(".sdata")));
extern unsigned char DAT_00526880[];
extern CMS_LOAD_REQ DAT_00525e00[];

static inline short Cms_ReqAlloc(void)
{
    short no = -1;

    if (DAT_004b1d04) {
        no = DAT_00526880[--DAT_004b1d04];
    }
    return no;
}

int Cms_StrSetLoadReqData(CMS_LOAD_HANDLE *handle, unsigned char *adrs, unsigned int index, unsigned short sect_size)
{
    CMS_LOAD_REQ *pReq;
    int cnt;
    int load_max;

    load_max = 0x100000;
    if (handle->mReq_num < 15) {
        if (!DAT_004b1d04) {
            return 0;
        }
        while (1) {
            cnt = (sect_size + load_max / 2048 - 1) / (load_max / 2048);
            if (cnt < 15 && cnt <= DAT_004b1d04) {
                break;
            }
            load_max <<= 1;
        }
        do {
            short no = Cms_ReqAlloc();

            if (no >= 0 && (pReq = &DAT_00525e00[no]) != 0) {
                handle->mReq_no[handle->mReq_num++] = no;
                pReq->mpAdrs = adrs;
                pReq->mIndex = index;
                if (sect_size <= load_max / 2048) {
                    pReq->mSect_size = sect_size;
                } else {
                    pReq->mSect_size = load_max / 2048;
                }
                adrs += load_max;
                sect_size -= load_max / 2048;
                index += load_max / 2048;
            }
        } while (--cnt);
    }
    return 1;
}

#endif
