// Recovered from c_screfc.cpp: init_work at 0x2e3240, 5420 bytes.
// big10 clean C

// classSCREFC::init_work at 0x2e3240, 5420 bytes.
// Clears an effect slot and fills in the default parameters of effect id.

#ifndef RECOVERED_INIT_WORK_CPP
#define RECOVERED_INIT_WORK_CPP

#include "include/vu0.h"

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

class classRANDOM {
public:
    unsigned int mt[624];
    unsigned int mti;
};

class classSCREFC {
public:
    void init_work(SCREFC_HDR *pWk, unsigned char id);
};

extern float DAT_004e4820;
extern sceVu0FMATRIX DAT_004d39b0;
extern classRANDOM DAT_00544840;

extern "C" void FUN_00125d58(void *, int, int);
extern "C" void FUN_00126f60(const char *, ...);
extern "C" void next_table(classRANDOM *);

inline unsigned int rand_u32(classRANDOM *pRnd)
{
    unsigned int y;

    if (pRnd->mti >= 624) {
        next_table(pRnd);
    }
    y = pRnd->mt[pRnd->mti++];
    y ^= y >> 11;
    y ^= (y << 7) & 0x9d2c5680;
    y ^= (y << 15) & 0xefc60000;
    y ^= y >> 18;
    return y;
}

#define DATA_SIZE(p) (unsigned short)((int *)&(p)->___DATA_END___ - (int *)((SCREFC_HDR *)(p) + 1))

static const char s_lens_size[] = "sizeof(SCREFC_LENS_FLARE) = %d\n";

void classSCREFC::init_work(SCREFC_HDR *pWk, unsigned char id)
{
    FUN_00125d58(pWk, 0, 512);
    pWk->id = id;
    pWk->pri = 0;
    pWk->hashcode = 0;
    pWk->active = 1;
    pWk->pModule = 0;
    switch (id) {
    case 1: {
        SCREFC_BASE *pEfc = (SCREFC_BASE *)pWk;
        pWk->data_size = DATA_SIZE(pEfc);
        pWk->attr = 1728;
        pWk->displv = 1;
        pEfc->clip_near = DAT_004e4820;
        pEfc->za_level = 8;
        pEfc->ambient = 0x80808080;
        pEfc->fog_color = 0xffffffff;
        pEfc->fog_level = 5.0f;
        pEfc->debug_disp = 0;
        pEfc->light1 = 0x80808080;
        pEfc->light2 = 0x80808080;
        pEfc->light3 = 0x80808080;
        break;
    }
    case 2: {
        SCREFC_EDGE_DETECT *pEfc = (SCREFC_EDGE_DETECT *)pWk;
        pWk->data_size = DATA_SIZE(pEfc);
        pWk->displv = 6;
        pEfc->color = 0x30000000;
        pEfc->thick_h = 1;
        pEfc->thick_v = 1;
        pEfc->type = 0;
        pEfc->object_id[8] = 128;
        break;
    }
    case 3: {
        SCREFC_DEPTH_OF_FIELD *pEfc = (SCREFC_DEPTH_OF_FIELD *)pWk;
        pWk->data_size = DATA_SIZE(pEfc);
        pWk->displv = 13;
        pWk->pri = 40;
        pEfc->color = 0x80808080;
        pEfc->end_z = 3000.0f;
        pEfc->start_z = 1000.0f;
        pEfc->power = 2;
        break;
    }
    case 4: {
        SCREFC_FOCUS *pEfc = (SCREFC_FOCUS *)pWk;
        pWk->data_size = DATA_SIZE(pEfc);
        pWk->attr = 32;
        pWk->displv = 13;
        pWk->pri = 45;
        pEfc->power = 1;
        pEfc->color = 0x80808080;
        pEfc->out_start_z = 50.0f;
        pEfc->out_end_z = 1000.0f;
        pEfc->in_start_z = 50.0f;
        pEfc->in_end_z = 1000.0f;
        pEfc->range = 0.5f;
        pEfc->detail = 16;
        pEfc->distance = 100.0f;
        pEfc->scope = 0;
        pEfc->type = 0;
        break;
    }
    case 5: {
        SCREFC_GRADATION_FOG *pEfc = (SCREFC_GRADATION_FOG *)pWk;
        pWk->data_size = DATA_SIZE(pEfc);
        pWk->attr = 32;
        pWk->displv = 13;
        pWk->pri = 32;
        pEfc->start_z = 500.0f;
        pEfc->end_z = 4000.0f;
        pEfc->color_num = 2;
        pEfc->color[0] = 0x80ff4040;
        pEfc->color[1] = 0x80ffffff;
        pEfc->color_t[0] = 0;
        pEfc->color_t[1] = 255;
        pEfc->alpha_num = 2;
        pEfc->alpha[0] = 0;
        pEfc->alpha[1] = 48;
        pEfc->alpha_t[0] = 0;
        pEfc->alpha_t[1] = 255;
        break;
    }
    case 6: {
        SCREFC_ANTI_FLICKER *pEfc = (SCREFC_ANTI_FLICKER *)pWk;
        pWk->data_size = DATA_SIZE(pEfc);
        pWk->attr = 0;
        pWk->displv = 16;
        pWk->pri = 255;
        pEfc->color = 0x40808080;
        pEfc->slide_l = 0;
        pEfc->slide_r = 0;
        pEfc->slide_t = 0;
        pEfc->slide_b = 0;
        break;
    }
    case 7: {
        SCREFC_DIRECTIONAL_GLOW *pEfc = (SCREFC_DIRECTIONAL_GLOW *)pWk;
        pWk->data_size = DATA_SIZE(pEfc);
        pWk->attr = 0;
        pWk->displv = 13;
        pWk->pri = 30;
        pEfc->border = 0x00a0a0a0;
        pEfc->border2 = 0x80808080;
        pEfc->color = 0x60808080;
        pEfc->feedback = 12;
        pEfc->ambient = 32;
        pEfc->length = 100;
        pEfc->scale = 100;
        pEfc->diffuse = 128;
        pEfc->ambient = 32;
        pEfc->detail = 1;
        pEfc->pitch = 90;
        pEfc->head = 45;
        pEfc->alpha_num = 2;
        pEfc->alpha[0] = 0;
        pEfc->alpha[1] = 128;
        pEfc->alpha_t[0] = 0;
        pEfc->alpha_t[1] = 255;
        FUN_00125d58(pEfc->object_id, 128, 10);
        break;
    }
    case 8: {
        SCREFC_STAR_GLARE *pEfc = (SCREFC_STAR_GLARE *)pWk;
        pWk->data_size = DATA_SIZE(pEfc);
        pWk->attr = 0;
        pWk->displv = 15;
        pEfc->alpha_num = 2;
        pEfc->alpha[0] = 0;
        pEfc->alpha[1] = 64;
        pEfc->alpha_t[0] = 0;
        pEfc->alpha_t[1] = 255;
        pEfc->objid = 0;
        pEfc->color = 0x80808080;
        pEfc->dir_num = 4;
        pEfc->dir_offset = 0;
        pEfc->scale = 16;
        pEfc->feedback = 5;
        pEfc->detail = 0;
        pEfc->attenuate = 0.9f;
        pEfc->threshold = 255;
        FUN_00125d58(pEfc->object_id, 128, 10);
        break;
    }
    case 9: {
        SCREFC_BLOOM_GLARE *pEfc = (SCREFC_BLOOM_GLARE *)pWk;
        pWk->data_size = DATA_SIZE(pEfc);
        pWk->attr = 0;
        pWk->displv = 15;
        pEfc->alpha_num = 2;
        pEfc->alpha[0] = 0;
        pEfc->alpha[1] = 64;
        pEfc->alpha_t[0] = 0;
        pEfc->alpha_t[1] = 255;
        pEfc->objid = 0;
        pEfc->color = 0x80404040;
        pEfc->feedback = 3;
        pEfc->detail = 0;
        FUN_00125d58(pEfc->object_id, 128, 10);
        break;
    }
    case 10: {
        SCREFC_EDGE_ANTIALIASE *pEfc = (SCREFC_EDGE_ANTIALIASE *)pWk;
        pWk->data_size = DATA_SIZE(pEfc);
        pWk->displv = 15;
        pWk->pri = 0;
        pEfc->alpha = 0xa0000000;
        pEfc->mode = 0;
        pEfc->level_num = 2;
        pEfc->level[0] = 0;
        pEfc->level[1] = 255;
        pEfc->level_t[0] = 0;
        pEfc->level_t[1] = 255;
        pEfc->type = 0;
        break;
    }
    case 11: {
        SCREFC_RANDOM_NOISE *pEfc = (SCREFC_RANDOM_NOISE *)pWk;
        pWk->data_size = DATA_SIZE(pEfc);
        pWk->displv = 15;
        pWk->pri = 255;
        pEfc->modulate = 0x10808080;
        pEfc->wait = 0;
        pEfc->blend = 0;
        pEfc->scale_x = 200;
        pEfc->scale_y = 100;
        pEfc->color_num = 2;
        pEfc->color[0] = 0x80000000;
        pEfc->color[1] = 0x80ffffff;
        pEfc->color_t[0] = 0;
        pEfc->color_t[1] = 255;
        pEfc->shuffle = 4;
        break;
    }
    case 12: {
        SCREFC_LIGHT_SCATTERING *pEfc = (SCREFC_LIGHT_SCATTERING *)pWk;
        pWk->data_size = DATA_SIZE(pEfc);
        pWk->attr = 32;
        pWk->displv = 13;
        pWk->pri = 0;
        pEfc->rayleigh = 0x80808080;
        pEfc->mei = 0x80808080;
        pEfc->sun = 0x80808080;
        pEfc->g = 0.0f;
        pEfc->pitch = 180;
        pEfc->head = 30;
        pEfc->level = 0;
        break;
    }
    case 13: {
        SCREFC_LIGHT_GLARE *pEfc = (SCREFC_LIGHT_GLARE *)pWk;
        sceVu0FMATRIX inv;
        pWk->data_size = DATA_SIZE(pEfc);
        pWk->displv = 13;
        pWk->pri = 1;
        pEfc->color_in = 0x80ffffff;
        pEfc->color_out = 0;
        pEfc->pos[0] = 0.0f;
        pEfc->pos[1] = 0.0f;
        pEfc->pos[2] = 100.0f;
        pEfc->pos[3] = 1.0f;
        sceVu0InversMatrix(inv, DAT_004d39b0);
        sceVu0ApplyMatrix(pEfc->pos, inv, pEfc->pos);
        pEfc->scale = 100.0f;
        pEfc->cover_num = 2;
        pEfc->cover[0] = 0;
        pEfc->cover[1] = 128;
        pEfc->cover_t[0] = 0;
        pEfc->cover_t[1] = 255;
        pEfc->detail = 16;
        pEfc->cover_scale = 16;
        pEfc->fluctuate = 0.0f;
        pEfc->speed = 0.3f;
        pEfc->shape1 = 0.1f;
        pEfc->shape2 = 0.2f;
        pEfc->shape3 = 1.0f;
        pEfc->angle = 0.0f;
        pEfc->type = 0;
        break;
    }
    case 14: {
        SCREFC_LENS_FLARE *pEfc = (SCREFC_LENS_FLARE *)pWk;
        sceVu0FMATRIX inv;
        FUN_00126f60(s_lens_size, sizeof(SCREFC_LENS_FLARE));
        pWk->data_size = DATA_SIZE(pEfc);
        pWk->displv = 15;
        pWk->pri = 10;
        pWk->attr = 0;
        pEfc->pos[0] = 0.0f;
        pEfc->pos[1] = 0.0f;
        pEfc->pos[2] = 100.0f;
        pEfc->pos[3] = 1.0f;
        sceVu0InversMatrix(inv, DAT_004d39b0);
        sceVu0ApplyMatrix(pEfc->pos, inv, pEfc->pos);
        pEfc->cover_num = 2;
        pEfc->cover[0] = 0;
        pEfc->cover[1] = 128;
        pEfc->cover_t[0] = 0;
        pEfc->cover_t[1] = 255;
        pEfc->cover_scale = 16;
        pEfc->flare_num = 0;
        {
        int i;
        for (i = 0; i < 16; i++) {
            pEfc->map[i].alpha = (rand_u32(&DAT_00544840) & 0xff) >> 3;
            if (pEfc->map[i].alpha < 16) {
                pEfc->map[i].alpha = 16;
            }
            pEfc->map[i].locate = i * 8;
            pEfc->map[i].scale = rand_u32(&DAT_00544840);
            if (pEfc->map[i].scale < 192) {
                pEfc->map[i].scale >>= 2;
            }
            if (pEfc->map[i].scale < 10) {
                pEfc->map[i].scale = 10;
            }
            pEfc->map[i].shape = i & 7;
            pEfc->map[31 - i] = pEfc->map[i];
            pEfc->map[31 - i].locate = 255 - pEfc->map[31 - i].locate;
        }
        }
        pEfc->flare_num = 32;
        {
        int i;
        unsigned int c;
        for (i = 0; i < sizeof(pEfc->shape) / sizeof(SHAPE); i++) {
            c = ((rand_u32(&DAT_00544840) & 0xff) << 16) + ((rand_u32(&DAT_00544840) & 0x7f) + ((rand_u32(&DAT_00544840) & 0xff) << 8));
            pEfc->shape[i].color[0] = c;
            pEfc->shape[i].color[1] = c | ((rand_u32(&DAT_00544840) & 0xff) << 24);
            pEfc->shape[i].color[2] = c | ((rand_u32(&DAT_00544840) & 0xff) << 24);
            pEfc->shape[i].color[3] = c;
            pEfc->shape[i].radius[0] = rand_u32(&DAT_00544840) & 0x1f;
            pEfc->shape[i].radius[1] = (rand_u32(&DAT_00544840) & 0x1f) + 128;
            pEfc->shape[i].radius[2] = 192 - (rand_u32(&DAT_00544840) & 0x1f);
            pEfc->shape[i].radius[3] = 255 - (rand_u32(&DAT_00544840) & 0x1f);
            pEfc->shape[i].detail = (rand_u32(&DAT_00544840) & 0xf) + 6;
            if (pEfc->shape[i].detail > 10) {
                pEfc->shape[i].detail = 24;
            } else {
                pEfc->shape[i].detail = 6;
            }
            pEfc->shape[i].aspect = 0;
        }
        }
        break;
    }
    case 15: {
        SCREFC_BLOOM_GLOW *pEfc = (SCREFC_BLOOM_GLOW *)pWk;
        pWk->data_size = DATA_SIZE(pEfc);
        pWk->attr = 0;
        pWk->displv = 15;
        pEfc->alpha_num = 2;
        pEfc->alpha[0] = 0;
        pEfc->alpha[1] = 128;
        pEfc->alpha_t[0] = 0;
        pEfc->alpha_t[1] = 255;
        pEfc->objid = 0;
        pEfc->color = 0x80808080;
        pEfc->feedback = 6;
        pEfc->detail = 0;
        FUN_00125d58(pEfc->object_id, 128, 10);
        break;
    }
    case 16: {
        SCREFC_COLOR_CORRECTION *pEfc = (SCREFC_COLOR_CORRECTION *)pWk;
        pWk->data_size = DATA_SIZE(pEfc);
        pWk->attr = 0;
        pWk->displv = 15;
        pWk->pri = 80;
        pEfc->type = 0;
        pEfc->color_num = 2;
        pEfc->color[0] = 0x80000000;
        pEfc->color[1] = 0x80ffffff;
        pEfc->color_t[0] = 0;
        pEfc->color_t[1] = 255;
        pEfc->alpha_num = 2;
        pEfc->alpha[0] = 64;
        pEfc->alpha[1] = 64;
        pEfc->alpha_t[0] = 0;
        pEfc->alpha_t[1] = 255;
        FUN_00125d58(pEfc->object_id, 128, 10);
        break;
    }
    case 17: {
        SCREFC_HEAT_HAZE *pEfc = (SCREFC_HEAT_HAZE *)pWk;
        pWk->data_size = DATA_SIZE(pEfc);
        pWk->displv = 15;
        pWk->pri = 60;
        pWk->attr = 32;
        pEfc->start_z = 1000.0f;
        pEfc->end_z = 3000.0f;
        pEfc->color = 0x40808080;
        pEfc->amp_h = 16;
        pEfc->amp_v = 16;
        pEfc->spd_h = 0;
        pEfc->spd_v = 16;
        pEfc->alpha_num = 2;
        pEfc->alpha[0] = 0;
        pEfc->alpha[1] = 128;
        pEfc->alpha_t[0] = 0;
        pEfc->alpha_t[1] = 255;
        pEfc->detail_h = 4;
        pEfc->detail_v = 3;
        pEfc->reduction = 0;
        break;
    }
    case 18: {
        SCREFC_WATER *pEfc = (SCREFC_WATER *)pWk;
        pWk->data_size = DATA_SIZE(pEfc);
        pWk->displv = 10;
        pWk->pri = 61;
        pWk->attr = 4096;
        pEfc->height = 100.0f;
        pEfc->blend = 0x20804040;
        pEfc->color = 0x80b06040;
        pEfc->amp_h = 32;
        pEfc->amp_v = 32;
        pEfc->spd = 24;
        pEfc->detail_h = 4;
        pEfc->detail_v = 3;
        pEfc->reduction = 1;
        pEfc->water_id = 1;
        FUN_00125d58(pEfc->object_id, 0, 10);
        pEfc->object_id[0] = 128;
        break;
    }
    case 19: {
        SCREFC_PROCEDURAL_MIST *pEfc = (SCREFC_PROCEDURAL_MIST *)pWk;
        pWk->attr = 0;
        pWk->displv = 15;
        pWk->pri = 61;
        pWk->data_size = DATA_SIZE(pEfc);
        pEfc->type = 0;
        pEfc->color_num = 2;
        pEfc->color[0] = 0x80000000;
        pEfc->color[1] = 0x80ffffff;
        pEfc->color_t[0] = 0;
        pEfc->color_t[1] = 255;
        pEfc->alpha_num = 2;
        pEfc->alpha[0] = 0;
        pEfc->alpha[1] = 128;
        pEfc->alpha_t[0] = 0;
        pEfc->alpha_t[1] = 255;
        FUN_00125d58(pEfc->object_id, 128, 10);
        pEfc->octaves = 4;
        pEfc->detail = 0;
        pEfc->zoom = 1.0f;
        pEfc->velocity = 1.0f;
        pEfc->freq_h = 0.25f;
        pEfc->freq_v = 0.5f;
        pEfc->offset[0] = 0.0f;
        pEfc->offset[1] = 0.0f;
        pEfc->offset[2] = 0.0f;
        pEfc->offset[3] = 0.5f;
        pEfc->old[0] = 0.0f;
        pEfc->old[1] = 0.0f;
        pEfc->old[2] = 0.0f;
        pEfc->seed = rand_u32(&DAT_00544840);
        pEfc->wind_pitch = 0;
        pEfc->wind_power = 0.2f;
        break;
    }
    case 20: {
        SCREFC_CROSS_FADE *pEfc = (SCREFC_CROSS_FADE *)pWk;
        pWk->data_size = DATA_SIZE(pEfc);
        pWk->attr = 0x8000;
        pWk->displv = 15;
        pWk->pri = 255;
        pEfc->rate = 1.0f;
        pEfc->frame = 50;
        pEfc->start = 0;
        pEfc->alpha = 0x80808080;
        break;
    }
    case 21: {
        SCREFC_GAMMA_CORRECT *pEfc = (SCREFC_GAMMA_CORRECT *)pWk;
        pWk->data_size = DATA_SIZE(pEfc);
        pWk->attr = 0;
        pWk->displv = 15;
        pWk->pri = 64;
        pEfc->r = 1.0f;
        pEfc->g = 1.0f;
        pEfc->b = 1.0f;
        pEfc->base = 0x80808080;
        break;
    }
    case 22: {
        SCREFC_AFTER_IMAGE *pEfc = (SCREFC_AFTER_IMAGE *)pWk;
        pWk->data_size = DATA_SIZE(pEfc);
        pWk->attr = 0x8000;
        pWk->displv = 15;
        pEfc->alpha_num = 2;
        pEfc->alpha[0] = 0;
        pEfc->alpha[1] = 128;
        pEfc->alpha_t[0] = 0;
        pEfc->alpha_t[1] = 255;
        pEfc->p_rate = 0x73737373;
        pEfc->c_rate = 0x20202020;
        pEfc->power = 128;
        FUN_00125d58(pEfc->object_id, 128, 16);
        break;
    }
    case 23: {
        SCREFC_THERMOGRAPHY *pEfc = (SCREFC_THERMOGRAPHY *)pWk;
        pWk->data_size = DATA_SIZE(pEfc);
        pWk->attr = 32;
        pWk->displv = 15;
        pEfc->start_z = 500.0f;
        pEfc->end_z = 4000.0f;
        pEfc->depth_num = 2;
        pEfc->depth[0] = 128;
        pEfc->depth[1] = 32;
        pEfc->depth_t[0] = 0;
        pEfc->depth_t[1] = 255;
        pEfc->color_num = 7;
        pEfc->color[0] = 0;
        pEfc->color[1] = 0x463600;
        pEfc->color[2] = 0x2b7f00;
        pEfc->color[3] = 0xaea0;
        pEfc->color[4] = 0x9cd9;
        pEfc->color[5] = 253;
        pEfc->color[6] = 0xffffff;
        pEfc->color_t[0] = 0;
        pEfc->color_t[1] = 54;
        pEfc->color_t[2] = 96;
        pEfc->color_t[3] = 162;
        pEfc->color_t[4] = 193;
        pEfc->color_t[5] = 224;
        pEfc->color_t[6] = 255;
        pEfc->feedback = 16;
        FUN_00125d58(pEfc->color_id, 255, 16);
        FUN_00125d58(pEfc->alpha_id, 108, 16);
        pEfc->alpha_id[9] = 0;
        pEfc->noise = 0x08808080;
        break;
    }
    }
}

#endif
