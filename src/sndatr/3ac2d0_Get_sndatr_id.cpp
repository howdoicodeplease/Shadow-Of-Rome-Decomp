#ifndef RECOVERED_SNDATR_GET_SNDATR_ID_CPP
#define RECOVERED_SNDATR_GET_SNDATR_ID_CPP

// Recovered from sndatr.cpp: Get_sndatr_id at 0x3ac2d0, 152 bytes.
// Asks Snd_atr for the id, then when Scr_blood.check_blood(pos, 1) reports 1,
// shifts the four-id history (ids 3..1) and stores 11 at 0; the return
// increments only while ret < 4.
//
// The parameter is a pointer-to-array (PA4_Uc), and the body must use one
// positive if with a single return: an early return adds a separate
// v0=s0/b epilogue block.

class classSND_ATR {
public:
    int get_sndatr_id(unsigned char (*pSd_id)[4], float *pos,
                      float field_size);
};

class classSCR_BLOOD {
public:
    unsigned char check_blood(float *pos, unsigned char type);
};

extern classSND_ATR Snd_atr __attribute__((section(".sdata")));
extern classSCR_BLOOD Scr_blood;

int Get_sndatr_id(unsigned char (*pSd_id)[4], float *pos, float field_size)
{
    int ret = Snd_atr.get_sndatr_id(pSd_id, pos, field_size);

    if (Scr_blood.check_blood(pos, 1) == 1) {
        (*pSd_id)[3] = (*pSd_id)[2];
        (*pSd_id)[2] = (*pSd_id)[1];
        (*pSd_id)[1] = (*pSd_id)[0];
        (*pSd_id)[0] = 11;
        if (ret < 4)
            ret++;
    }
    return ret;
}

#endif
