// Recovered from area206.cpp: area206_chain_gravity_add at 0x40c020, 336 bytes.
// exact; unsigned-index member inline stops strength reduction

#ifndef RECOVERED_AREA206_CHAIN_GRAVITY_ADD_CPP
#define RECOVERED_AREA206_CHAIN_GRAVITY_ADD_CPP

struct CHAIN_PT {
    float x;
    float y;
};

struct CHAIN_LINK {
    unsigned char flag;
    char pad1[2];
    unsigned char num;
    char pad4[0x20 - 4];
    CHAIN_PT *pPt[1];
};

struct CHAIN_HEAD {
    char pad0[4];
    unsigned char num;
    char pad5[0x10 - 5];
    CHAIN_LINK *pLink[1];
    CHAIN_LINK *link(unsigned int n) { return pLink[n]; }
};

class classCHAIN {
public:
    char pad0[8];
    CHAIN_HEAD *pHead;
};

struct ACTOR {
    char pad0[0x22c];
    classCHAIN *pChain;
};

extern ACTOR *DAT_0053e340[];

void area206_chain_gravity_add(int actor_no, float add)
{
    int i;
    int i_max;
    int j;
    int j_max;
    classCHAIN *pChain;

    pChain = DAT_0053e340[actor_no]->pChain;
    if (pChain) {
        i_max = pChain->pHead->num;
        for (i = 0; i < i_max; i++) {
            CHAIN_LINK *pLink = pChain->pHead->link(i);
            if (!(pLink->flag & 1)) {
                j_max = pLink->num;
                for (j = 0; j < j_max; j++)
                    pLink->pPt[j]->y += add;
            }
        }
    }
}

#endif
