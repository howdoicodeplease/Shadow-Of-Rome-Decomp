// Recovered from c_message.cpp: set_data at 0x218f60, 1360 bytes.
// first id test is an if, second a switch with default first; empty-case switch leaves branch delay slots unfilled; get_data inline keeps this+id*52

#ifndef RECOVERED_SET_DATA_CPP
#define RECOVERED_SET_DATA_CPP

struct tagMOJIDATAINFO {
    signed char mCode;              // +0x0
    signed char mSub;               // +0x1
    unsigned short mParam;          // +0x2
    unsigned char mAttr;            // +0x4
    unsigned char mFlag;            // +0x5
};

struct tagMOJIDATAINFO_RICH {
    signed char mCode;
    signed char mSub;
    unsigned short mParam;
    unsigned char mAttr;
    unsigned char mFlag;
    unsigned char _pad_6[2];
};

struct tagMESSAGEHEAD {
    unsigned char _pad_0[3];
    unsigned char mType;            // +0x3
    int mData_ofs;                  // +0x4
    int mData_end;                  // +0x8
    unsigned char _pad_c;
    unsigned char mColor_mode;      // +0xd
    unsigned char _pad_e[2];
    unsigned short mTex_w;          // +0x10
    unsigned short mTex_h;          // +0x12
    unsigned short mMoji_w;         // +0x14
    unsigned short mMoji_h;         // +0x16
    int m18;                        // +0x18
    short mMess_num;                // +0x1c
    unsigned char m1e;              // +0x1e
    unsigned char m1f;              // +0x1f
};

class classTEX_HANDLE;

class classVRAM {
public:
    classTEX_HANDLE *get_tex_handle(unsigned char group, unsigned int id);
};

class classHEAP {
public:
    unsigned int *malloc(unsigned int size, int align);
    void free(void *p);
};

struct tagMESS_TEX_INFO {
    classTEX_HANDLE *pTex0;         // +0x0
    classTEX_HANDLE *pTex1;         // +0x4
    unsigned char _pad_8[8];
    short mMoji_w;                  // +0x10
    short mMoji_h;                  // +0x12
    int mMoji_x_num;                // +0x14
    int mMoji_y_num;                // +0x18
    int mMoji_num;                  // +0x1c
    int mMoji_byte;                 // +0x20
};

class classMESSDATA {
public:
    tagMOJIDATAINFO *mpMes_data;    // +0x00
    tagMOJIDATAINFO **mppMess_list; // +0x04
    unsigned int mMess_num;         // +0x08
    unsigned int mData_size;        // +0x0c
    tagMESS_TEX_INFO mTi;           // +0x10

    int make_diet_data(tagMOJIDATAINFO *pDes_dat, tagMOJIDATAINFO_RICH *pSrc_dat, unsigned int data_num);
    tagMOJIDATAINFO **make_mess_list(tagMOJIDATAINFO **ppMes);
};

class classMESSAGE {
public:
    unsigned char _pad_0[0x4c64];
    classMESSDATA mData[10];        // +0x4c64
    unsigned char _pad_4e6c[0x4efc - 0x4e6c];
    unsigned char mData_id;         // +0x4efc

    void *set_data(void *ptr, unsigned int size, unsigned char id);
    classMESSDATA *get_data(unsigned char no) { return &mData[no]; }
};

extern classHEAP DAT_004ec4bc;
extern classHEAP DAT_004bd6c0;
extern classVRAM DAT_004ecd50;
extern "C" void *memcpy(void *, const void *, unsigned int);

static inline void *hmalloc(unsigned int n) { return DAT_004ec4bc.malloc(n, 16); }
static inline int mess_num_get(tagMOJIDATAINFO *pDat, unsigned int data_size)
{
    int list_num;
    unsigned int i;

    if (!pDat) return -1;
    list_num = 0;
    for (i = 0; i < data_size; i += 6, pDat++) {
        if ((pDat->mFlag & 4) && pDat->mCode == 1) list_num++;
    }
    return list_num;
}

void *classMESSAGE::set_data(void *ptr, unsigned int size, unsigned char id)
{
    void *pRet;
    tagMOJIDATAINFO *pDat;
    tagMESSAGEHEAD *pHead;
    int list_num;
    tagMOJIDATAINFO **ppMes_list;
    classMESSDATA *pDes_data;
    int data_size;
    tagMOJIDATAINFO_RICH *pSrc;
    tagMESS_TEX_INFO *pTi;

    pHead = (tagMESSAGEHEAD *)ptr;
    pRet = ptr;
    ptr = (char *)ptr + pHead->mData_ofs;
    size -= pHead->mData_ofs;
    data_size = pHead->mData_end - pHead->mData_ofs;
    switch (id) {
    case 0:
    case 2:
    case 8:
    case 3:
    case 5:
    case 9:
        pDes_data = get_data(id);
        if (pDes_data->mpMes_data) {
            DAT_004ec4bc.free(pDes_data->mpMes_data);
            pDes_data->mpMes_data = 0;
        }
        if (pHead->mType == 48) {
            unsigned int num;
            num = (unsigned int)data_size >> 3;
            data_size = num * 6;
            pDat = (tagMOJIDATAINFO *)DAT_004ec4bc.malloc(data_size, 16);
            if (pDat != 0) {
                pDes_data->make_diet_data(pDat, (tagMOJIDATAINFO_RICH *)ptr, num);
            }
        } else {
            pDat = (tagMOJIDATAINFO *)DAT_004ec4bc.malloc(size, 16);
            if (pDat) {
                memcpy(pDat, ptr, size);
            }
        }
        list_num = mess_num_get(pDat, data_size);
        if (list_num > 0) {
            if (pDes_data->mppMess_list) {
                DAT_004ec4bc.free(pDes_data->mppMess_list);
                pDes_data->mppMess_list = 0;
            }
            ppMes_list = (tagMOJIDATAINFO **)DAT_004ec4bc.malloc(list_num * 4, 16);
            if (ppMes_list) {
                pDes_data->mMess_num = list_num;
                pDes_data->mpMes_data = pDat;
                pDes_data->mData_size = data_size;
                pDes_data->make_mess_list(ppMes_list);
            }
        } else {
            pDes_data->mMess_num = 0;
        }
        break;
    default:
        pDes_data = get_data(id);
        if (pHead->mType == 48) {
            pSrc = (tagMOJIDATAINFO_RICH *)DAT_004bd6c0.malloc(data_size, 16);
            if (!pSrc) {
                return ptr;
            }
            memcpy(pSrc, ptr, data_size);
            data_size = (unsigned int)data_size >> 3;
            pDes_data->make_diet_data((tagMOJIDATAINFO *)ptr, pSrc, data_size);
            DAT_004bd6c0.free(pSrc);
            data_size *= 6;
            ppMes_list = (tagMOJIDATAINFO **)(((unsigned int)ptr + data_size + 16) & ~15);
        } else {
            ppMes_list = (tagMOJIDATAINFO **)(((unsigned int)ptr + size + 16) & ~15);
        }
        pDat = (tagMOJIDATAINFO *)ptr;
        list_num = mess_num_get(pDat, data_size);
        if (list_num > 0) {
            pDes_data->mMess_num = list_num;
            pDes_data->mpMes_data = pDat;
            pRet = ppMes_list + list_num;
            pDes_data->mData_size = data_size;
            pDes_data->make_mess_list(ppMes_list);
        } else {
            pDes_data->mMess_num = 0;
        }
        break;
    }
    pHead->mColor_mode = 1;
    pHead->m1e = 1;
    pHead->mMess_num = list_num;
    pHead->m1f = 0;
    pHead->m18 = 0;
    if (id != 6 && id != 7) {
        if (!pHead->mTex_w) pHead->mTex_w = 512;
        if (!pHead->mTex_h) pHead->mTex_h = 512;
    }
    switch (id) {
    default:
        get_data(id)->mTi.pTex0 = DAT_004ecd50.get_tex_handle(0, 272);
        get_data(id)->mTi.pTex1 = DAT_004ecd50.get_tex_handle(3, 1808);
        break;
    case 6:
    case 7:
        get_data(id)->mTi.pTex0 = DAT_004ecd50.get_tex_handle(3, 1296);
        break;
    }
    pTi = &pDes_data->mTi;
    switch (pHead->mColor_mode) {
    case 0:
        pTi->mMoji_byte = 1;
        break;
    case 1:
        pTi->mMoji_byte = 2;
        break;
    case 2:
        pTi->mMoji_byte = 4;
        break;
    case 3:
        pTi->mMoji_byte = 8;
        break;
    }
    pTi->mMoji_w = pHead->mMoji_w;
    pTi->mMoji_h = pHead->mMoji_h;
    pTi->mMoji_x_num = (pHead->mTex_w / pTi->mMoji_w) & ~1;
    pTi->mMoji_y_num = pHead->mTex_h / pTi->mMoji_h;
    pTi->mMoji_num = pTi->mMoji_byte * (pTi->mMoji_x_num * pTi->mMoji_y_num);
    mData_id = id;
    return pRet;
}

#endif
