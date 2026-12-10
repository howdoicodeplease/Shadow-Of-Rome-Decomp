// Recovered from c_sndsys.cpp: route_se_set at 0x22c770, 288 bytes.
// Fable clean C

#ifndef RECOVERED_ROUTE_SE_SET_CPP
#define RECOVERED_ROUTE_SE_SET_CPP

// classSNDSYS::route_se_set  0x22c770  (288 bytes)  from c_sndsys.cpp
// Copies the route sound table into a fresh heap block and starts the
// sound of every active entry, once per distinct sound id.

struct RSE_DATA {
    union {
        unsigned int mId;    // +0x0
        unsigned char mFlag; // +0x0
    };
    unsigned char _pad_4[0x10 - 0x4];
    float mPos[4];           // +0x10
    unsigned char _pad_20[0x30 - 0x20];
};

class classHEAP {
public:
    unsigned int *malloc(unsigned int size, int align);
};

class classSNDSYS {
public:
    unsigned char _pad_0[0x3200];
    RSE_DATA *mpRse_data; // +0x3200
    void route_se_set(void *pData);
};

extern classHEAP DAT_004bd6c0;

extern "C" void memcpy(void *, void *, unsigned int);
void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

void classSNDSYS::route_se_set(void *pData)
{
    unsigned int cnt0;
    unsigned int cnt1;
    unsigned int cnt2;
    unsigned int gitr;
    RSE_DATA *pRse;
    unsigned int root_status[32];

    cnt1 = 32;
    do {
        cnt1--;
        root_status[cnt1] = 0;
    } while (cnt1);
    mpRse_data = (RSE_DATA *)DAT_004bd6c0.malloc(0x600, 16);
    if (mpRse_data == 0)
        return;
    memcpy(mpRse_data, pData, 0x600);
    pRse = mpRse_data;

    for (cnt0 = 0, cnt2 = 0; cnt0 < 32; cnt0++, pRse++) {
        if (pRse->mFlag) {
            gitr = pRse->mId;
            for (cnt1 = 0; cnt1 < 32; cnt1++) {
                if (gitr == root_status[cnt1])
                    goto next;
            }
            root_status[cnt2] = gitr;
            se_call(gitr, cnt2 | 0x8000000, pRse->mPos, 8, 0, 0);
            cnt2++;
        }
    next:;
    }
}

#endif
