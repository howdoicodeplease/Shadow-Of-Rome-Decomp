// Recovered from c_screfc.cpp: set_data at 0x2e5940, 1952 bytes.
// classSCREFC::set_data: find loop starts from an enum-typed local; string as static const array

// classSCREFC::set_data at 0x2e5940.
#ifndef RECOVERED_SET_DATA_CPP
#define RECOVERED_SET_DATA_CPP

class SCREFC_MODULE;
class SCREFC_HDR {
public:
    unsigned char id;
    unsigned char displv;
    unsigned char pri;
    unsigned char active;
    unsigned short attr;
    unsigned short data_size;
    unsigned int hashcode;
    SCREFC_MODULE *pModule;
};
class SCREFC_AFTER_IMAGE : public SCREFC_HDR {
public:
    unsigned char alpha[16];
    unsigned char alpha_t[16];
    unsigned int alpha_num;
    unsigned char object_id[16];
    unsigned int p_rate;
    unsigned int c_rate;
    unsigned char bias;
    unsigned char power;
    unsigned char reserved[2];
    int ___DATA_END___;
    unsigned int count;
};
class SCREFC_ANTI_FLICKER : public SCREFC_HDR {
public:
    unsigned int color;
    int slide_l;
    int slide_t;
    int slide_r;
    int slide_b;
    int ___DATA_END___;
};
class SCREFC_BASE : public SCREFC_HDR {
public:
    float clip_near;
    unsigned int max_z;
    unsigned int min_z;
    unsigned int za_level;
    unsigned int ambient;
    unsigned int fog_color;
    float fog_level;
    unsigned int light1;
    unsigned int light2;
    unsigned int light3;
    unsigned int debug_disp;
    unsigned int debug_mode;
    unsigned int cinesco;
    unsigned int animation;
    unsigned int anim_frame;
    int ___DATA_END___;
};
class SCREFC_BLOOM_GLARE : public SCREFC_HDR {
public:
    unsigned int color;
    unsigned char alpha[16];
    unsigned char alpha_t[16];
    unsigned int alpha_num;
    unsigned int objid;
    unsigned int feedback;
    unsigned int detail;
    unsigned char object_id[10];
    unsigned char _pad1_2[2];
    int ___DATA_END___;
};
class SCREFC_BLOOM_GLOW : public SCREFC_HDR {
public:
    unsigned int color;
    unsigned char alpha[16];
    unsigned char alpha_t[16];
    unsigned int alpha_num;
    unsigned int objid;
    unsigned int feedback;
    unsigned int detail;
    unsigned char object_id[10];
    unsigned char _pad2_2[2];
    int ___DATA_END___;
};
class SCREFC_COLOR_CORRECTION : public SCREFC_HDR {
public:
    unsigned int type;
    unsigned int color[16];
    unsigned char color_t[16];
    unsigned int color_num;
    unsigned char alpha[16];
    unsigned char alpha_t[16];
    unsigned int alpha_num;
    unsigned char object_id[10];
    unsigned char _pad3_2[2];
    int ___DATA_END___;
};
class SCREFC_CROSS_FADE : public SCREFC_HDR {
public:
    unsigned int frame;
    unsigned int alpha;
    int ___DATA_END___;
    unsigned int start;
    float rate;
};
class SCREFC_DEPTH_OF_FIELD : public SCREFC_HDR {
public:
    float start_z;
    float end_z;
    unsigned int power;
    unsigned int color;
    int ___DATA_END___;
};
class SCREFC_DIRECTIONAL_GLOW : public SCREFC_HDR {
public:
    int pitch;
    int head;
    unsigned int border;
    unsigned int border2;
    unsigned int color;
    unsigned int feedback;
    unsigned int detail;
    unsigned int length;
    int scale;
    unsigned char diffuse;
    unsigned char ambient;
    unsigned short reserve;
    unsigned char alpha[16];
    unsigned char alpha_t[16];
    unsigned int alpha_num;
    unsigned char object_id[10];
    unsigned char _pad4_10[10];
    float tdir[4];
    int ___DATA_END___;
    unsigned char _pad5_12[12];
};
class SCREFC_EDGE_ANTIALIASE : public SCREFC_HDR {
public:
    unsigned int reserve1;
    unsigned int reserve2;
    unsigned int alpha;
    unsigned int mode;
    unsigned char level[16];
    unsigned char level_t[16];
    unsigned int level_num;
    unsigned int type;
    int ___DATA_END___;
};
class SCREFC_EDGE_DETECT : public SCREFC_HDR {
public:
    unsigned int thick_h;
    unsigned int thick_v;
    unsigned int color;
    unsigned int type;
    unsigned char object_id[10];
    unsigned char _pad6_2[2];
    int ___DATA_END___;
};
class SCREFC_FOCUS : public SCREFC_HDR {
public:
    unsigned int reserve;
    float out_start_z;
    float out_end_z;
    float range;
    unsigned int detail;
    unsigned int power;
    unsigned int color;
    float in_start_z;
    float in_end_z;
    float distance;
    unsigned int scope;
    unsigned int type;
    float target[4];
    int ___DATA_END___;
    unsigned char _pad7_12[12];
};
class SCREFC_GAMMA_CORRECT : public SCREFC_HDR {
public:
    float r;
    float g;
    float b;
    unsigned int base;
    int ___DATA_END___;
};
class SCREFC_GRADATION_FOG : public SCREFC_HDR {
public:
    float start_z;
    float end_z;
    unsigned int color[16];
    unsigned char color_t[16];
    unsigned int color_num;
    unsigned char alpha[16];
    unsigned char alpha_t[16];
    unsigned int alpha_num;
    unsigned int type;
    int ___DATA_END___;
};
class SCREFC_HEAT_HAZE : public SCREFC_HDR {
public:
    int amp_h;
    int amp_v;
    int spd_h;
    int spd_v;
    unsigned int color;
    float start_z;
    float end_z;
    unsigned char alpha[16];
    unsigned char alpha_t[16];
    unsigned int alpha_num;
    unsigned int detail_h;
    unsigned int detail_v;
    unsigned int reduction;
    int ___DATA_END___;
    int cnt_h;
    int cnt_v;
};
class MAP {
public:
    unsigned char alpha;
    unsigned char locate;
    unsigned char shape;
    unsigned char scale;
};
class SHAPE {
public:
    unsigned int color[4];
    unsigned char radius[4];
    unsigned char detail;
    unsigned char aspect;
    unsigned short reserve2;
};
class SCREFC_LENS_FLARE : public SCREFC_HDR {
public:
    float pos[4];
    unsigned char cover[8];
    unsigned char cover_t[8];
    unsigned int cover_num;
    unsigned int cover_scale;
    unsigned int flare_num;
    MAP map[32];
    SHAPE shape[10];
    int ___DATA_END___;
};
class SCREFC_LIGHT_GLARE : public SCREFC_HDR {
public:
    float pos[4];
    unsigned int color_in;
    unsigned int color_out;
    float scale;
    unsigned int reserve1;
    unsigned int reserve2;
    unsigned char cover[16];
    unsigned char cover_t[16];
    unsigned int cover_num;
    unsigned int reserve3;
    unsigned int detail;
    unsigned int cover_scale;
    float fluctuate;
    float speed;
    float shape1;
    float shape2;
    float shape3;
    unsigned int type;
    int ___DATA_END___;
    float angle;
    unsigned char _pad8_12[12];
};
class SCREFC_LIGHT_SCATTERING : public SCREFC_HDR {
public:
    int pitch;
    int head;
    unsigned int rayleigh;
    unsigned int mei;
    unsigned int sun;
    float g;
    unsigned int level;
    int ___DATA_END___;
};
class SCREFC_PROCEDURAL_MIST : public SCREFC_HDR {
public:
    unsigned int type;
    unsigned int color[16];
    unsigned char color_t[16];
    unsigned int color_num;
    unsigned char alpha[16];
    unsigned char alpha_t[16];
    unsigned int alpha_num;
    unsigned char object_id[10];
    unsigned char _pad9_2[2];
    unsigned int octaves;
    float freq_h;
    float freq_v;
    float velocity;
    unsigned int detail;
    float zoom;
    unsigned int seed;
    int wind_pitch;
    float wind_power;
    int ___DATA_END___;
    float offset[4];
    float wind[4];
    float old[4];
};
class SCREFC_RANDOM_NOISE : public SCREFC_HDR {
public:
    unsigned int wait;
    unsigned int reserve1;
    unsigned int reserve2;
    unsigned int blend;
    unsigned int modulate;
    unsigned int scale_x;
    unsigned int scale_y;
    unsigned int color[16];
    unsigned char color_t[16];
    unsigned int color_num;
    unsigned int shuffle;
    int ___DATA_END___;
    unsigned int count;
    unsigned int seed;
};
class SCREFC_STAR_GLARE : public SCREFC_HDR {
public:
    unsigned int color;
    unsigned char alpha[16];
    unsigned char alpha_t[16];
    unsigned int alpha_num;
    unsigned int objid;
    unsigned int dir_num;
    unsigned int dir_offset;
    unsigned int scale;
    unsigned int feedback;
    unsigned int detail;
    float attenuate;
    unsigned char threshold;
    unsigned char reserve[3];
    unsigned char object_id[10];
    unsigned char _pad10_2[2];
    int ___DATA_END___;
};
class SCREFC_THERMOGRAPHY : public SCREFC_HDR {
public:
    float start_z;
    float end_z;
    unsigned char depth[16];
    unsigned char depth_t[16];
    unsigned int depth_num;
    unsigned int color[16];
    unsigned char color_t[16];
    unsigned int color_num;
    unsigned int feedback;
    unsigned char color_id[16];
    unsigned char alpha_id[16];
    unsigned int noise;
    int ___DATA_END___;
};
class SCREFC_WATER : public SCREFC_HDR {
public:
    unsigned int mode;
    int amp_h;
    int amp_v;
    int spd;
    unsigned int blend;
    unsigned int color;
    float height;
    float end_z;
    unsigned char alpha[16];
    unsigned char alpha_t[16];
    unsigned int alpha_num;
    unsigned int detail_h;
    unsigned int detail_v;
    unsigned int reduction;
    unsigned char object_id[10];
    unsigned char _pad11_2[2];
    int water_id;
    int ___DATA_END___;
    int cnt_h;
    int cnt_v;
};
class SCREFC_WORK : public SCREFC_HDR {
public:
    unsigned char work[496];
};


class SCREFC_MODULE {
public:
    void *pA;
    void *pB;
};

struct SCREFC_DATA_HDR {
    unsigned char ver;
    unsigned char pad[3];
    int ofs;
    int size;
};

struct SCREFC_WORK_V0 {
    unsigned char hdr[8];
    unsigned char data[992];
};

struct SCREFC_WORK_V1 {
    unsigned char data[976];
};

enum WORK_IDX { WORK_0 = 0, WORK_MAX = 16, WORK_BIG = 0xffffffff };
class classSCREFC {
public:
    SCREFC_WORK mWork[16];
    unsigned char pad2000[0x7400 - 0x2000];
    void *mFreeA[128];              // +0x7400
    void *mFreeB[128];              // +0x7600
    int mFreeA_num;                 // +0x7800
    int mFreeB_num;                 // +0x7804
    SCREFC_MODULE *mModule[5];      // +0x7808
    unsigned char pad781c[0x7844 - 0x781c];
    unsigned char m7844;
    unsigned char m7845;
    unsigned char m7846;

    void free_module(SCREFC_MODULE *pM);
    SCREFC_HDR *find(unsigned char id);
    void init_work(SCREFC_HDR *pWk, unsigned char id);
    void set_data(unsigned char *pBuf);
};

extern "C" void FUN_00125ba0(void *, const void *, int);
extern "C" void FUN_00125d58(void *, int, int);
extern "C" void FUN_00126f60(const char *, ...);

inline void classSCREFC::free_module(SCREFC_MODULE *pM)
{
    if (pM) {
        if (pM->pA) {
            mFreeA[mFreeA_num++] = pM->pA;
        }
        if (pM->pB) {
            mFreeB[mFreeB_num++] = pM->pB;
        }
        pM->pA = 0;
        pM->pB = 0;
    }
}

inline SCREFC_HDR *classSCREFC::find(unsigned char id)
{
    WORK_IDX st = WORK_0;
    for (unsigned int i = st; i < 16; i++) {
        if (mWork[i].id == id) {
            return &mWork[i];
        }
    }
    return 0;
}

#define DATA_SIZE(p) (unsigned short)((int *)&(p)->___DATA_END___ - (int *)((SCREFC_HDR *)(p) + 1))
static const char s_base_size[] = "SCREFCBASE SIZE = %d\n";

#define SPR ((unsigned char *)0x70000000)

void classSCREFC::set_data(unsigned char *pBuf)
{
    SCREFC_DATA_HDR *pHdr;

    for (unsigned int i = 0; i < 16; i++) {
        if (mWork[i].id) {
            free_module(mWork[i].pModule);
            mWork[i].pModule = 0;
        }
    }
    for (unsigned int i = 0; i < 5; i++) {
        free_module(mModule[i]);
        mModule[i] = 0;
    }
    m7846 = 1;
    m7844 = 0;
    m7845 = 0;
    pHdr = (SCREFC_DATA_HDR *)pBuf;
    if (pHdr->ver < 128) {
        return;
    }
    if (pHdr->ver == 128) {
        FUN_00125ba0(SPR, pBuf + pHdr->ofs, pHdr->size);
        SCREFC_WORK_V0 *pOld = (SCREFC_WORK_V0 *)SPR;
        for (unsigned int i = 0; i < 16; i++) {
            mWork[i].active = 1;
            FUN_00125ba0(mWork[i].work, pOld[i].data, 248);
        }
    } else if (pHdr->ver < 132) {
        FUN_00125ba0(SPR, pBuf + pHdr->ofs, pHdr->size);
        SCREFC_WORK_V1 *pOld = (SCREFC_WORK_V1 *)SPR;
        for (unsigned int i = 0; i < 16; i++) {
            FUN_00125ba0(&mWork[i], &pOld[i], 512);
        }
        if (pHdr->ver < 131) {
            SCREFC_HDR *pWk = find(10);
            if (pWk) {
                init_work(pWk, 10);
            }
        } else {
            for (unsigned int i = 0; i < 16; i++) {
                if (mWork[i].id == 13) {
                    SCREFC_LIGHT_GLARE *pEfc = (SCREFC_LIGHT_GLARE *)&mWork[i];
                    if (pEfc->cover_scale == 0) {
                        pEfc->cover_scale = 16;
                    }
                }
                if (mWork[i].id == 2) {
                    SCREFC_EDGE_DETECT *pEfc = (SCREFC_EDGE_DETECT *)&mWork[i];
                    pEfc->object_id[8] = 128;
                    pEfc->thick_h = 1;
                    pEfc->thick_v = 1;
                    pEfc->type = 0;
                }
                mWork[i].hashcode = 0;
            }
        }
    } else if (pHdr->ver < 133) {
        FUN_00125ba0(this, pBuf + pHdr->ofs, pHdr->size);
        for (unsigned int i = 0; i < 16; i++) {
            if (mWork[i].id == 16) {
                SCREFC_COLOR_CORRECTION *pEfc = (SCREFC_COLOR_CORRECTION *)&mWork[i];
                FUN_00125d58(pEfc->object_id, 128, 10);
            }
        }
    } else {
        FUN_00125ba0(this, pBuf + pHdr->ofs, pHdr->size);
    }
    for (unsigned int i = 0; i < 16; i++) {
        SCREFC_HDR *pWk = &mWork[i];
        pWk->hashcode = 0;
        pWk->pModule = 0;
        pWk->data_size = 0;
        switch (pWk->id) {
        case 1: {
            SCREFC_BASE *pEfc = (SCREFC_BASE *)pWk;
            pWk->data_size = DATA_SIZE(pEfc);
            FUN_00126f60(s_base_size, pWk->data_size);
            pWk->attr = 1728;
            break;
        }
        case 2: {
            SCREFC_EDGE_DETECT *pEfc = (SCREFC_EDGE_DETECT *)pWk;
            pWk->data_size = DATA_SIZE(pEfc);
            break;
        }
        case 3: {
            SCREFC_DEPTH_OF_FIELD *pEfc = (SCREFC_DEPTH_OF_FIELD *)pWk;
            pWk->data_size = DATA_SIZE(pEfc);
            break;
        }
        case 4: {
            SCREFC_FOCUS *pEfc = (SCREFC_FOCUS *)pWk;
            pWk->data_size = DATA_SIZE(pEfc);
            pWk->attr = 32;
            break;
        }
        case 5: {
            SCREFC_GRADATION_FOG *pEfc = (SCREFC_GRADATION_FOG *)pWk;
            pWk->data_size = DATA_SIZE(pEfc);
            pWk->attr = 32;
            break;
        }
        case 6: {
            SCREFC_ANTI_FLICKER *pEfc = (SCREFC_ANTI_FLICKER *)pWk;
            pWk->data_size = DATA_SIZE(pEfc);
            pWk->attr = 0;
            break;
        }
        case 7: {
            SCREFC_DIRECTIONAL_GLOW *pEfc = (SCREFC_DIRECTIONAL_GLOW *)pWk;
            pWk->data_size = DATA_SIZE(pEfc);
            pWk->attr = 0;
            break;
        }
        case 8: {
            SCREFC_STAR_GLARE *pEfc = (SCREFC_STAR_GLARE *)pWk;
            pWk->data_size = DATA_SIZE(pEfc);
            pWk->attr = 0;
            break;
        }
        case 9: {
            SCREFC_BLOOM_GLARE *pEfc = (SCREFC_BLOOM_GLARE *)pWk;
            pWk->data_size = DATA_SIZE(pEfc);
            pWk->attr = 0;
            break;
        }
        case 10: {
            SCREFC_EDGE_ANTIALIASE *pEfc = (SCREFC_EDGE_ANTIALIASE *)pWk;
            pWk->data_size = DATA_SIZE(pEfc);
            break;
        }
        case 11: {
            SCREFC_RANDOM_NOISE *pEfc = (SCREFC_RANDOM_NOISE *)pWk;
            pWk->data_size = DATA_SIZE(pEfc);
            break;
        }
        case 12: {
            SCREFC_LIGHT_SCATTERING *pEfc = (SCREFC_LIGHT_SCATTERING *)pWk;
            pWk->data_size = DATA_SIZE(pEfc);
            pWk->attr = 32;
            break;
        }
        case 13: {
            SCREFC_LIGHT_GLARE *pEfc = (SCREFC_LIGHT_GLARE *)pWk;
            pWk->data_size = DATA_SIZE(pEfc);
            pEfc->angle = 0.0f;
            break;
        }
        case 14: {
            SCREFC_LENS_FLARE *pEfc = (SCREFC_LENS_FLARE *)pWk;
            pWk->data_size = DATA_SIZE(pEfc);
            break;
        }
        case 15: {
            SCREFC_BLOOM_GLOW *pEfc = (SCREFC_BLOOM_GLOW *)pWk;
            pWk->data_size = DATA_SIZE(pEfc);
            pWk->attr = 0;
            break;
        }
        case 23: {
            SCREFC_THERMOGRAPHY *pEfc = (SCREFC_THERMOGRAPHY *)pWk;
            pWk->data_size = DATA_SIZE(pEfc);
            pWk->attr = 4128;
            break;
        }
        case 16: {
            SCREFC_COLOR_CORRECTION *pEfc = (SCREFC_COLOR_CORRECTION *)pWk;
            pWk->data_size = DATA_SIZE(pEfc);
            pWk->attr = 0;
            break;
        }
        case 17: {
            SCREFC_HEAT_HAZE *pEfc = (SCREFC_HEAT_HAZE *)pWk;
            pWk->attr = 32;
            pWk->data_size = DATA_SIZE(pEfc);
            break;
        }
        case 18: {
            SCREFC_WATER *pEfc = (SCREFC_WATER *)pWk;
            pWk->attr = 4096;
            pWk->data_size = DATA_SIZE(pEfc);
            break;
        }
        case 19: {
            SCREFC_PROCEDURAL_MIST *pEfc = (SCREFC_PROCEDURAL_MIST *)pWk;
            pWk->attr = 0;
            pWk->data_size = DATA_SIZE(pEfc);
            pEfc->offset[0] = 0.0f;
            pEfc->offset[1] = 0.0f;
            pEfc->offset[2] = 0.0f;
            pEfc->offset[3] = 0.5f;
            pEfc->old[0] = 0.0f;
            pEfc->old[1] = 0.0f;
            pEfc->old[2] = 0.0f;
            pEfc->old[3] = 0.0f;
            pEfc->wind[0] = 0.0f;
            pEfc->wind[1] = 0.0f;
            pEfc->wind[2] = 0.0f;
            pEfc->wind[3] = 0.0f;
            break;
        }
        case 21: {
            SCREFC_GAMMA_CORRECT *pEfc = (SCREFC_GAMMA_CORRECT *)pWk;
            pWk->data_size = DATA_SIZE(pEfc);
            pWk->attr = 0;
            break;
        }
        }
    }
}

#endif
