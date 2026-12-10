// Recovered from c_effect_common.cpp: data_load at 0x1ec1d0, 624 bytes.
// small clean C

// classEFC_SYS_COMMON::data_load  0x1ec1d0  (624 bytes)
// Loads one effect data block into the effect info table, indexed by
// DAT_004fe300[Id][Type]. Ids 0-7 are resident: an entry already registered
// for Id/Type reuses its slot, otherwise a new resident slot is taken, and
// the data goes to the shared buffer (both buffer ends advance). Higher Ids
// are overlay data: when already loaded only the texture handle is
// refreshed, otherwise the next overlay slot and the overlay buffer are
// used. The data is then copied into place. (The fixed-area branch for
// Ids 8 and up inside the resident path is unreachable, as in retail.)

#ifndef RECOVERED_DATA_LOAD_CPP
#define RECOVERED_DATA_LOAD_CPP


class classTEX_HANDLE;

struct EFC_INFO {
    unsigned char mId;              // +0x0
    unsigned char mType;            // +0x1
    unsigned char _pad_2[2];
    unsigned int *mpBuff;           // +0x4
    unsigned int mSize;             // +0x8
    classTEX_HANDLE *mpTex;         // +0xc
};

class classEFC_SYS_COMMON {
public:
    unsigned char mResident_info_num; // +0x0
    unsigned char mOverlay_info_num; // +0x1
    unsigned char _pad_2[0x70 - 0x2];
    unsigned int *mpBuff0;          // +0x70
    unsigned int *mpBuff1;          // +0x74
    void data_load(unsigned char *pBuff, unsigned char Id, unsigned char Type, unsigned int Size);
};

extern EFC_INFO DAT_004fe100[32];
extern unsigned char DAT_004fe300[][16];
extern unsigned int DAT_004f6100[];
extern unsigned char DAT_004ecd50[];

extern "C" void *memcpy(void *, const void *, unsigned int);
class classVRAM { public: classTEX_HANDLE *get_tex_handle(unsigned char, unsigned int); };

void classEFC_SYS_COMMON::data_load(unsigned char *pBuff, unsigned char Id, unsigned char Type, unsigned int Size)
{
    EFC_INFO *pInfo;
    unsigned char index;

    if (Id >= 8) {
        pInfo = &DAT_004fe100[DAT_004fe300[Id][Type]];
        if (pInfo->mId == Id && pInfo->mType == Type) {
            pInfo->mpTex = ((classVRAM *)DAT_004ecd50)->get_tex_handle(3, (Type << 16) + (Id << 8) + 17);
            return;
        }
    }
    if (Id < 8) {
        pInfo = &DAT_004fe100[DAT_004fe300[Id][Type]];
        if (pInfo->mId != Id || pInfo->mType != Type)
            index = mResident_info_num++;
        else
            index = DAT_004fe300[pInfo->mId][pInfo->mType];
    } else {
        index = mResident_info_num + mOverlay_info_num;
        mOverlay_info_num++;
    }
    DAT_004fe300[Id][Type] = index;
    pInfo = &DAT_004fe100[index];
    pInfo->mId = Id;
    pInfo->mType = Type;
    pInfo->mSize = Size >> 2;
    if (Id < 8) {
        if (Id < 8) {
            pInfo->mpBuff = mpBuff0;
            mpBuff0 = mpBuff1 = pInfo->mpBuff + (Size >> 2);
            pInfo->mpTex = ((classVRAM *)DAT_004ecd50)->get_tex_handle(0, (Type << 16) + (Id << 8) + 17);
        } else {
            pInfo->mpBuff = DAT_004f6100 + (8192 - -(Id - 8) * 512);
            pInfo->mpTex = ((classVRAM *)DAT_004ecd50)->get_tex_handle(0, (Type << 16) + (Id << 8) + 17);
        }
    } else {
        pInfo->mpBuff = mpBuff1;
        mpBuff1 = pInfo->mpBuff + (Size >> 2);
        pInfo->mpTex = ((classVRAM *)DAT_004ecd50)->get_tex_handle(3, (Type << 16) + (Id << 8) + 17);
    }
    memcpy(pInfo->mpBuff, pBuff, Size);
}

#endif
