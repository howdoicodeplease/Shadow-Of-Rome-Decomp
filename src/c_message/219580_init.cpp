// Recovered from c_message.cpp: init at 0x219580, 476 bytes.
// init

#ifndef RECOVERED_INIT_CPP
#define RECOVERED_INIT_CPP

// classMESSAGE::init at 0x219580 (c_message.cpp).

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
    unsigned char _pad_0[0x4c60];
    void * mpWork;                  // +0x4c60
    classMESSDATA mData[10];        // +0x4c64
    unsigned char _pad_4e6c[0x4e78 - 0x4e6c];
    unsigned int m4e78;             // +0x4e78
    unsigned char _pad_4e7c[0x4efc - 0x4e7c];
    unsigned char m4efc;            // +0x4efc
    unsigned char _pad_4efd[2];
    unsigned char m4eff;            // +0x4eff
    unsigned char _pad_4f00;
    unsigned char m4f01;            // +0x4f01
    unsigned char _pad_4f02[6];
    unsigned char m4f08;            // +0x4f08
    unsigned char _pad_4f09[0x4f52 - 0x4f09];
    unsigned short m4f52;           // +0x4f52
    unsigned char _pad_4f54[4];
    unsigned int m4f58;             // +0x4f58
    unsigned char _pad_4f5c[0x4f74 - 0x4f5c];
    unsigned short mPrint_num;      // +0x4f74
    unsigned char _pad_4f76[0x4f82 - 0x4f76];
    short m4f82;                    // +0x4f82
    short m4f84;                    // +0x4f84
    int init(unsigned char list_type, unsigned int flag);
    int reset(void);
};

static inline void data_clear(classMESSDATA * pData)
{
    pData->mpMes_data = 0;
    pData->mMess_num = 0;
    pData->mppMess_list = 0;
    pData->mData_size = 0;
}

int classMESSAGE::init(unsigned char list_type, unsigned int flag)
{
    int i;

    if (list_type == 0) {
        for (i = 0; i < 10; i++) {
            data_clear(&mData[i]);
        }
    } else {
        data_clear(&mData[1]);
        data_clear(&mData[4]);
        data_clear(&mData[6]);
        data_clear(&mData[7]);
    }
    m4f58 = 0xc00;
    m4f01 = 0;
    m4f01 |= 2;
    m4f52 = 0;
    m4f52 |= 0x60;
    m4eff = 96;
    m4f82 = 0;
    m4e78 = 0;
    m4efc = 0;
    m4f84 = 0;
    if (flag & 1) {
        m4f01 |= 4;
    }
    if (flag & 2) {
        m4f58 |= 0x2000;
    }
    if (flag & 4) {
        m4f58 |= 0x8000;
    }
    if (flag & 8) {
        m4f58 |= 0x4000;
    }
    if (flag & 0x10) {
        m4f52 |= 3;
    }
    if (flag & 0x20) {
        m4f52 |= 4;
    }
    if (flag & 0x40) {
        m4f52 |= 0x200;
    }
    reset();
    mPrint_num = 0;
    m4f08 = 0;
    mpWork = (unsigned char *)this + 24;
    return 0;
}

#endif
