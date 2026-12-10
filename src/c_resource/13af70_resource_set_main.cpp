// Recovered from c_resource.cpp: resource_set_main at 0x13af70, 432 bytes.
// group2: res type switch then mdr entry

// classRESOURCE::resource_set_main at 0x13af70, 432 bytes.

#ifndef RECOVERED_RESOURCE_SET_MAIN_CPP
#define RECOVERED_RESOURCE_SET_MAIN_CPP

class classMDR_MAN;

struct FILE_LINK_INFO {
    unsigned char mGroup;           // +0x0
    unsigned char mId;              // +0x1
    unsigned char mType;            // +0x2
    unsigned char mNo;              // +0x3
    unsigned char _pad_4[4];
    int mSize;                      // +0x8
    unsigned int mAttr;             // +0xc
};

class classRESOURCE {
public:
    unsigned char _pad_0[0x31c];
    unsigned char *mpFont;          // +0x31c
    int res_man_entry(unsigned char, unsigned char, unsigned char, unsigned char, unsigned char);
    unsigned char * resource_set_main(FILE_LINK_INFO * pFile_info, unsigned char * pSrc, unsigned char res_type);
};

extern classMDR_MAN DAT_004b1bf8 __attribute__((section(".sdata")));

extern "C" int entry(classMDR_MAN *, void *, unsigned char, unsigned char, unsigned char, unsigned char, unsigned int, unsigned char);

unsigned char * classRESOURCE::resource_set_main(FILE_LINK_INFO * pFile_info, unsigned char * pSrc, unsigned char res_type)
{
    unsigned char * pBuff;
    unsigned char mdr_man_entry_type;
    unsigned char type;

    mdr_man_entry_type = 255;
    switch (pFile_info->mGroup) {
    case 139:
    case 140:
        type = 3;
        break;
    case 144:
        type = 7;
        break;
    case 129:
        type = 4;
        break;
    case 147:
        type = 5;
        break;
    case 128:
        type = 6;
        break;
    default:
        type = 1;
        break;
    }
    if (res_man_entry(type, pFile_info->mGroup, pFile_info->mId, pFile_info->mType, pFile_info->mNo) == -2)
        return pSrc;
    switch (res_type) {
    case 1:
        if (pFile_info->mGroup == 139 && pFile_info->mId == 0) {
            if (mpFont) {
                pBuff = 0;
                break;
            }
            mpFont = pSrc;
            mdr_man_entry_type = 1;
            pBuff = pSrc;
        } else {
            pBuff = pSrc;
            mdr_man_entry_type = 1;
        }
        break;
    case 2:
        pBuff = pSrc;
        mdr_man_entry_type = 1;
        break;
    default:
        pBuff = 0;
        break;
    }
    if (pBuff) {
        entry(&DAT_004b1bf8, pBuff, pFile_info->mGroup, pFile_info->mId, pFile_info->mType, pFile_info->mNo, pFile_info->mAttr, mdr_man_entry_type);
        pSrc += pFile_info->mSize;
    }
    return pSrc;
}

#endif
