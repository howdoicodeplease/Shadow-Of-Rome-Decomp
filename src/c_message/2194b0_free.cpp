// Recovered from c_message.cpp: free at 0x2194b0, 200 bytes.
// free

#ifndef RECOVERED_FREE_CPP
#define RECOVERED_FREE_CPP

// classMESSAGE::free at 0x2194b0 (c_message.cpp).

class tagMOJIDATAINFO;

struct classMESSDATA {
    tagMOJIDATAINFO * mpMes_data;   // +0x00
    tagMOJIDATAINFO ** mppMess_list; // +0x04
    unsigned int mMess_num;         // +0x08
    unsigned int mData_size;        // +0x0c
    char _pad_10[0x34 - 0x10];
};

class classMESSAGE {
public:
    char _pad_0[0x4c64];
    classMESSDATA mData[10];        // +0x4c64
    void free(void);
};

extern int DAT_004ec4bc;

extern "C" void FUN_0012c5c0(void *, void *);

void classMESSAGE::free(void)
{
    classMESSDATA * pDes_data;
    int id;

    for (id = 0; id < 10; id++) {
        pDes_data = &mData[id];
        switch (id) {
        case 0:
        case 2:
        case 8:
        case 3:
        case 5:
        case 9:
            if (pDes_data->mpMes_data) {
                FUN_0012c5c0(&DAT_004ec4bc, pDes_data->mpMes_data);
                pDes_data->mpMes_data = 0;
            }
            if (pDes_data->mppMess_list) {
                FUN_0012c5c0(&DAT_004ec4bc, pDes_data->mppMess_list);
                pDes_data->mppMess_list = 0;
            }
            break;
        }
        pDes_data->mpMes_data = 0;
        pDes_data->mppMess_list = 0;
    }
}

#endif
