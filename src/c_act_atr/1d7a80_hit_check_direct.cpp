#ifndef RECOVERED_C_ACT_ATR_HIT_CHECK_DIRECT_CPP
#define RECOVERED_C_ACT_ATR_HIT_CHECK_DIRECT_CPP

// Recovered from c_act_atr.cpp: classACT_ATR::hit_check_direct at 0x1d7a80,
// 148 bytes.  Resolves the parameter with data_get(id, type, kind) and
// returns it when the hit_check_sub distance is positive, else 0.
//
// The test must be the combined `if (pAp != 0 && hit_check_sub(...) > 0.0f)`
// form: splitting it into early returns makes MWCC branch with bnez on the
// first test and merge the zero exits, moving the success block.

class ACT_ATR_PARAM;

class classACT_ATR {
public:
    ACT_ATR_PARAM *data_get(unsigned char id, unsigned char type,
                            unsigned char kind);
    float hit_check_sub(ACT_ATR_PARAM *pParam, float *pos, short dir_y);
    ACT_ATR_PARAM *hit_check_direct(float *pos, short dir_y,
                                    unsigned char id, unsigned char type,
                                    unsigned char kind);
};

ACT_ATR_PARAM *classACT_ATR::hit_check_direct(float *pos, short dir_y,
                                              unsigned char id,
                                              unsigned char type,
                                              unsigned char kind)
{
    ACT_ATR_PARAM *pAp = data_get(id, type, kind);

    if (pAp != 0 && hit_check_sub(pAp, pos, dir_y) > 0.0f)
        return pAp;
    return 0;
}

#endif
