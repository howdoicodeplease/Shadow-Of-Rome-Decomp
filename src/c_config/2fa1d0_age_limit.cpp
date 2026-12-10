// Recovered from c_config.cpp: age_limit at 0x2fa1d0, 364 bytes.
// exact; sibling of blood_type

#ifndef RECOVERED_AGE_LIMIT_CPP
#define RECOVERED_AGE_LIMIT_CPP

class classPAD {
public:
    int input_data(int, unsigned int, unsigned int, int, int, int, unsigned char, unsigned int);
};

class classCONFIG {
public:
    char pad0[0xe];
    unsigned char m0e;
    int age_limit();
};

extern classPAD DAT_004bc400;
extern unsigned int DAT_004bd310;
extern unsigned int DAT_004bd318;
extern unsigned char DAT_00551401;
extern unsigned char DAT_00551403;

void se_call(unsigned int G_I_T_R, unsigned int dis_id, float *Fv, unsigned int flg, signed char Par0, unsigned char Par1);

int classCONFIG::age_limit()
{
    unsigned int limit_tmp;
    int ret;

    if (!(DAT_004bd310 & 0xc))
        m0e = 0;
    if (DAT_004bd318 & 0xc) {
        limit_tmp = DAT_00551403 & 0x5e;
        ret = DAT_004bc400.input_data(limit_tmp != 0x5e, 4, 8, 1, 0, 1, 0, 0);
        if (ret != -1) {
            se_call(0x3000400, (unsigned int)this, 0, 0, 0, 0);
        } else {
            if (!m0e)
                se_call(0x5000400, (unsigned int)this, 0, 0, 0, 0);
            m0e = 1;
        }
        if (ret == 0)
            limit_tmp = 0x5e;
        else if (ret == 1) {
            if (DAT_00551401 == 1)
                limit_tmp = 0x1a;
            else
                limit_tmp = 0x50;
        }
        DAT_00551403 &= ~0x5e;
        DAT_00551403 |= (unsigned char)limit_tmp;
    }
    return 0;
}

#endif
