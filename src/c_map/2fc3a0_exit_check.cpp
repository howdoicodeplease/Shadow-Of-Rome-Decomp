// Recovered from c_map.cpp: exit_check at 0x2fc3a0, 348 bytes.
// exit_check

#ifndef RECOVERED_EXIT_CHECK_CPP
#define RECOVERED_EXIT_CHECK_CPP

// classMAP::exit_check at 0x2fc3a0 (c_map.cpp).

class classPLAYER {
public:
    unsigned char _pad_0[0x30];
    unsigned long mStatus;         // +0x30
};
class classWORK_MAN {
public:
    classPLAYER * get_pl_work_adr(int no, void * p);
};

class classMAP {
public:
    unsigned char _pad_0[14];
    unsigned char me;              // +0xe
    signed char mf;                // +0xf
    int exit_check(void);
};

extern classWORK_MAN DAT_004e69e0;
extern unsigned int DAT_004bd318;
extern unsigned int DAT_004ea16c;
extern unsigned char DAT_004f5732;

int classMAP::exit_check(void)
{
    classPLAYER * pPl;
    int ret;
    unsigned int key;

    pPl = DAT_004e69e0.get_pl_work_adr(0, 0);
    key = DAT_004bd318;
    ret = 0;
    if (mf != 0) {
        ret = -1;
    }
    if (DAT_004ea16c & 0x800) {
        ret = -1;
    } else if (DAT_004ea16c & 0x1000000) {
        ret = -1;
    } else if (DAT_004ea16c & 0x20000000) {
        ret = -1;
    } else if (pPl == 0) {
        ret = -1;
    } else if (DAT_004ea16c & 0x40000000) {
        ret = -1;
    } else if (DAT_004ea16c & 0x8000) {
        ret = -1;
    } else if (DAT_004ea16c & 0x4) {
        ret = -1;
    } else if (key & 0x40000002) {
        ret = -1;
    } else if (pPl->mStatus & 0x14000004feUL) {
        ret = -1;
    } else if (DAT_004f5732 & 0x40) {
        ret = -1;
        me = 1;
    }
    return ret;
}

#endif
