// Recovered from c_water.cpp: array_resize at 0x307300, 2096 bytes.
// classWATER_SURFACE::array_resize: water_malloc/water_free inlines, int x/y/i

// classWATER_SURFACE::array_resize at 0x307300.
#ifndef RECOVERED_ARRAY_RESIZE_CPP
#define RECOVERED_ARRAY_RESIZE_CPP

class classHEAP;

struct WATER_MCB {
    char id[4];
    WATER_MCB *next;
    classHEAP *pHeap;
    int pad;
};

struct WATER_PARAM {
    unsigned char active;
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
    WATER_PARAM param[4];
};

struct WATER_VERTEX {
    short x;
    short y;
    short z;
    short edge;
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
    WATER_VERTEX *mpVertex;         // +0x264
    unsigned int *mpColor[4];       // +0x268
    unsigned int release();
    unsigned int array_resize();
};

extern WATER_MCB *Water;
extern char DAT_004bd6c0[];

extern "C" void *malloc(classHEAP *, unsigned int, int);
extern "C" void FUN_00125d58(void *, int, unsigned int);
extern "C" void FUN_00126f60(const char *, ...);

static const char s_size_update[] = "[WATER] size update W=%d H=%d\n";
extern const char DAT_004a0d70[];
extern const char DAT_004a0d90[];

static inline void water_free(void *p)
{
    if (p) {
        unsigned char *pMcb = (unsigned char *)p - 16;
        *pMcb = '-';
        FUN_00126f60(DAT_004a0d70, pMcb);
    }
}

static inline void *water_malloc(unsigned int size)
{
    WATER_MCB *p;
    classHEAP *pHeap = (classHEAP *)DAT_004bd6c0;

    p = (WATER_MCB *)malloc(pHeap, size + 16, 16);

    if (!p) {
        return 0;
    }
    p->id[0] = 'W';
    p->id[1] = 'M';
    p->id[2] = 'C';
    p->id[3] = 'B';
    p->next = Water;
    p->pHeap = pHeap;
    Water = p;
    FUN_00126f60(DAT_004a0d90, p, size);
    return p + 1;
}

unsigned int classWATER_SURFACE::array_resize()
{
    WATER_DEFINE *pDefine = &mDefine_tbl;
    unsigned int width = pDefine->x_div_num;
    unsigned int height = pDefine->z_div_num;
    int i;
    int x;
    int y;
    unsigned int *pColor_old[4];
    unsigned int path;

    mSize_x = width + 8;
    mSize_y = height + 2;
    FUN_00126f60(s_size_update, width, height);
    if (mpVertex) {
        water_free(mpVertex);
    }
    mpVertex = (WATER_VERTEX *)water_malloc(width * height * 8);
    if (!mpVertex) {
        goto fail;
    }
    for (y = 0; y < height; y++) {
        for (x = 0; x < width; x++) {
            int e = x == 0 ? 1 : 0;
            mpVertex[x + y * width].x = x;
            mpVertex[x + y * width].y = 0;
            mpVertex[x + y * width].z = y;
            mpVertex[x + y * width].edge = e;
        }
    }
    for (i = 0; i < 4; i++) {
        pColor_old[i] = mpColor[i];
        mpColor[i] = 0;
    }
    for (i = 0; i < pDefine->path_num; i++) {
        mpColor[i] = (unsigned int *)water_malloc(pDefine->x_div_num * pDefine->z_div_num * 4);
        if (!mpColor[i]) {
            for (path = 0; path < 4; path++) {
                if (pColor_old[path]) {
                    water_free(pColor_old[path]);
                }
            }
            goto fail;
        }
        for (y = 0; y < height; y++) {
            for (x = 0; x < width; x++) {
                mpColor[i][x + y * width] = 0x80606060;
            }
        }
        if (pColor_old[i]) {
            water_free(pColor_old[i]);
            pColor_old[i] = 0;
        }
    }
    for (i = 0; i < 2; i++) {
        if (mpHeight_buf[i]) {
            water_free(mpHeight_buf[i]);
        }
        if (mpSpeed_buf[i]) {
            water_free(mpSpeed_buf[i]);
        }
        if (mpDiff_x_buf[i]) {
            water_free(mpDiff_x_buf[i]);
        }
        if (mpDiff_z_buf[i]) {
            water_free(mpDiff_z_buf[i]);
        }
        mpHeight_buf[i] = (float *)water_malloc(mSize_x * mSize_y * 4);
        mpSpeed_buf[i] = (float *)water_malloc(mSize_x * mSize_y * 4);
        mpDiff_x_buf[i] = (float *)water_malloc(mSize_x * mSize_y * 4);
        mpDiff_z_buf[i] = (float *)water_malloc(mSize_x * mSize_y * 4);
        if (!mpHeight_buf[i] || !mpSpeed_buf[i] || !mpDiff_x_buf[i] || !mpDiff_z_buf[i]) {
            goto fail;
        }
        FUN_00125d58(mpHeight_buf[i], 0, mSize_x * mSize_y * 4);
        FUN_00125d58(mpSpeed_buf[i], 0, mSize_x * mSize_y * 4);
        FUN_00125d58(mpDiff_x_buf[i], 0, mSize_x * mSize_y * 4);
        FUN_00125d58(mpDiff_z_buf[i], 0, mSize_x * mSize_y * 4);
    }
    mWidth = width;
    mHeight = height;
    return 1;
fail:
    release();
    return 0;
}

#endif
