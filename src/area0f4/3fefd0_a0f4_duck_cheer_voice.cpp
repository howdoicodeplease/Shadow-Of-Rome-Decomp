// Recovered from area0f4.cpp: a0f4_duck_cheer_voice at 0x3fefd0, 520 bytes.

#ifndef RECOVERED_A0F4_DUCK_CHEER_VOICE_CPP
#define RECOVERED_A0F4_DUCK_CHEER_VOICE_CPP

struct DUCK_OBJ {
    unsigned char m0;
    char pad1[0x30 - 1];
    unsigned long m30;
};
struct DUCK_LINK {
    DUCK_LINK *pNext;
    DUCK_OBJ *pObj;
};

class classAREA {
public:
    char pad0[8];
    short m8;
};

void se_call(unsigned int id, unsigned int no, float *pPos, unsigned int a, signed char b, unsigned char c);

extern int DAT_004b2074 __attribute__((section(".sdata")));
extern int DAT_004b2078 __attribute__((section(".sdata")));
extern int DAT_004b207c __attribute__((section(".sdata")));
extern DUCK_LINK *DAT_004e69e8;
extern int DAT_004be32c;

void a0f4_duck_cheer_voice(classAREA *pArea)
{
    DUCK_LINK *p;
    DUCK_OBJ *pObj;
    int hit = 0;

    if (DAT_004b2074 <= 0) {
        p = DAT_004e69e8;
        while (p != 0) {
            pObj = p->pObj;
            p = p->pNext;
            if (!(pObj->m0 & 8) && (pObj->m30 & 1)) {
                hit = 1;
                break;
            }
        }
    } else {
        DAT_004b2074--;
    }
    if (DAT_004b207c > 0) {
        DAT_004b207c--;
    }
    if (hit) {
        if (DAT_004b207c >= 0) {
            if (DAT_004b2078 < 99) {
                DAT_004b2078++;
            }
        } else {
            DAT_004b2078 = 0;
        }
        switch (DAT_004b2078) {
        case 0:
        case 1:
            if (DAT_004be32c < 50) {
                se_call(0xa000c00, 0xf4, 0, 0, 0, 0);
            } else {
                se_call(0xc000c00, 0xf4, 0, 0, 0, 0);
            }
            break;
        default:
            if (DAT_004be32c < 50) {
                se_call(0xc000c00, 0xf4, 0, 0, 0, 0);
            } else {
                se_call(0xe000c00, 0xf4, 0, 0, 0, 0);
            }
            break;
        }
        DAT_004b2074 = 15;
        DAT_004b207c = 60;
    }
    if (pArea->m8 < 1800 && pArea->m8 % 90 == 0) {
        se_call(0x22000c00, 0xf4, 0, 0, 0, 0);
    }
}

#endif
