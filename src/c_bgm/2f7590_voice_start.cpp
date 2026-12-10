// voice_start  0x2f7590  (92 bytes)  from c_bgm.cpp
// classBGM_TASK::voice_start.  Looks the sound file id up in the signed short
// table at 0x4665a0 by voice_idx; a negative id does nothing.  Otherwise it
// stores the id into this->mFileId[str_no] at this + str_no*2 + 0x44 and
// starts playback through bgm_play_start(str_no, 0, id, 0.0f, vol, 0).
//
// The store must come before the call in the source so MWCC copies it into the
// jal delay slot (no saved registers, 0x10 frame).  The address add is the
// last word: writing `str_no*2 + this` directly canonicalises to `addu
// a0-first`, while an inline `return off + base;` helper keeps retail's
// `addu v0,v0,a0` (offset as rs).  Verified byte-exact.

extern short DAT_004665a0[];

class classBGM_TASK {
public:
    void voice_start(unsigned char str_no, short voice_idx, unsigned short vol);
    void bgm_play_start(unsigned char, unsigned char, unsigned short,
                        float, unsigned short, char *);
};

static inline unsigned int addr_add(unsigned int off, unsigned int base)
{
    return off + base;
}

void classBGM_TASK::voice_start(unsigned char str_no, short voice_idx,
                                unsigned short vol)
{
    int file_id = DAT_004665a0[voice_idx];
    if (file_id >= 0) {
        unsigned int addr = addr_add(str_no * 2, (unsigned int)this);
        *(short *)(addr + 0x44) = file_id;
        bgm_play_start(str_no, 0, file_id, 0.0f, vol, 0);
    }
}
