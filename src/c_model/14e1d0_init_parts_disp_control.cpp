// Recovered from c_model.cpp: init_parts_disp_control at 0x14e1d0, 188 bytes.
// init_parts_disp_control matched (group2)

#ifndef RECOVERED_INIT_PARTS_DISP_CONTROL_CPP
#define RECOVERED_INIT_PARTS_DISP_CONTROL_CPP

// classMODEL::init_parts_disp_control at 0x14e1d0 (c_model.cpp).

struct MOD_OBJINFO_TBL {
    unsigned char _pad_0[0x14];
    float mScale;                   // +0x14
    unsigned short mJnt_no;         // +0x18
    unsigned char _pad_1a[2];
    float m1c;                      // +0x1c
};

struct MOD_HEAD {
    unsigned char _pad_0[6];
    unsigned char mDisp_num;        // +0x6
    unsigned char _pad_7;
    MOD_OBJINFO_TBL * pObjinfo;     // +0x8
};

class classMODEL_BASE;

class classMODEL {
public:
    unsigned char _pad_0[0x6a];
    unsigned short mJnt_num;        // +0x6a
    unsigned char _pad_6c[0x78 - 0x6c];
    MOD_HEAD * mpMod;               // +0x78
    unsigned char _pad_7c[0x84 - 0x7c];
    float m84;                      // +0x84
    float * mpDisp_pos;             // +0x88
    unsigned char _pad_8c[4];
    float (*mpJnt_mat)[4][4];       // +0x90
    unsigned char _pad_94[0x124 - 0x94];
    float * mpScale;                // +0x124
    int m128;                       // +0x128
    int m12c;                       // +0x12c
    void init_parts_disp_control(unsigned char group, unsigned char id, unsigned char kind);
};

extern "C" void set_parts_disp_control(classMODEL *, unsigned char, unsigned char, unsigned char);
extern "C" void model_scale(classMODEL_BASE *);
extern "C" void parts_disp_change_set(classMODEL *);

void classMODEL::init_parts_disp_control(unsigned char group, unsigned char id, unsigned char kind)
{
    MOD_OBJINFO_TBL * pDisp;
    unsigned short jnt_no;

    if (mpMod->mDisp_num) {
        pDisp = mpMod->pObjinfo;
        m128 = 0;
        m12c = 0;
        set_parts_disp_control(this, group, id, kind);
        jnt_no = pDisp->mJnt_no;
        if (jnt_no >= mJnt_num) {
            jnt_no = 0;
        }
        mpDisp_pos = mpJnt_mat[jnt_no][3];
        m84 = pDisp->m1c;
        mpScale[0] = pDisp->mScale;
        mpScale[1] = mpScale[0];
        mpScale[2] = mpScale[0];
        mpScale[3] = 1.0f;
        model_scale((classMODEL_BASE *)this);
        parts_disp_change_set(this);
    }
}

#endif
