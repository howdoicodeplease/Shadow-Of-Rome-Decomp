#ifndef RECOVERED_C_CTRL29_MOVE_MAIN_CPP
#define RECOVERED_C_CTRL29_MOVE_MAIN_CPP

// Recovered from ctrl29.cpp: ctrl29_move_main at 0x3d1ed0, 160 bytes.
// On kind 0 runs ctrl29_hit_check for groups 0..2; on kind 1 frees the control
// when the +0x270 timer has run out or the parent's status bit 3 is set, then
// decrements the timer.  The kind-1 guard is a `||` with the timer first, which
// gives retail's blez-to-call and beqz-to-skip pair.

class classOBJ_MODEL {
public:
    unsigned char mBe_flag;
};

class classCTRL {
public:
    char pad0[0x4];
    unsigned char mKind;
    char pad1[0x270 - 0x5];
    short mTimer0;
    char pad2[0x380 - 0x272];
    classOBJ_MODEL *mpParent;

    void ctrl_free();
    void ctrl29_move_main();
};

void ctrl29_hit_check(classCTRL *pCtrl, int group);

void ctrl29_move_main(classCTRL *pCtrl)
{
    switch (pCtrl->mKind) {
    case 0:
        ctrl29_hit_check(pCtrl, 0);
        ctrl29_hit_check(pCtrl, 1);
        ctrl29_hit_check(pCtrl, 2);
        break;
    case 1:
        if (pCtrl->mTimer0 <= 0
            || (pCtrl->mpParent->mBe_flag & 8) != 0)
            pCtrl->ctrl_free();
        pCtrl->mTimer0--;
        break;
    default:
        break;
    }
}

#endif
