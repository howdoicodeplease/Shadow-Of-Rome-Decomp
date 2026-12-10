// Recovered from ctrl01.cpp: ctrl01_move_crash at 0x29bf00, 580 bytes.
// group3 clean C

#ifndef RECOVERED_CTRL01_MOVE_CRASH_CPP
#define RECOVERED_CTRL01_MOVE_CRASH_CPP

class classPHYSICS;

struct CTRL_OBJ {
    char pad0[0x30];
    float mPos[4];
    char pad1[0xb2 - 0x40];
    short mDir;
    char pad2[0x234 - 0xb4];
    classPHYSICS *mpPhysics;
    char pad3[0x240 - 0x238];
    float m240;
    float m244;
    float m248;
    char pad4[0x28c - 0x24c];
    unsigned int m28c;
    char pad5[0x382 - 0x290];
    short m382;
    char pad6[0x4c8 - 0x384];
    unsigned char m4c8;
};

struct CTRL_OBJ2 {
    char pad0[0xe0];
    CTRL_OBJ *mpE0;
    char pad1[0x234 - 0xe4];
    classPHYSICS *mpPhysics;
    char pad3[0x240 - 0x238];
    float m240;
    float m244;
    float m248;
};

struct CTRL_WORK {
    char pad0[4];
    CTRL_OBJ *mp4;
    CTRL_OBJ *mp8[2];
    CTRL_OBJ2 *mp10;
    char pad1[0x24 - 0x14];
    float m24;
};

class classCTRL {
public:
    char pad0[0x16];
    unsigned char m16;
    char pad1[0x30 - 0x17];
    unsigned long m30;
    unsigned long m38;
    char pad2[0x90 - 0x40];
    float mPos[4];
    char pad3[0xb2 - 0xa0];
    short mDir;
    char pad4[0x240 - 0xb4];
    float m240;
    float m244;
    float m248;
    char pad5[0x270 - 0x24c];
    short m270;
    char pad6[0x3a4 - 0x272];
    CTRL_WORK *mpWork;
};

extern "C" void RotVectorY__FPfPfs(float *, float *, short);
extern "C" void Set_all_tbl_efc_pos__FUsUiPf(unsigned short, unsigned int, float *);
extern "C" void Vu0_make_matrix_Y__FPA4_fs(float (*)[4], short);
extern "C" void physics_jnt_disable__12classPHYSICSFUi(classPHYSICS *, unsigned int);
extern "C" void sceVu0AddVector(float *, float *, float *);

static inline void efc_set(float *pos, float *pBase, short dir, float dist)
{
    float v[4];
    v[2] = dist;
    v[3] = 1.0f;
    v[0] = 0.0f;
    v[1] = 0.0f;
    RotVectorY__FPfPfs(v, v, dir);
    sceVu0AddVector(pos, pBase, v);
    Set_all_tbl_efc_pos__FUsUiPf(42, 0x800, pos);
}

void ctrl01_move_crash(classCTRL *pCtrl)
{
    CTRL_WORK *pWork = pCtrl->mpWork;
    CTRL_OBJ2 *pObj = pWork->mp10;
    CTRL_OBJ *pBody = pWork->mp4;
    float mat[4][4];
    float pos[4];
    int i;

    pCtrl->m38 = pCtrl->m30;
    pCtrl->m30 = 8;
    switch (pCtrl->m16) {
    case 0:
        pBody->m4c8 = 1;
        pBody->m244 = 10.0f;
        pCtrl->m16++;
        pCtrl->m270 = 480;
        efc_set(pos, pCtrl->mPos, pCtrl->mDir, -100.0f);
        efc_set(pos, pObj->mpE0->mPos, pCtrl->mDir, -300.0f);
        break;
    case 1:
        if (pCtrl->m270 == 0) {
            for (i = 11; i < 20; i++)
                physics_jnt_disable__12classPHYSICSFUi(pWork->mp10->mpPhysics, i);
            pCtrl->m16++;
        } else {
            pCtrl->m270--;
        }
        if (pCtrl->m270 < 455)
            pWork->mp4->m382 = -1;
        break;
    }
    pWork->mp4->m28c |= 1;
    pCtrl->m240 = 0.0f;
    pCtrl->m248 *= 0.95f;
    if (pCtrl->m248 < 0.2f)
        pCtrl->m248 = 0.0f;
    pObj->m240 = 0.0f;
    pObj->m248 = 0.0f;
    Vu0_make_matrix_Y__FPA4_fs(mat, pCtrl->mDir);
    for (i = 0; i < 2; i++) {
        CTRL_OBJ *p = pWork->mp8[i];
        if (p != 0) {
            p->mDir = pCtrl->mDir;
            p->m240 = pCtrl->m240;
            p->m244 = pWork->m24;
            p->m248 = pCtrl->m248;
        }
    }
}

#endif
