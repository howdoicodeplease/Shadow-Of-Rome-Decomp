#ifndef RECOVERED_C_CONFIG_MESS_LANG_CPP
#define RECOVERED_C_CONFIG_MESS_LANG_CPP

// Recovered from c_config.cpp: classCONFIG::mess_lang at 0x2fac00, 152 bytes.
// Unless the region is 2 and the input word at 0x4bd318 has bits 2/3 clear,
// plays se 0x3000400 with this as its id and refreshes Configdata.mMess_type
// from Pad.input_data(mMess_type, 4, 8, 1, 0, 1, 0, 0).  Always returns 0.
//
// The input word must be read into a local before the test: the local lifts
// the load above the region branch, matching retail's scheduling.

class classPAD {
public:
    int input_data(int now_num, unsigned int up_key, unsigned int down_key,
                   int num_max, int num_min, int add_num,
                   unsigned char flag, unsigned int pad_id);
};

class classCONFIGDATA {
public:
    char pad0[1];
    unsigned char mRegion;
    char pad1[0xf - 2];
    unsigned char mMess_type;
};

extern classCONFIGDATA Configdata;
extern classPAD Pad;
extern unsigned int DAT_004bd318;

void se_call(unsigned int G_I_T_R, unsigned int dis_id, float *Fv,
             unsigned int flg, signed char Par0, unsigned char Par1);

class classCONFIG {
public:
    int mess_lang();
};

int classCONFIG::mess_lang()
{
    unsigned int flag = DAT_004bd318;

    if (Configdata.mRegion != 2 && (flag & 0xc) != 0) {
        se_call(0x3000400, (unsigned int)this, 0, 0, 0, 0);
        Configdata.mMess_type = Pad.input_data(
            Configdata.mMess_type, 4, 8, 1, 0, 1, 0, 0);
    }
    return 0;
}

#endif
