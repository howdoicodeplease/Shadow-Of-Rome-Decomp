class classEMNPC_CORE {
public:
    char pad0[0x450];
    unsigned char m450;
    char pad1[0x478 - 0x451];
    int* m478;
    char pad2[0x77c - 0x47c];
    signed char m77c;
    char pad3[0x7c5 - 0x77d];
    signed char m7c5;
};

class classENEMY_MAN {
public:
    char pad0[0x10];
    int m10;
    char pad1[0x2a4 - 0x14];
    int m2a4[18];
    int m2ec[256];
    void kill_set(classEMNPC_CORE* pEm);
};

void classENEMY_MAN::kill_set(classEMNPC_CORE* pEm)
{
    if (pEm->m77c == 0) {
        pEm->m77c = 1;
        int idx = pEm->m450;
        this->m2a4[idx]++;
        int idx2 = pEm->m450;
        if (pEm->m7c5 != 0) {
            int* p = (int *)((char*)this + 0x2ec) + idx2;
            if (*p != 0) {
                (*p)--;
            }
            pEm->m7c5 = 0;
        }
        int* pData = pEm->m478;
        if (pData != 0) {
            unsigned char type = *(unsigned char *)((char*)pData + 1);
            switch (type) {
            case 0:
            case 4:
                this->m10++;
                break;
            }
        }
    }
}
