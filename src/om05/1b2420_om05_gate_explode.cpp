// Recovered from om05.cpp: om05_gate_explode at 0x1b2420, 540 bytes.
// om05 gate explode: explode joints, release hit/adj, suspend rect

#ifndef RECOVERED_OM05_GATE_EXPLODE_CPP
#define RECOVERED_OM05_GATE_EXPLODE_CPP

struct _JNT_WK {
    unsigned char _pad_0[224];
};

struct ACT_ATR_PARAM;
struct ADJ_SCR_PRIM_HANDLE {
    unsigned char _pad_0[0xc];
};

class classACT_ATR {
public:
    int hit_delete(ACT_ATR_PARAM *);
};

class classADJ_SCR_MAN {
public:
    void remove_add_model(ADJ_SCR_PRIM_HANDLE *);
};

class classWORLD_ROUTE {
public:
    int area_rect_suspend_set(int, int, float (*)[4], float *, float *);
};

class classLOCKON {
public:
    void free();
};

class classHEAP {
public:
    void *malloc(unsigned int size, int align);
};

class classMODEL {
public:
    unsigned char _pad_0[0x6a];
    unsigned short mJnt_num;            // +0x6a
    unsigned char _pad_6c[0x80 - 0x6c];
    _JNT_WK *mpJnt;                     // +0x80
    unsigned char _pad_84[0x90 - 0x84];
    float (*mpWmat)[4];                 // +0x90
    void parts_disp_change(int disp, int parts);
};

struct OM05_FREE {
    unsigned char _pad_0[0x10];
    float *mpParam;                     // +0x10
    ACT_ATR_PARAM *mpAtr;               // +0x14
    unsigned char _pad_18[0x1c - 0x18];
    unsigned char mSuspend;             // +0x1c
};

class classOM {
public:
    unsigned char _pad_0[20];
    unsigned char mRno0;                // +0x14
    unsigned char mRno1;                // +0x15
    unsigned char mRno2;                // +0x16
    unsigned char mRno3;                // +0x17
    unsigned char _pad_18[2];
    unsigned char mFree2;               // +0x1a
    unsigned char _pad_1b[0x50 - 0x1b];
    classMODEL mModel;                  // +0x50
    unsigned char _pad_e4[0x43c - 0xe4];
    classLOCKON mLockon;                // +0x43c
    unsigned char _pad_43d[0x4cd - 0x43d];
    signed char mMuteki;                // +0x4cd
    unsigned char _pad_4ce[0x76c - 0x4ce];
    ADJ_SCR_PRIM_HANDLE *mpAdj_handle;  // +0x76c
    unsigned char _pad_770[0x780 - 0x770];
    OM05_FREE mFree;                    // +0x780
};

extern classACT_ATR DAT_004e8080;
extern classWORLD_ROUTE DAT_00526f50;
extern classHEAP DAT_004bd6c0;
extern classADJ_SCR_MAN DAT_004c8a60;
extern classADJ_SCR_MAN DAT_004c8ad0;
extern float DAT_00437560[4];
extern float DAT_00437570[4];

void Om_explode_init(classMODEL *, float *, unsigned int, unsigned int, short, short, float, float, unsigned int);
int Om_explode_move(classMODEL *, float *, unsigned int, unsigned int);
void Om_jnt_make_matrix(_JNT_WK *);

void om05_gate_explode(classOM *pOm)
{
    classMODEL *pMod;
    _JNT_WK *pJnt;
    OM05_FREE *pOf;
    int i;
    int ret;

    pMod = &pOm->mModel;
    pJnt = pMod->mpJnt;
    pOf = &pOm->mFree;
    switch (pOm->mRno3) {
    case 0:
        pOm->mRno3++;
        pOm->mLockon.free();
        if (pOf->mpAtr) {
            DAT_004e8080.hit_delete(pOf->mpAtr);
            pOf->mpAtr = 0;
        }
        if (pOf->mSuspend) {
            pOf->mSuspend = 0;
            DAT_00526f50.area_rect_suspend_set(0, -1, (float (*)[4])pOm->mModel.mpWmat, DAT_00437560, DAT_00437570);
        }
        pOf->mpParam = (float *)DAT_004bd6c0.malloc(pMod->mJnt_num << 7, 16);
        if (pOf->mpParam == 0) {
            pOm->mRno0 = 2;
            pOm->mRno1 = 0;
            pOm->mRno2 = 0;
            pOm->mRno3 = 0;
            return;
        }
        Om_explode_init(pMod, pOf->mpParam, 6, pMod->mJnt_num - 6, 0, 0xfff, 8.0f, -1.0f, 0x24800fb);
        pOm->mModel.parts_disp_change(1, 21);
        break;
    case 1:
        ret = Om_explode_move(pMod, pOf->mpParam, 6, pMod->mJnt_num - 6);
        if (!ret) {
            pOm->mRno0 = 2;
            pOm->mRno1 = 0;
            pOm->mRno2 = 0;
            pOm->mRno3 = 0;
        } else if (pOm->mFree2) {
            if (pOm->mpAdj_handle) {
                DAT_004c8a60.remove_add_model(pOm->mpAdj_handle);
                DAT_004c8ad0.remove_add_model(pOm->mpAdj_handle + 1);
                DAT_004c8a60.remove_add_model(pOm->mpAdj_handle + 2);
                pOm->mFree2 = 0;
            }
        }
        for (i = 6; i < pMod->mJnt_num; i++)
            Om_jnt_make_matrix(&pJnt[i]);
        break;
    }
    pOm->mMuteki = 1;
}

#endif
