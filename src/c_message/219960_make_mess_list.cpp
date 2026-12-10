// Recovered from c_message.cpp: make_mess_list at 0x219960, 168 bytes.
// make_mess_list

#ifndef RECOVERED_MAKE_MESS_LIST_CPP
#define RECOVERED_MAKE_MESS_LIST_CPP

// classMESSDATA::make_mess_list at 0x219960 (c_message.cpp).

struct tagMOJIDATAINFO {
    signed char mCode;              // +0x0
    unsigned char _pad_1[4];
    unsigned char mFlag;            // +0x5
};

class classMESSDATA {
public:
    tagMOJIDATAINFO * mpMes_data;   // +0x00
    tagMOJIDATAINFO ** mppMess_list; // +0x04
    unsigned int mMess_num;         // +0x08
    unsigned int mData_size;        // +0x0c
    tagMOJIDATAINFO ** make_mess_list(tagMOJIDATAINFO ** ppMes);
};

tagMOJIDATAINFO ** classMESSDATA::make_mess_list(tagMOJIDATAINFO ** ppMes)
{
    tagMOJIDATAINFO * pData;
    unsigned int size;
    unsigned int i;

    if (!mpMes_data) {
        mppMess_list = 0;
        ppMes = 0;
    } else {
        mppMess_list = ppMes;
        size = 0;
        pData = mpMes_data;
        for (i = 0; i < mMess_num; i++) {
            *ppMes = pData;
            while (!(pData->mFlag & 4) || pData->mCode != 1) {
                size += 6;
                pData++;
                if (size > mData_size) {
                    return 0;
                }
            }
            pData++;
            ppMes++;
        }
    }
    return ppMes;
}

#endif
