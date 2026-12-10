// Recovered from c_player.cpp: throw_cursor_disp_move at 0x14a430, 248 bytes.
// small thread: throw_cursor_disp_move

#ifndef RECOVERED_THROW_CURSOR_DISP_MOVE_CPP
#define RECOVERED_THROW_CURSOR_DISP_MOVE_CPP

// classPLAYER::throw_cursor_disp_move  0x14a430  (248 bytes)  from c_player.cpp
// Animates the throw cursor: with a throwable weapon in the left hand the
// cursor counter steps (holding at 1 while a target is in range, else
// cycling back to 0), and the cursor is drawn with that frame; with only a
// right-hand weapon ready the cursor is hidden unless a throw is under way.

class classOBJ_MODEL;
class classWEAPON;

class classCHARACTER {
public:
    int weapon_throw_spd_set(classOBJ_MODEL *pModel, classWEAPON *pWep, float *spd, float *pos);
};

class classWEAPON {
public:
    unsigned char _pad_0[0x4e8];
    unsigned long mCondition; // +0x4e8
};

class classPLAYER : public classCHARACTER {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition; // +0x20
    unsigned char _pad_28[0x518 - 0x28];
    classOBJ_MODEL *mpThrow; // +0x518
    classWEAPON *mpWep_rh; // +0x51c
    classWEAPON *mpWep_lh; // +0x520
    unsigned char _pad_524[0x774 - 0x524];
    int mThrow_cursor_count; // +0x774
    void throw_cursor_disp_move(void);
};

void throw_cursor_disp(unsigned char, unsigned char);

void classPLAYER::throw_cursor_disp_move(void)
{
    classWEAPON *pWep_rh;
    classWEAPON *pWep_lh;

    pWep_lh = mpWep_lh;
    pWep_rh = mpWep_rh;
    if (pWep_lh && (pWep_lh->mCondition & 0x600000000000)) {
        if (weapon_throw_spd_set(mpThrow, pWep_lh, 0, 0) >= 0) {
            if (++mThrow_cursor_count > 1)
                mThrow_cursor_count = 1;
        } else if (mThrow_cursor_count) {
            if (++mThrow_cursor_count > 2)
                mThrow_cursor_count = 0;
        }
        throw_cursor_disp(mThrow_cursor_count + 1, 0);
    } else if (pWep_rh && (pWep_rh->mCondition & 0x8000)) {
        if (!(mCondition & 0x420000000000000))
            throw_cursor_disp(0, 0);
    }
}

#endif
