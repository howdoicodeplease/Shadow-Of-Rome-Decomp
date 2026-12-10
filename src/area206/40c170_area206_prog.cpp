// area206_prog  0x40c170  (220 bytes)  from area206.cpp
// area206_prog.  A zero rno returns.  Otherwise the byte state at 0x4ea0d0
// selects: case 0 checks the u16 at 0x53e320 == 187 and, on match, adds gravity
// -1.6 at chain 7 then advances the state; case 1 advances the state and falls
// through into case 2, which checks the same u16 == 255 and adds gravity 1.6 at
// chain 7 then advances; case 3 does nothing.
//
// The call is area206_chain_gravity_add(int, float): chain 7 in a0 and the
// float in f12.

class classAREA {
};

extern unsigned char DAT_004ea0d0;
extern unsigned short DAT_0053e320;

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

static void area206_chain_gravity_add(int actor_no, float add)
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



void area206_prog(classAREA *p, int a1)
{
    if (a1 == 0)
        return;
    switch (DAT_004ea0d0) {
    case 0:
        if (DAT_0053e320 == 187) {
            area206_chain_gravity_add(7, -1.6f);
            DAT_004ea0d0++;
        }
        break;
    case 1:
        DAT_004ea0d0++;
    case 2:
        if (DAT_0053e320 == 255) {
            area206_chain_gravity_add(7, 1.6f);
            DAT_004ea0d0++;
        }
        break;
    case 3:
        break;
    }
}
