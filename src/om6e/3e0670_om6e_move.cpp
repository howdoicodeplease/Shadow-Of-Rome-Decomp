// Recovered from om6e.cpp: om6e_move at 0x3e0670, 296 bytes.
// small thread: om6e_move

#ifndef RECOVERED_OM6E_MOVE_CPP
#define RECOVERED_OM6E_MOVE_CPP

// om6e_move  0x3e0670  (296 bytes)  from om6e.cpp
// Object 6e breaking apart: on entry allocate the explosion work, hide
// the intact parts and launch every joint; afterwards move the pieces
// until they settle, then free the work and switch to state 1.

class classHEAP {
public:
    unsigned int *malloc(unsigned int size, int align);
    void free(void *p);
};

class classMODEL_BASE {
public:
    void jnt_parent_reset_all(void);
};

class classMODEL : public classMODEL_BASE {
public:
    unsigned char _pad_0[0x6a];
    unsigned short mJnt_num; // +0x6a
    void parts_disp_change(int a, int b);
};

struct OM6E_FREE {
    float *pWork; // +0x0
};

class classOM {
public:
    unsigned char _pad_0[0x14];
    unsigned char mRno0; // +0x14
    unsigned char mRno1; // +0x15
    unsigned char mRno2; // +0x16
    unsigned char mRno3; // +0x17
    unsigned char _pad_18[0x50 - 0x18];
    classMODEL mModel; // +0x50
    unsigned char _pad_bc[0xb2 - 0x50 - sizeof(classMODEL)];
    short mRot_y; // +0xb2
    unsigned char _pad_b4[0x780 - 0xb4];
    OM6E_FREE mFree; // +0x780
};

extern classHEAP DAT_004bd6c0;

void Om_explode_init(classMODEL *, float *, unsigned int, unsigned int, short, short, float, float, unsigned int);
int Om_explode_move(classMODEL *, float *, unsigned int, unsigned int);

void om6e_move(classOM *pOm)
{
    OM6E_FREE *pOf = &pOm->mFree;
    int jnt_end = pOm->mModel.mJnt_num - 1;

    if (pOm->mRno2 == 0) {
        pOf->pWork = (float *)DAT_004bd6c0.malloc(pOm->mModel.mJnt_num << 5, 16);
        if (pOf->pWork == 0) {
            pOm->mRno0 = 2;
            pOm->mRno1 = 0;
            pOm->mRno2 = 0;
            pOm->mRno3 = 0;
        } else {
            pOm->mModel.parts_disp_change(1, 21);
            Om_explode_init(&pOm->mModel, pOf->pWork, 1, jnt_end, pOm->mRot_y, 512, 6.0f, -0.8f, 0x2d401f7);
        }
        pOm->mModel.jnt_parent_reset_all();
        pOm->mRno2++;
    } else if (!Om_explode_move(&pOm->mModel, pOf->pWork, 1, jnt_end)) {
        pOm->mRno0 = 1;
        pOm->mRno1 = 2;
        pOm->mRno2 = 0;
        pOm->mRno3 = 0;
        if (pOf->pWork)
            DAT_004bd6c0.free(pOf->pWork);
    }
}

#endif
