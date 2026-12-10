// Recovered from c_sndsys.cpp: data_divide_set at 0x22c890, 1488 bytes.
// clean C; pData32++ twice (not +=2) keeps pointer walk unfolded

#ifndef RECOVERED_DATA_DIVIDE_SET_CPP
#define RECOVERED_DATA_DIVIDE_SET_CPP

struct FILE_LINK_INFO {
    unsigned char m0;
    unsigned char mType;            // +0x1
    unsigned char mSub;             // +0x2
    unsigned char mNo;              // +0x3
};

struct SLOT_MANAGER {
    unsigned int m0;                // +0x0
    unsigned int m4;                // +0x4
    unsigned int m8;                // +0x8
    unsigned int mC;                // +0xc
    unsigned int m10;               // +0x10
    unsigned int m14;               // +0x14
    unsigned int m18;               // +0x18
    unsigned char m1c;              // +0x1c
    unsigned char m1d;              // +0x1d
    unsigned char m1e;              // +0x1e
    signed char m1f;                // +0x1f
    unsigned char mType;            // +0x20
    unsigned char _pad_21[3];
    unsigned int m24;               // +0x24
    unsigned int m28;               // +0x28
    unsigned int m2c;               // +0x2c
    unsigned int m30;               // +0x30
    unsigned int m34;               // +0x34
    unsigned int m38;               // +0x38
    unsigned int m3c;               // +0x3c
    unsigned int m40;               // +0x40
    unsigned int m44;               // +0x44
};

class classSNDSYS {
public:
    SLOT_MANAGER mSlot[48];         // +0x0
    unsigned char _pad_d80[0x2fd0 - 0xd80];
    unsigned int m2fd0[48];         // +0x2fd0
    unsigned int m3090[4];          // +0x3090
    unsigned int m30a0[48];         // +0x30a0
    unsigned char _pad_3160[0x3175 - 0x3160];
    unsigned char mDivide_rno;      // +0x3175
    unsigned char mDivide_cnt;      // +0x3176
    unsigned char _pad_3177[5];
    unsigned int m317c;             // +0x317c
    unsigned int m3180;             // +0x3180
    unsigned char _pad_3184[0x31c0 - 0x3184];
    int mDivide_id;                 // +0x31c0
    int data_divide_set(FILE_LINK_INFO *pFli, unsigned char *pBuff, unsigned char flg);
};

extern unsigned char DAT_004b0d60[] __attribute__((section(".sdata")));
extern unsigned int DAT_00458700[];
extern char DAT_0049f3d0[];
extern char DAT_0049f3f0[];
extern "C" void FUN_00126f60(char *, ...);

int classSNDSYS::data_divide_set(FILE_LINK_INFO *pFli, unsigned char *pBuff, unsigned char flg)
{
    unsigned char Divide_id;
    unsigned char mem_check;
    unsigned int *pData32;
    unsigned short *pData16;
    unsigned char *pData8;
    SLOT_MANAGER *pSlot;
    unsigned int bd_size;

    mem_check = 0;
    if (pFli->mType == 15) {
        if (pFli->mSub == 255)
            Divide_id = 7;
        else
            Divide_id = pFli->mSub;
    } else {
        Divide_id = DAT_004b0d60[pFli->mType];
    }
    if (flg == 1) Divide_id = 7;
    mDivide_rno = 0;
    switch (Divide_id) {
    case 0:
        pSlot = &mSlot[pFli->mNo];
        pSlot->m1f = pFli->mNo;
        pSlot->m1c = pFli->mType;
        pSlot->m1d = pFli->mSub;
        pSlot->m1e = pFli->mNo;
        pData32 = (unsigned int *)pBuff;
        pData16 = (unsigned short *)pBuff;
        pData8 = pBuff;
        pSlot->mC = pData32[1];
        pData32++; pData32++;
        pSlot->m2c = pData32[0];
        pSlot->m34 = pData32[1];
        pData32++; pData32++;
        pSlot->m38 = 128;
        pSlot->m3c = pData32[1];
        pData32++; pData32++;
        pSlot->m40 = pData32[0];
        pSlot->m44 = pData32[1];
        pSlot->m0 = pData16[0];
        pSlot->m4 = pData16[1];
        pSlot->m10 = (unsigned int)(pData8 += pSlot->m38);
        pSlot->m14 = (unsigned int)(pData8 += pSlot->m3c);
        pSlot->m18 = (unsigned int)(pData8 + pSlot->m40);
        pSlot->m8 = m3090[pSlot->m1f];
        pSlot->m28 = m30a0[pSlot->m1f];
        pSlot->m30 = m3180;
        pSlot->mType = 0;
        pSlot->m24 = (pSlot->m34 >> 8) + ((pSlot->m34 & 0xff) != 0);
        if (pSlot->mC > 4096) mem_check |= 1;
        if (pSlot->m2c > 4608) mem_check |= 4;
        if (pSlot->m24 > m317c) mem_check |= 0x10;
        break;
    case 4:
    case 5:
        pSlot = &mSlot[Divide_id];
        pSlot->m1f = Divide_id;
        pSlot->m1c = pFli->mType;
        pSlot->m1d = pFli->mSub;
        pSlot->m1e = pFli->mNo;
        pData32 = (unsigned int *)pBuff;
        pSlot->m38 = 128;
        pSlot->mC = pData32[1];
        pData32++; pData32++;
        pSlot->m2c = pData32[0];
        pSlot->m34 = pData32[1];
        pData32++; pData32++;
        pSlot->m3c = pData32[0];
        pSlot->m40 = pData32[1];
        pData32++; pData32++;
        pSlot->m44 = pData32[0];
        pData8 = pBuff;
        pData8 += pSlot->m38;
        pSlot->m10 = (unsigned int)pData8;
        pData8 += pSlot->m3c;
        pSlot->m14 = (unsigned int)pData8;
        pData8 += pSlot->m40;
        pSlot->m18 = (unsigned int)pData8;
        pSlot->m8 = m2fd0[pSlot->m1f];
        pSlot->m28 = m30a0[pSlot->m1f];
        pSlot->m30 = DAT_00458700[pSlot->m1f];
        pSlot->mType = 1;
        if (pSlot->mC > 2048) mem_check |= 2;
        if (pSlot->m2c > 4608) mem_check |= 4;
        switch (Divide_id) {
        case 4:
            bd_size = 0x1ac00;
            break;
        case 5:
            bd_size = 0x18400;
            break;
        }
        if (pSlot->m34 > bd_size) mem_check |= 8;
        break;
    case 9:
    case 10:
    case 11:
    case 6:
    case 7:
    case 8:
    case 12:
    case 13:
    case 254:
    case 14:
    case 15:
        pSlot = &mSlot[mDivide_cnt];
        pSlot->m1f = mDivide_cnt;
        pSlot->m1c = pFli->mType;
        pSlot->m1d = pFli->mSub;
        pSlot->m1e = pFli->mNo;
        pData32 = (unsigned int *)pBuff;
        pSlot->m38 = 128;
        pSlot->mC = pData32[1];
        pData32++; pData32++;
        pSlot->m2c = pData32[0];
        pSlot->m34 = pData32[1];
        pData32++; pData32++;
        pSlot->m3c = pData32[0];
        pSlot->m40 = pData32[1];
        pData32++; pData32++;
        pSlot->m44 = pData32[0];
        pData8 = pBuff;
        pData8 += pSlot->m38;
        pSlot->m10 = (unsigned int)pData8;
        pData8 += pSlot->m3c;
        pSlot->m14 = (unsigned int)pData8;
        pData8 += pSlot->m40;
        pSlot->m18 = (unsigned int)pData8;
        pSlot->m8 = m2fd0[pSlot->m1f];
        pSlot->m28 = m30a0[pSlot->m1f];
        pSlot->m30 = m3180;
        pSlot->mType = 2;
        pSlot->m24 = (pSlot->m34 >> 8) + ((pSlot->m34 & 0xff) != 0);
        if (pSlot->mC > 2048) mem_check |= 2;
        if (pSlot->m2c > 4608) mem_check |= 4;
        if (pSlot->m24 > m317c) mem_check |= 0x10;
        if (m3180 + pSlot->m34 >= 0x1f8000) {
            mem_check |= 0x10;
            FUN_00126f60(DAT_0049f3d0, m3180 + pSlot->m34 - 0x1f8000);
            if (0x1f8000 - (m3180 + pSlot->m34) < 4096)
                FUN_00126f60(DAT_0049f3f0);
        }
        break;
    }
    if (pSlot->m1f == 48) {
        pSlot->m1f = -1;
        pSlot->m1c = 255;
        pSlot->m1d = 255;
        pSlot->m1e = 255;
        mDivide_id = -1;
        return -1;
    }
    if (mem_check == 0) {
        mDivide_id = pSlot->m1f;
        return pSlot->m1f;
    }
    pSlot->m1f = -1;
    pSlot->m1c = 255;
    pSlot->m1d = 255;
    pSlot->m1e = 255;
    mDivide_id = -1;
    return -1;
}

#endif
