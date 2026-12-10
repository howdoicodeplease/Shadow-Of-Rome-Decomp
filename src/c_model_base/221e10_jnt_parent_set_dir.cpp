// Recovered from c_model_base.cpp: jnt_parent_set_dir at 0x221e10, 200 bytes.
// OpenCode recovery, verified and registered by group 1

// Recovered from c_model.cpp: jnt_parent_set_dir at 0x221e10, 200 bytes.
// Binds a child part to a parent joint, then builds the direction matrix and
// Verified byte-exact (0 words, 200/200 bytes) 2026-12-05. Not registered.
// Build: --defsym Vu0_make_matrix_XYZ=0x133450.
// stores the local position.

#ifndef RECOVERED_JNT_PARENT_SET_DIR_CPP
#define RECOVERED_JNT_PARENT_SET_DIR_CPP

struct JNT {
    char pad[0x40];
};

struct PART {
    char pad30[0x30];
    float mPos[4];                  // +0x30
    char pad70[0xc0 - 0x40];
    short mDir[4];                  // +0xc0
    char padD0[0xd0 - 0xc8];
    JNT *mJoint;                    // +0xd0
    char padE0[0xe0 - 0xd4];
};

class classMODEL_BASE {
public:
    char pad80[0x80];
    PART *mParts;                   // +0x80
    char pad90[0x90 - 0x84];
    JNT *mJoints;                   // +0x90
    char pad120[0x120 - 0x94];
    classMODEL_BASE *mParentModel;  // +0x120
    void jnt_parent_set_dir(unsigned char child_jnt_no,
                            classMODEL_BASE *pParent,
                            signed char parent_jnt_no,
                            float pos_x, float pos_y, float pos_z,
                            short dir_x, short dir_y, short dir_z);
};

extern "C" void Vu0_make_matrix_XYZ(void *, short *);

void classMODEL_BASE::jnt_parent_set_dir(unsigned char child_jnt_no,
                                         classMODEL_BASE *pParent,
                                         signed char parent_jnt_no,
                                         float pos_x, float pos_y, float pos_z,
                                         short dir_x, short dir_y, short dir_z)
{
    JNT *pJoint;
    PART *pPart;

    if (parent_jnt_no == -1)
        pJoint = (JNT *)((char *)pParent + 0x10);
    else
        pJoint = &pParent->mJoints[parent_jnt_no];

    pPart = &mParts[child_jnt_no];
    pPart->mJoint = pJoint;
    pPart->mDir[0] = dir_x;
    pPart->mDir[1] = dir_y;
    pPart->mDir[2] = dir_z;
    Vu0_make_matrix_XYZ(pPart, pPart->mDir);
    pPart->mPos[0] = pos_x;
    pPart->mPos[1] = pos_y;
    pPart->mPos[2] = pos_z;
    pPart->mPos[3] = 1.0f;
    mParentModel = pParent;
}

#endif
