// Recovered from c_water.cpp: init at 0x306980, 344 bytes.
// group1 clean C

#ifndef RECOVERED_INIT_CPP
#define RECOVERED_INIT_CPP

// Recovered from c_water.cpp: classWATER_SURFACE::init at 0x306980, 344 bytes.
// Sets the default water definition (512 x 512 area, 16 x 16 grid), clears
// and defaults the four layer parameters, clears every buffer pointer and
// applies the parameters. Returns 1.

extern "C" void *memset(void *dst, int c, unsigned int n);

struct WATER_PARAM {
    unsigned char active;           // +0x00
    unsigned char _pad_1[0x80 - 1];
};

struct WATER_DEFINE {
    unsigned char disp_lv;
    unsigned char pri;
    unsigned char active;
    signed char path_num;
    float min_pos_x;
    float min_pos_z;
    float max_pos_x;
    float max_pos_z;
    float height;
    float influence;
    float min_height;
    float max_height;
    float decline_rate;
    unsigned short x_div_num;
    unsigned short z_div_num;
    unsigned int reserved;
    WATER_PARAM param[4];           // +0x30
};

class classWATER_SURFACE {
public:
    WATER_DEFINE mDefine_tbl;
    unsigned int mBe_flg;           // +0x230
    unsigned int mWidth;
    unsigned int mHeight;
    unsigned int mSize_x;
    unsigned int mSize_y;
    float *mpSpeed_buf[2];          // +0x244
    float *mpHeight_buf[2];         // +0x24c
    float *mpDiff_x_buf[2];         // +0x254
    float *mpDiff_z_buf[2];         // +0x25c
    void *mpVertex;                 // +0x264
    unsigned int *mpColor[4];       // +0x268
    unsigned int mPause_flg;        // +0x278
    unsigned int mDisp_flg;         // +0x27c
    unsigned int mCount;            // +0x280
    void *mpTag_buffer;             // +0x284
    void *mpTag_draw[2][4];         // +0x288
    void param_set_default(unsigned int no);
    void param_update();
    unsigned int init();
};

unsigned int classWATER_SURFACE::init()
{
    unsigned int i;

    mDefine_tbl.disp_lv = 10;
    mDefine_tbl.pri = 0x80;
    mDefine_tbl.active = 1;
    mDefine_tbl.path_num = 1;
    mDefine_tbl.min_pos_x = 0.0f;
    mDefine_tbl.min_pos_z = 0.0f;
    mDefine_tbl.max_pos_x = 512.0f;
    mDefine_tbl.max_pos_z = 512.0f;
    mDefine_tbl.height = 50.0f;
    mDefine_tbl.influence = 0.2f;
    mDefine_tbl.min_height = -64.0f;
    mDefine_tbl.max_height = 64.0f;
    mDefine_tbl.decline_rate = 0.998f;
    mDefine_tbl.x_div_num = 16;
    mDefine_tbl.z_div_num = 16;
    for (i = 0; i < 4; i++) {
        WATER_PARAM *pParam = &mDefine_tbl.param[i];
        memset(pParam, 0, sizeof(WATER_PARAM));
        pParam->active = 1;
        param_set_default(i);
        mpColor[i] = 0;
        mpTag_draw[0][i] = 0;
        mpTag_draw[1][i] = 0;
    }
    mpTag_buffer = 0;
    mWidth = 0;
    mHeight = 0;
    mSize_x = 0;
    mSize_y = 0;
    mpSpeed_buf[0] = 0;
    mpHeight_buf[0] = 0;
    mpDiff_x_buf[0] = 0;
    mpDiff_z_buf[0] = 0;
    mpSpeed_buf[1] = 0;
    mpHeight_buf[1] = 0;
    mpDiff_x_buf[1] = 0;
    mpDiff_z_buf[1] = 0;
    mPause_flg = 0;
    mDisp_flg = 1;
    mCount = 0;
    mpVertex = 0;
    param_update();
    mBe_flg = 1;
    return 1;
}

#endif
