#ifndef RECOVERED_C_WEAPON_WEAPON_MOVE_VANISH_CPP
#define RECOVERED_C_WEAPON_WEAPON_MOVE_VANISH_CPP

// Recovered from c_weapon.cpp: classWEAPON::weapon_move_vanish at 0x1a3ef0,
// 160 B.  Fades all model parts by (mTimer0 << 32) | 0x64, then on the
// post-decrement reaching zero clears work-status bit 1, releases and detaches
// mpObj, resets the joint parents, sets the +0x14 word to 2 and ORs
// 0x400000000 into mCondition2.
//
// Member access (mModel, mpObj) is required: raw (char *)this + offset casts
// made MWCC CSE both addresses into callee-saved registers (64-byte frame,
// 45 words off).  The +0x14 store is a 32-bit write over the mRno0 byte.

class classOBJ_MODEL;

class classMODEL_BASE {
public:
    char pad[0x1c0];
    void set_parts_all_semi(unsigned long Alpha, unsigned int Alpha_level);
    void jnt_parent_reset_all();
};

class classWEAPON {
public:
    char pad0[0x6];
    unsigned short mWork_status;
    char pad1[0x14 - 0x8];
    unsigned char mRno0;
    char pad2[0x30 - 0x15];
    unsigned long mCondition2;
    char pad3[0x50 - 0x38];
    classMODEL_BASE mModel;
    char pad4[0x270 - 0x210];
    short mTimer0;
    char pad5[0x384 - 0x272];
    classOBJ_MODEL *mpObj;
    char pad6[0x4f9 - 0x388];
    signed char m4f9;

    void release_set(classOBJ_MODEL *pObj, unsigned char flag);
    void weapon_move_vanish();
};

void classWEAPON::weapon_move_vanish()
{
    classOBJ_MODEL *pObj;

    mModel.set_parts_all_semi(((unsigned long)mTimer0 << 32) | 0x64, 32);
    if (mTimer0-- == 0) {
        mWork_status &= 0xfffd;
        pObj = mpObj;
        if (pObj != 0) {
            if (pObj != (classOBJ_MODEL *)this)
                release_set(pObj, 0);
            m4f9 = 0;
            mpObj = 0;
        }
        mModel.jnt_parent_reset_all();
        *(unsigned int *)((char *)this + 0x14) = 2;
        mCondition2 |= 0x400000000UL;
    }
}

#endif
