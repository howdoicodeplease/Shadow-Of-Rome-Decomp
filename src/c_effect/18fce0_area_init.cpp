// Recovered from c_effect.cpp: area_init at 0x18fce0, 196 bytes.
// classEFC_SYS::area_init: per-scene overlay work/loop sizes

#ifndef RECOVERED_AREA_INIT_CPP
#define RECOVERED_AREA_INIT_CPP

class classEFC_SYS_COMMON {
public:
    char pad0[0x12];
    unsigned short mLoop_frame;
    char pad14[0x80 - 0x14];
    unsigned int mCol[5];
    void overlay_init(unsigned short, unsigned int);
};

class classEFC_SYS : public classEFC_SYS_COMMON {
public:
    void area_init(unsigned int flag);
};

extern unsigned short DAT_004be2e8;

void classEFC_SYS::area_init(unsigned int flag)
{
    unsigned short work_num;
    unsigned short loop_frame;

    loop_frame = 120;
    work_num = 1024;
    switch (DAT_004be2e8) {
    case 206:
        work_num = 2048;
        break;
    case 534:
        loop_frame = 3600;
        break;
    case 145:
        loop_frame = 360;
        break;
    }
    overlay_init(work_num, flag);
    mLoop_frame = loop_frame;
    mCol[0] = 0x18242c30;
    mCol[1] = 0x20202428;
    mCol[2] = 0x1a6e6e6e;
    mCol[3] = 0x30404444;
    mCol[4] = 0x707f7f7f;
}

#endif
