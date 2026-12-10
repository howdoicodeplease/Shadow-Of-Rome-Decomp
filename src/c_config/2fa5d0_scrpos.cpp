// Recovered from c_config.cpp: scrpos at 0x2fa5d0, 1068 bytes.
// fable2 clean C

// Recovered from c_config.cpp: classCONFIG::scrpos at 0x2fa5d0, 1068 bytes.
// Screen position adjust: fade to the test pattern, move the picture two
// pixels at a time with the pad, then accept (1) or cancel and restore (2).

#ifndef RECOVERED_SCRPOS_CPP
#define RECOVERED_SCRPOS_CPP

class classFADE_TASK {
public:
    int fade_out(unsigned short, unsigned int, unsigned int, unsigned char, unsigned int);
    unsigned int fade_check();
    int fade_in(unsigned short, unsigned int, unsigned int, unsigned char, unsigned int);
};

class classCONFIGDATA {
public:
    unsigned char _pad_0[5];
    signed char mScr_x;         // +0x5
    signed char mScr_y;         // +0x6
};

class classCONFIG {
public:
    unsigned char _pad_0[7];
    unsigned char mRno;         // +0x7
    unsigned char _pad_8[4];
    signed char mResult;        // +0xc
    unsigned char mBright_mode; // +0xd
    unsigned char _pad_e[0x1e - 0xe];
    signed char mScr_x_bak;     // +0x1e
    signed char mScr_y_bak;     // +0x1f
    int scrpos(void);
};

extern classFADE_TASK DAT_00503b40;
extern classCONFIGDATA DAT_00551400;
extern unsigned int DAT_004bd318;

extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" void config_update(classCONFIGDATA *);

int classCONFIG::scrpos(void)
{
    int ret;
    unsigned int trg;

    trg = DAT_004bd318;
    ret = 0;
    switch (mRno) {
    case 0:
        mBright_mode = 1;
        mRno++;
        mScr_x_bak = DAT_00551400.mScr_x;
        mScr_y_bak = DAT_00551400.mScr_y;
        DAT_00503b40.fade_out(10, 0, 0, 255, 0xfffffd);
        break;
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
        if (trg & 1) {
            mRno++;
            mResult = 1;
            se_call(0x4000400, (unsigned int)this, 0, 0, 0, 0);
            DAT_00503b40.fade_out(10, 0, 0, 255, 0xfffffd);
        } else if (trg & 2) {
            mRno++;
            mResult = 2;
            DAT_00551400.mScr_x = mScr_x_bak;
            DAT_00551400.mScr_y = mScr_y_bak;
            se_call(0x6000400, (unsigned int)this, 0, 0, 0, 0);
            DAT_00503b40.fade_out(10, 0, 0, 255, 0xfffffd);
        } else {
            if (trg & 0x30) {
                if (trg & 0x20) {
                    if (DAT_00551400.mScr_y > -8) {
                        se_call(0x3000400, (unsigned int)this, 0, 0, 0, 0);
                        DAT_00551400.mScr_y -= 2;
                    }
                } else {
                    if (DAT_00551400.mScr_y < 8) {
                        se_call(0x3000400, (unsigned int)this, 0, 0, 0, 0);
                        DAT_00551400.mScr_y += 2;
                    }
                }
                DAT_00551400.mScr_y &= ~1;
            }
            if (trg & 0xc) {
                if (trg & 8) {
                    if (DAT_00551400.mScr_x > -8) {
                        se_call(0x3000400, (unsigned int)this, 0, 0, 0, 0);
                        DAT_00551400.mScr_x -= 2;
                    }
                } else {
                    if (DAT_00551400.mScr_x < 8) {
                        se_call(0x3000400, (unsigned int)this, 0, 0, 0, 0);
                        DAT_00551400.mScr_x += 2;
                    }
                }
                DAT_00551400.mScr_x &= ~1;
            }
            config_update(&DAT_00551400);
        }
        break;
    case 4:
        if (!DAT_00503b40.fade_check()) {
            mBright_mode = 1;
            DAT_00503b40.fade_in(10, 0, 0, 255, 0xfffffd);
            ret = mResult;
        }
        break;
    }
    return ret;
}

#endif
