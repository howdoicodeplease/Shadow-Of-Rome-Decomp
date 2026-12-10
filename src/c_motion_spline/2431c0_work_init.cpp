// Recovered from c_motion_spline.cpp: work_init at 0x2431c0, 592 bytes.
// group2: jnt attr switch to ik_init member

#ifndef RECOVERED_WORK_INIT_CPP
#define RECOVERED_WORK_INIT_CPP

struct SPLINE_JNT_WORK {
    unsigned char _pad_0[0xc];
    int mc;                         // +0xc
    unsigned char _pad_10[0xc];
    float m1c;                      // +0x1c
    unsigned char _pad_20[0xe0];
};

struct SPLINE_MOTION_WORK {
    unsigned char _pad_0[0x2c0];
    SPLINE_JNT_WORK *mpJnt;         // +0x2c0
    unsigned char _pad_2c4[0x18];
    int m2dc;                       // +0x2dc
    unsigned char _pad_2e0[0x8];
    unsigned char m2e8;             // +0x2e8
    unsigned char _pad_2e9[0x2b];
    int m314;                       // +0x314
    int m318;                       // +0x318
    unsigned char m31c;             // +0x31c
    unsigned char m31d;             // +0x31d
    unsigned char m31e;             // +0x31e
    unsigned char m31f;             // +0x31f
    unsigned char _pad_320[0x4];
    int m324;                       // +0x324
    int m328;                       // +0x328
    unsigned char _pad_32c[0x4];
};

struct IK_INFO {
    unsigned char _pad_0[0x60];
    int m60;                        // +0x60
    unsigned char _pad_64[0xc];
};

class classMODEL {
public:
    unsigned char _pad_0[0x6a];
    unsigned short mJnt_num;        // +0x6a
    unsigned char _pad_6c[0x4];
    unsigned char *mpJnt_attr;      // +0x70
};

class classMOTION_SPLINE {
public:
    unsigned char _pad_0[0x50];
    classMODEL *mpModel;            // +0x50
    unsigned char _pad_54[0x17c];
    SPLINE_MOTION_WORK *mpMot_work; // +0x1d0
    IK_INFO *mpIk_info;             // +0x1d4
    unsigned char _pad_1d8[0x1c];
    unsigned char mMot_work_num;    // +0x1f4
    unsigned char mIk_num;          // +0x1f5
    unsigned char _pad_1f6[0x2];
    signed char mWork_no[4];        // +0x1f8

    void work_init(signed char, signed char, signed char, signed char);
    void ik_init(classMODEL *pModel, IK_INFO *pIk, int jnt_no, unsigned int attr);
};


void classMOTION_SPLINE::work_init(signed char w0, signed char w1, signed char w2, signed char w3)
{
    classMODEL *pModel;
    SPLINE_MOTION_WORK *pMot_work;
    unsigned int i;
    unsigned int j;
    unsigned int ik_jnt_attr;
    unsigned int ik_work_no;

    pModel = mpModel;
    mWork_no[0] = w0;
    mWork_no[1] = w1;
    mWork_no[2] = w2;
    mWork_no[3] = w3;
    for (i = 0; i < mMot_work_num; i++) {
        pMot_work = &mpMot_work[i];
        pMot_work->m2dc = 0;
        pMot_work->m314 = 0;
        pMot_work->m31d = 255;
        pMot_work->m31c = 255;
        pMot_work->m31f = 255;
        pMot_work->m31e = 255;
        pMot_work->m314 = 0;
        pMot_work->m318 = 0;
        pMot_work->m324 = 0;
        pMot_work->m328 = 0;
        pMot_work->m2e8 = 0;
        for (j = 0; j < mIk_num; j++) {
            pMot_work->mpJnt[j].mc = 0;
            pMot_work->mpJnt[j].m1c = 1.0f;
        }
    }
    for (j = 0; j < mIk_num; j++) {
        mpIk_info[j].m60 = 0;
    }
    if (mIk_num == 0) return;
    ik_work_no = 0;
    for (i = 0; i < pModel->mJnt_num; i++) {
        ik_jnt_attr = 0;
        switch (pModel->mpJnt_attr[i]) {
        case 3: ik_jnt_attr = 3078; break;
        case 4: ik_jnt_attr = 3334; break;
        case 9: ik_jnt_attr = 2054; break;
        case 10: ik_jnt_attr = 2310; break;
        case 5: ik_jnt_attr = 2; break;
        case 6: ik_jnt_attr = 642; break;
        case 13: ik_jnt_attr = 66; break;
        case 14: ik_jnt_attr = 706; break;
        case 11: ik_jnt_attr = 134; break;
        case 12: ik_jnt_attr = 390; break;
        case 15: ik_jnt_attr = 2182; break;
        case 16: ik_jnt_attr = 2438; break;
        case 17: ik_jnt_attr = 3206; break;
        case 18: ik_jnt_attr = 3462; break;
        }
        if (ik_jnt_attr) {
            if (ik_work_no < mIk_num) {
                ik_init(pModel, &mpIk_info[ik_work_no], i, ik_jnt_attr);
            }
            ik_work_no++;
        }
    }
}

#endif
