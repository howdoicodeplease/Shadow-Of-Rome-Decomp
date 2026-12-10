// Recovered from c_config.cpp: blood_type at 0x2fa0a0, 304 bytes.
// classCONFIG::blood_type

#ifndef RECOVERED_BLOOD_TYPE_CPP
#define RECOVERED_BLOOD_TYPE_CPP

class classPAD {
public:
    int input_data(int, unsigned int, unsigned int, int, int, int, unsigned char, unsigned int);
};

class classCONFIG {
public:
    int blood_type();
};

extern classPAD DAT_004bc400;
extern unsigned int DAT_004bd318;
extern unsigned char DAT_00551403;

void se_call(unsigned int G_I_T_R, unsigned int dis_id, float *Fv, unsigned int flg, signed char Par0, unsigned char Par1);

int classCONFIG::blood_type()
{
    unsigned int limit_tmp;
    int limit_id;

    if (DAT_004bd318 & 0xc) {
        limit_tmp = DAT_00551403 & 0x21;
        if (limit_tmp & 1)
            limit_id = 1;
        else if (limit_tmp & 0x20)
            limit_id = 2;
        else
            limit_id = 0;
        limit_id = DAT_004bc400.input_data(limit_id, 4, 8, 2, 0, 1, 0, 0);
        se_call(0x3000400, (unsigned int)this, 0, 0, 0, 0);
        if (limit_id == 1)
            limit_tmp = 1;
        else if (limit_id == 2)
            limit_tmp = 0x20;
        else
            limit_tmp = 0;
        DAT_00551403 &= ~0x21;
        DAT_00551403 |= (unsigned char)limit_tmp;
    }
    return 0;
}

#endif
