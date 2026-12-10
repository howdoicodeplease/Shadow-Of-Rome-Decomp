// Recovered from c_hit.cpp: init at 0x173550, 272 bytes.
// classHIT::init

#ifndef RECOVERED_INIT_CPP
#define RECOVERED_INIT_CPP

// classHIT::init at 0x173550 (272 bytes, c_hit.cpp).

class classHEAP;
class classOBJ_MODEL;

struct HIT_WORK {
    unsigned char mFlag;       // +0x0
    unsigned char _pad_1[2];
    unsigned char m3;          // +0x3
    classOBJ_MODEL * mpParent; // +0x4
    unsigned char _pad_8[100 - 8];
    short m64;                 // +0x64
    short m66;                 // +0x66
    short m68;                 // +0x68
    short m6a;                 // +0x6a
    short m6c;                 // +0x6c
    short m6e;                 // +0x6e
    unsigned long m70;         // +0x70
    unsigned long m78;         // +0x78
    unsigned char _pad_80[2];
    short m82;                 // +0x82
    short m84;                 // +0x84
    unsigned char m86;         // +0x86
    unsigned char m87;         // +0x87
    int m88;                   // +0x88
    short m8c;                 // +0x8c
    short m8e;                 // +0x8e
    int m90;                   // +0x90
    int m94;                   // +0x94
    int m98;                   // +0x98
    unsigned char _pad_9c[4];
    int ma0;                   // +0xa0
    int ma4;                   // +0xa4
    short ma8;                 // +0xa8
    short maa;                 // +0xaa
    unsigned char _pad_ac[4];
    unsigned long mb0;         // +0xb0
    unsigned long mb8;         // +0xb8
};

class classHIT {
public:
    int mWork_num;             // +0x0
    HIT_WORK * mpWork;         // +0x4
    classOBJ_MODEL * mpParent; // +0x8
    HIT_WORK * init(classOBJ_MODEL * pParent, int work_num);
};

extern unsigned char DAT_004bd6c0[];

extern "C" unsigned int * malloc(classHEAP *, unsigned int, int);

HIT_WORK * classHIT::init(classOBJ_MODEL * pParent, int work_num)
{
    HIT_WORK * pWk;
    int i;

    mWork_num = work_num;
    mpParent = pParent;
    mpWork = (HIT_WORK *)malloc((classHEAP *)DAT_004bd6c0, work_num * sizeof(HIT_WORK), 16);
    pWk = mpWork;
    if (!pWk) {
        mWork_num = 0;
        return 0;
    }
    i = work_num;
    while (i--) {
        pWk->mFlag = 0;
        pWk->mpParent = pParent;
        pWk->m3 = 0;
        pWk->m64 = 0;
        pWk->m66 = 0;
        pWk->m68 = 0;
        pWk->m6a = 0;
        pWk->m6c = 0;
        pWk->m6e = 0;
        pWk->m70 = 0;
        pWk->m78 = 0;
        pWk->m90 = 0;
        pWk->m94 = 0;
        pWk->m98 = 0;
        pWk->m82 = 0;
        pWk->m84 = 0;
        pWk->m86 = 0;
        pWk->m87 = 0;
        pWk->m8c = 0;
        pWk->m8e = 0;
        pWk->m88 = 0;
        pWk->ma0 = 0;
        pWk->ma4 = 0;
        pWk->ma8 = 0;
        pWk->maa = 0;
        pWk->mb0 = 0;
        pWk->mb8 = 0;
        pWk++;
    }
    return mpWork;
}

#endif
