// Recovered from c_config.cpp: operation at 0x2fa340, 648 bytes.
// group2: config operation screen steps

// classCONFIG::operation at 0x2fa340, 648 bytes.

#ifndef RECOVERED_OPERATION_CPP
#define RECOVERED_OPERATION_CPP

class classANM_SPR {
public:
    int init(void);
};

class classFADE_TASK {
public:
    int fade_out(unsigned short, unsigned int, unsigned int, unsigned char, unsigned int);
    int fade_in(unsigned short, unsigned int, unsigned int, unsigned char, unsigned int);
    unsigned int fade_check(void);
};

class classHEAP {
public:
    unsigned int *malloc(unsigned int, int);
    void free(void *);
};

class classCONFIG {
public:
    classANM_SPR *mpOpe;            // +0x0
    unsigned char _pad_4[3];
    unsigned char mOpe_rno;         // +0x7
    unsigned char _pad_8[5];
    unsigned char mOpe_disp;        // +0xd
    int ope_data_load(int);
    int operation(unsigned char type);
};

extern classHEAP DAT_004ec4bc;
extern classFADE_TASK DAT_00503b40;
extern unsigned int DAT_004bd318;
extern unsigned int DAT_004ea168;

void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

int classCONFIG::operation(unsigned char type)
{
    int ret;
    unsigned int trg;

    trg = DAT_004bd318;
    ret = 0;
    switch (mOpe_rno) {
    case 0:
        mpOpe = (classANM_SPR *)DAT_004ec4bc.malloc(4012, 16);
        if (!mpOpe) {
            mOpe_rno = 3;
            return 1;
        }
        mOpe_rno++;
        mOpe_disp = 1;
        DAT_00503b40.fade_out(10, 0, 0, 255, 0xfffffd);
    case 1:
        if (DAT_00503b40.fade_check())
            break;
        mOpe_rno++;
        mOpe_disp = 2;
        mpOpe->init();
        ope_data_load(type);
        DAT_004ea168 &= ~0x10000;
        DAT_004ea168 |= 0x8000;
        DAT_00503b40.fade_in(10, 0, 0, 255, 0xfffffd);
        se_call(0x7000400, (unsigned int)this, 0, 0, 0, 0);
        break;
    case 2:
        if (trg & 2) {
            mOpe_rno++;
            DAT_00503b40.fade_out(10, 0, 0, 255, 0xfffffd);
            se_call(0x6000400, (unsigned int)this, 0, 0, 0, 0);
        }
        break;
    case 3:
        if (DAT_00503b40.fade_check())
            break;
        mOpe_disp = 1;
        if (mpOpe)
            DAT_004ec4bc.free(mpOpe);
        DAT_00503b40.fade_in(10, 0, 0, 255, 0xfffffd);
        DAT_004ea168 |= 0x10000;
        DAT_004ea168 &= ~0x8000;
        ret = 1;
        break;
    }
    return ret;
}

#endif
