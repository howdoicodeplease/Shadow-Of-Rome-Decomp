// Recovered from c_motion_base.cpp: Motion_class_set at 0x23c200, 1204 bytes.
// big10 clean C

#ifndef RECOVERED_MOTION_CLASS_SET_CPP
#define RECOVERED_MOTION_CLASS_SET_CPP

// Motion_class_set at 0x23c200 (c_motion_base.cpp). Builds an object's
// motion classes in its work area: the spline (with its per-work and IK
// buffers), quaternion or difference motion by type, plus the optional event
// motion and the two optional extra buffers, each aligned in place. Returns
// the bytes used (Motion_need_work_size gives the same total).

void *operator new(unsigned int, void *);

struct MOTION_WORK {
    unsigned char _pad_0[0x2c0];
    unsigned char *mpIk;            // +0x2c0
    unsigned char _pad_2c4[0x330 - 0x2c4];
};

class classMOTION_BASE {
public:
    virtual void vf0(void);
    unsigned char _pad_4[0x58 - 4];
    unsigned char *mpAdd4;          // +0x58
    unsigned char *mpAdd2;          // +0x5c
    unsigned char _pad_60[0xb7 - 0x60];
    unsigned char mType;            // +0xb7
};

class classMOTION_SPLINE : public classMOTION_BASE {
public:
    unsigned char _pad_b8[0x1d0 - 0xb8];
    MOTION_WORK *mpWork;            // +0x1d0
    unsigned char *mpIk;            // +0x1d4
    unsigned char _pad_1d8[0x200 - 0x1d8];
    virtual void vf0(void);
    void init(unsigned char, unsigned char, unsigned char);
};

class classMOTION_QUATERNION : public classMOTION_BASE {
public:
    unsigned char _pad_b8[0xd0 - 0xb8];
    virtual void vf0(void);
    void init(unsigned char);
};

class classMOTION_DIFF : public classMOTION_BASE {
public:
    unsigned char _pad_b8[0x1e0 - 0xb8];
    virtual void vf0(void);
    void init(void);
};

class classMOTION_EVENT : public classMOTION_BASE {
public:
    unsigned char _pad_b8[0x1e0 - 0xb8];
    virtual void vf0(void);
    void init(unsigned char);
};

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x210];
    classMOTION_BASE *mpMotion_now;        // +0x210
    classMOTION_BASE *mpMotion;            // +0x214
    classMOTION_EVENT *mpMotion_event;     // +0x218
    classMOTION_SPLINE *mpMotion_spline;   // +0x21c
    classMOTION_QUATERNION *mpMotion_quat; // +0x220
    classMOTION_DIFF *mpMotion_diff;       // +0x224
};

#define WORK_ALIGN(p, n) \
    if ((unsigned int)(p) & ((n) - 1)) { \
        (p) += (n) - ((unsigned int)(p) & ((n) - 1)); \
    }

unsigned int Motion_class_set(unsigned char *pWork_top, void *pObj_v, unsigned char mot_type,
                              unsigned char mot_work_num, unsigned char ik_num,
                              unsigned char add_flag, unsigned char id_no)
{
    classOBJ_MODEL *pObj;
    unsigned char *pWork;
    unsigned int i;

    pObj = (classOBJ_MODEL *)pObj_v;
    pWork = pWork_top;
    pObj->mpMotion_spline = 0;
    pObj->mpMotion_quat = 0;
    pObj->mpMotion_diff = 0;
    switch (mot_type) {
    case 0:
        pObj->mpMotion_now = 0;
        pObj->mpMotion = 0;
        break;
    case 1:
        WORK_ALIGN(pWork, 16)
        pObj->mpMotion_spline = new (pWork) classMOTION_SPLINE;
        pObj->mpMotion_spline->init(mot_work_num, ik_num, id_no);
        pWork += sizeof(classMOTION_SPLINE);
        pObj->mpMotion = pObj->mpMotion_spline;
        pObj->mpMotion->mType = mot_type;
        WORK_ALIGN(pWork, 16)
        pObj->mpMotion_spline->mpWork = (MOTION_WORK *)pWork;
        pWork += mot_work_num * sizeof(MOTION_WORK);
        WORK_ALIGN(pWork, 64)
        for (i = 0; i < mot_work_num; i++) {
            pObj->mpMotion_spline->mpWork[i].mpIk = pWork;
            pWork += ik_num * 0x100;
        }
        WORK_ALIGN(pWork, 16)
        pObj->mpMotion_spline->mpIk = pWork;
        pWork += ik_num * 0x70;
        break;
    case 2:
        WORK_ALIGN(pWork, 4)
        pObj->mpMotion_quat = new (pWork) classMOTION_QUATERNION;
        pObj->mpMotion_quat->init(id_no);
        pWork += sizeof(classMOTION_QUATERNION);
        pObj->mpMotion = pObj->mpMotion_quat;
        pObj->mpMotion->mType = mot_type;
        break;
    case 3:
        WORK_ALIGN(pWork, 4)
        pObj->mpMotion_diff = new (pWork) classMOTION_DIFF;
        pObj->mpMotion_diff->init();
        pWork += sizeof(classMOTION_DIFF);
        pObj->mpMotion = pObj->mpMotion_diff;
        pObj->mpMotion->mType = mot_type;
        break;
    }
    if (add_flag & 1) {
        WORK_ALIGN(pWork, 4)
        pObj->mpMotion_event = new (pWork) classMOTION_EVENT;
        if (mot_type == 4) {
            pObj->mpMotion_event->init(id_no);
        } else {
            pObj->mpMotion_event->init(255);
        }
        pWork += sizeof(classMOTION_EVENT);
        pObj->mpMotion_event->mType = 4;
    } else {
        pObj->mpMotion_event = 0;
    }
    if (add_flag & 2) {
        if (pObj->mpMotion) {
            WORK_ALIGN(pWork, 4)
            pObj->mpMotion->mpAdd2 = pWork;
            pWork += 0x84;
        }
    }
    if (add_flag & 4) {
        if (pObj->mpMotion) {
            WORK_ALIGN(pWork, 4)
            pObj->mpMotion->mpAdd4 = pWork;
            pWork += 0x28;
        }
    }
    pObj->mpMotion_now = pObj->mpMotion;
    return pWork - pWork_top;
}

#endif
