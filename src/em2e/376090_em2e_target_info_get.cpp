// Recovered from em2e.cpp: em2e_target_info_get at 0x376090, 192 bytes.
// group3 clean C

#ifndef RECOVERED_EM2E_TARGET_INFO_GET_CPP
#define RECOVERED_EM2E_TARGET_INFO_GET_CPP

struct EM2E_FREE {
    int m0;
    float m4;
    float m8;
    unsigned char _pad_c[0x25 - 0xc];
    unsigned char m25;
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x9a0];
    EM2E_FREE mFree;               // +0x9a0
    unsigned char _pad_9ca[0x9c4 - 0x9a0 - sizeof(EM2E_FREE)];
    unsigned char m9c4;            // +0x9c4
};

void em2e_target_info_get(classEMNPC_EX *pEm)
{
    float dist;
    int mode;
    EM2E_FREE *pFree;

    pFree = &pEm->mFree;
    mode = pEm->m9c4;
    if (mode) {
        if (mode == 1)
            dist = pFree->m4;
        else if (mode == 2)
            dist = pFree->m8;
        else
            dist = 0.0f;
        if (dist > 1200.0f)
            pFree->m25 = 4;
        else if (dist > 500.0f)
            pFree->m25 = 3;
        else if (dist > 170.0f)
            pFree->m25 = 2;
        else
            pFree->m25 = 1;
    } else {
        pFree->m25 = 0;
    }
}

#endif
