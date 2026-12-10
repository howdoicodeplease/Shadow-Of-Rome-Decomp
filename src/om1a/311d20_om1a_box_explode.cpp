// Recovered from om1a.cpp: om1a_box_explode at 0x311d20, 500 bytes.
// exact; om44_explode sibling

#ifndef RECOVERED_OM1A_BOX_EXPLODE_CPP
#define RECOVERED_OM1A_BOX_EXPLODE_CPP

class _JNT_WK {
public:
    char pad[0xe0];
};

class classMODEL {
public:
    char pad0[0x6a];
    unsigned short mJnt_num;
    char pad6c[0x80 - 0x6c];
    _JNT_WK *pJnt;
    void parts_disp_change(int, int);
};

struct ADJ_SCR_PRIM_HANDLE {
    char pad[0xc];
};

class classADJ_SCR_MAN {
public:
    void remove_add_model(ADJ_SCR_PRIM_HANDLE *);
};

struct OM1A_FREE {
    float *pWork;
    ADJ_SCR_PRIM_HANDLE *pHandle;
    unsigned char mEntry;
};

class classOM {
public:
    char pad0[0x14];
    unsigned char mRno0;
    unsigned char mRno1;
    unsigned char mRno2;
    unsigned char mRno3;
    char pad18[0x50 - 0x18];
    classMODEL mModel;
    char padmod[0x4cd - 0x50 - sizeof(classMODEL)];
    signed char mMuteki_flag;
    char pad4ce[0x76c - 0x4ce];
    ADJ_SCR_PRIM_HANDLE *mpFree;
    char pad770[0x780 - 0x770];
    unsigned int mFree[8];
};

class classHEAP {
public:
    unsigned int malloc(unsigned int, int);
};

extern classHEAP DAT_004bd6c0;
extern classADJ_SCR_MAN DAT_004c8ad0;
extern classADJ_SCR_MAN DAT_004c8a60;

void Om_explode_init(classMODEL *, float *, unsigned int, unsigned int, short, short, float, float, unsigned int);
int Om_explode_move(classMODEL *, float *, unsigned int, unsigned int);
void Om_jnt_make_matrix(_JNT_WK *);

void om1a_box_explode(classOM *pOm)
{
    classMODEL *pMod;
    _JNT_WK *pJnt;
    OM1A_FREE *pOf;
    int i;
    int ret;

    pMod = &pOm->mModel;
    pOf = (OM1A_FREE *)pOm->mFree;
    pJnt = pMod->pJnt;
    pOm->mMuteki_flag = 1;
    switch (pOm->mRno3) {
    case 0:
        pOm->mRno3++;
        if (pOf->pHandle) {
            DAT_004c8ad0.remove_add_model(pOf->pHandle);
            pOf->pHandle = 0;
        }
        pOf->pWork = (float *)DAT_004bd6c0.malloc(pMod->mJnt_num << 7, 16);
        if (pOf->pWork == 0) {
            pOm->mRno0 = 2;
            pOm->mRno1 = 0;
            pOm->mRno2 = 0;
            pOm->mRno3 = 0;
            return;
        }
        if (pMod->mJnt_num > 1)
            Om_explode_init(pMod, pOf->pWork, 1, pMod->mJnt_num - 1, 0, 0xfff, 9.0f, -1.5f, 0x14700fb);
        pMod->parts_disp_change(1, 21);
        OM1A_FREE *pf = (OM1A_FREE *)pOm->mFree;
        if (pf->mEntry) {
            ADJ_SCR_PRIM_HANDLE *p = pOm->mpFree;
            if (p) {
                DAT_004c8a60.remove_add_model(p);
                DAT_004c8a60.remove_add_model(p + 1);
                DAT_004c8a60.remove_add_model(p + 2);
                DAT_004c8a60.remove_add_model(p + 3);
                pf->mEntry = 0;
            }
        }
    case 1:
        break;
    }
    ret = 0;
    if (pMod->mJnt_num > 1)
        ret = Om_explode_move(pMod, pOf->pWork, 1, pMod->mJnt_num - 1);
    if (ret == 0) {
        pOm->mRno0 = 2;
        pOm->mRno1 = 0;
        pOm->mRno2 = 0;
        pOm->mRno3 = 0;
    }
    for (i = 1; i < pMod->mJnt_num; i++)
        Om_jnt_make_matrix(&pJnt[i]);
}

#endif
