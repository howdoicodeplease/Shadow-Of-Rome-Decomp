// Recovered from c_colosseum.cpp: Colosseum_start_demo05 at 0x36dbe0, 408 bytes.
// colosseum start demo 05: font demo, timer, bgm start and flag restore

#ifndef RECOVERED_COLOSSEUM_START_DEMO05_CPP
#define RECOVERED_COLOSSEUM_START_DEMO05_CPP

class classCTRL;

class classBGM_TASK {
public:
    void bgm_play_start(unsigned char, unsigned char, unsigned short, float, unsigned short, char *);
};

class classCOLOSSEUM {
public:
    unsigned char _pad_0[2];
    unsigned char mRno2; // +0x2
    unsigned char mRno3; // +0x3
    unsigned char _pad_4[16];
    short mTimer0; // +0x14
};

extern classBGM_TASK DAT_00555680;
extern unsigned int DAT_004ea168;
extern unsigned int DAT_004ea184;
extern unsigned int DAT_004ea188;
extern unsigned int DAT_004ea18c;
extern unsigned int DAT_004ea190;
extern unsigned int DAT_004ea194;

classCTRL *Colosseum_demo_font_set(int, int, int);

int Colosseum_start_demo05(classCOLOSSEUM *pColo)
{
    switch (pColo->mRno2) {
    case 0:
        DAT_004ea168 |= 0x400;
        DAT_004ea188 |= 0x46108000;
        DAT_004ea184 |= 0x46108000;
        pColo->mTimer0 = 150;
        Colosseum_demo_font_set(5, 0, pColo->mTimer0);
        pColo->mRno2++;
    case 1:
        if (--pColo->mTimer0 <= 0) {
            pColo->mRno2++;
        }
        break;
    case 2:
        DAT_00555680.bgm_play_start(1, 0, 229, 0.0f, 0xfff0, 0);
        Colosseum_demo_font_set(7, 0, 120);
        DAT_004ea188 &= 0xb9ef7fff;
        DAT_004ea184 = DAT_004ea188 | DAT_004ea18c | DAT_004ea190 | DAT_004ea194;
        DAT_004ea168 &= ~0x400;
        pColo->mRno2 = 0;
        pColo->mRno3 = 0;
        return 1;
    }
    return 0;
}

#endif
