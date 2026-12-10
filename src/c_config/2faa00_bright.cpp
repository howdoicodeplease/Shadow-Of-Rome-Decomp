// Recovered from c_config.cpp: bright at 0x2faa00, 504 bytes.
// classCONFIG::bright: brightness screen fade state machine

#ifndef RECOVERED_BRIGHT_CPP
#define RECOVERED_BRIGHT_CPP

class classFADE_TASK {
public:
    int fade_out(unsigned short, unsigned int, unsigned int, unsigned char, unsigned int);
    unsigned int fade_check();
    int fade_in(unsigned short, unsigned int, unsigned int, unsigned char, unsigned int);
};

class classCONFIG {
public:
    unsigned char _pad_0[7];
    unsigned char mRno;         // +0x7
    unsigned char _pad_8[5];
    unsigned char mBright_mode; // +0xd
    int bright(void);
};

extern classFADE_TASK DAT_00503b40;
extern unsigned int DAT_004bd318;

void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

int classCONFIG::bright(void)
{
    int ret;
    unsigned int trg;

    trg = DAT_004bd318;
    ret = 0;
    switch (mRno) {
    case 0:
        mBright_mode = 1;
        mRno++;
        DAT_00503b40.fade_out(10, 0, 0, 255, 0xfffffd);
    case 1:
        if (!DAT_00503b40.fade_check()) {
            mRno++;
            mBright_mode = 2;
            DAT_00503b40.fade_in(10, 0, 0, 255, 0xfffffd);
            se_call(0x7000400, (unsigned int)this, 0, 0, 0, 0);
        }
        break;
    case 2:
        if (!DAT_00503b40.fade_check()) {
            mRno++;
        }
        break;
    case 3:
        if (trg & 2) {
            se_call(0x6000400, (unsigned int)this, 0, 0, 0, 0);
            mRno++;
            DAT_00503b40.fade_out(10, 0, 0, 255, 0xfffffd);
        }
        break;
    case 4:
        if (!DAT_00503b40.fade_check()) {
            mBright_mode = 1;
            DAT_00503b40.fade_in(10, 0, 0, 255, 0xfffffd);
            ret = 2;
        }
        break;
    }
    return ret;
}

#endif
