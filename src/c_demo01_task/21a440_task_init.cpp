// Recovered from c_demo01_task.cpp: task_init at 0x21a440, 348 bytes.
// classDEMO01_TASK::task_init

#ifndef RECOVERED_TASK_INIT_CPP
#define RECOVERED_TASK_INIT_CPP

class classTEX_HANDLE;
class classFADE_TASK {
public:
    void fade_in(unsigned short, unsigned int, unsigned int, unsigned char, unsigned int);
};

class classVRAM {
public:
    void frame_free(unsigned char);
    void frame_init(unsigned char);
    classTEX_HANDLE *get_tex_handle(unsigned char, unsigned int);
};

class classRESOURCE {
public:
    void init(unsigned char);
    void demo_data_load(unsigned char, unsigned char);
};

class classEFFANIM {
public:
    void reset();
};

class classTEX_HANDLE;

// class classTASK_MODULE, DWARF record 0x686d21
class classTASK_MODULE {
public:
    unsigned char mRno0;
    unsigned char mRno1;
    unsigned char mRno2;
    unsigned char mRno3;
    unsigned char mCnt0;
    unsigned char mCnt1;
    unsigned char mCnt2;
    unsigned char mCnt3;
};
// class classDEMO01_TASK, DWARF record 0x67d2f0
class classDEMO01_TASK : public classTASK_MODULE {
public:
    unsigned char mPix_id;
    unsigned char mCnt8;
    unsigned char mCnt82;
    signed char mTimer8;
    short mTimer16;
    unsigned char _pad1_2[2];
    classTEX_HANDLE *pmhDemo_tex;
    void task_init();
};


extern classFADE_TASK DAT_00503b40;
extern classVRAM DAT_004ecd50;
extern classRESOURCE DAT_004bf9c0;
extern classEFFANIM DAT_00568840;
extern unsigned char DAT_00551401;
extern unsigned char DAT_004be2f9;

void classDEMO01_TASK::task_init()
{
    mRno0 = 1;
    mCnt8 = 0;
    mCnt82 = 0;
    mTimer8 = 0;
    mTimer16 = 0;
    DAT_004bf9c0.init(1);
    DAT_004ecd50.frame_free(3);
    DAT_004ecd50.frame_init(3);
    DAT_00568840.reset();
    if (DAT_00551401 == 1)
        DAT_004bf9c0.demo_data_load(0, 4);
    else
        DAT_004bf9c0.demo_data_load(0, 1);
    pmhDemo_tex = DAT_004ecd50.get_tex_handle(3, 0x1410);
    switch (DAT_004be2f9) {
    case 0:
        mPix_id = 2;
        break;
    case 2:
        mPix_id = 1;
        break;
    case 1:
    case 9:
        mPix_id = 0;
        break;
    case 10:
        mPix_id = 3;
        break;
    default:
        mPix_id = 2;
        break;
    }
    DAT_00503b40.fade_in(90, 0, 0, 255, 0xfffffd);
}

#endif
