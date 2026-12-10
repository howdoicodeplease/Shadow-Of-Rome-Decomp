// Recovered from oma2.cpp: oma2_move at 0x3a1090, 156 bytes.
// FLAG_CHK pointer inline orders index before mask

// Recovered from oma2.cpp: oma2_move at 0x3a1090, 156 bytes.

#ifndef RECOVERED_OMA2_MOVE_CPP
#define RECOVERED_OMA2_MOVE_CPP

class classOM {
public:
    char pad0[0x14];
    unsigned char m14;
    unsigned char m15;
    unsigned char m16;
    unsigned char m17;
    unsigned char m18;
    char pad19[0x270 - 0x19];
    unsigned short m270;
    unsigned short m272;
};

extern unsigned int DAT_00552230[];

void oma2_open(classOM *pOm);
void se_call_obj_door(unsigned char, unsigned int);

static inline unsigned int FLAG_CHK(unsigned int * tbl, unsigned int no)
{
    unsigned int * p = &tbl[no >> 5];

    return *p & (1 << (no & 0x1f));
}

void oma2_move(classOM* pOm)
{
    switch (pOm->m16) {
    case 0:
        if (FLAG_CHK(DAT_00552230, pOm->m18 + 0x3a)) {
            pOm->m270 = 30;
            pOm->m272 = 1;
            pOm->m14 = 1;
            pOm->m15 = 1;
            pOm->m16 = 1;
            pOm->m17 = 0;
            se_call_obj_door(5, (unsigned int)pOm);
        }
        break;
    case 1:
        oma2_open(pOm);
        break;
    }
}

#endif
