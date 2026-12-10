// jnt_parent_set  0x221ee0  (96 B)  from c_model.cpp
// classMODEL_BASE::jnt_parent_set.  Binds child joint `child_jnt_no` to a
// parent joint: -1 selects the parent's root matrix at pParent+0x10, otherwise
// the joint is entry parent_jnt_no (64 bytes) of pParent's joint table at
// +0x90.  The child part (224 bytes, table pointer at this+0x80) gets the
// joint pointer at +0xd0, the translation at +0x30, a 1.0f w at +0x3c, and
// this->mParentModel (+0x120) is set to pParent.
//
// The natural if/else with a `JNT *pJoint` local matches exactly; the
// pParent_mat local in DWARF is only the compiler's temporary for the else
// arm and does not need to be spelled out.  Verified byte-exact.

struct JNT {
    char pad[0x40];
};

struct PART {
    char pad30[0x30];
    float mPos[4];
    char padD0[0xd0 - 0x40];
    JNT *mJoint;
    char padE0[0xe0 - 0xd4];
};

class classMODEL_BASE {
public:
    char pad80[0x80];
    PART *mParts;
    char pad90[0x90 - 0x84];
    JNT *mJoints;
    char pad120[0x120 - 0x94];
    classMODEL_BASE *mParentModel;
    void jnt_parent_set(unsigned char child_jnt_no, classMODEL_BASE *pParent,
                        signed char parent_jnt_no, float pos_x, float pos_y,
                        float pos_z);
};

void classMODEL_BASE::jnt_parent_set(unsigned char child_jnt_no,
                                     classMODEL_BASE *pParent,
                                     signed char parent_jnt_no,
                                     float pos_x, float pos_y, float pos_z)
{
    JNT *pJoint;
    if (parent_jnt_no == -1)
        pJoint = (JNT *)((char *)pParent + 0x10);
    else
        pJoint = &pParent->mJoints[parent_jnt_no];
    PART *pPart = &mParts[child_jnt_no];
    pPart->mJoint = pJoint;
    pPart->mPos[0] = pos_x;
    pPart->mPos[1] = pos_y;
    pPart->mPos[2] = pos_z;
    pPart->mPos[3] = 1.0f;
    mParentModel = pParent;
}
