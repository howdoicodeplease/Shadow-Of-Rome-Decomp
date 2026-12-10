// Recovered from c_screfc.cpp: apply_effect at 0x2e4960, 1808 bytes.
// clean C; jump table 0x4a07d0; begin_module takes the module pointer

// Recovered from c_screfc.cpp: classSCREFC::apply_effect at 0x2e4960, 1808 bytes.
// Runs one screen effect work: rebuilds its packet module when the parameter
// hash changed (or no module exists for this frame buffer), runs the per-frame
// update and then calls the module.

#ifndef RECOVERED_APPLY_EFFECT_CPP
#define RECOVERED_APPLY_EFFECT_CPP

class SCREFC_MODULE {
public:
    void *pData[2];             // +0x0
    void *pBase;                // +0x8
    unsigned short size;        // +0xc
    unsigned short mark_pt;     // +0xe
};

struct SCREFC_WORK {
    unsigned char id;           // +0x0
    unsigned char pad1[3];
    unsigned short attr;        // +0x4
    unsigned short data_size;   // +0x6
    unsigned int hashcode;      // +0x8
    SCREFC_MODULE *pModule;     // +0xc
    unsigned int data[1];       // +0x10
};

class classSCREFC {
public:
    unsigned char pad0000[0x7400];
    void *mFree[2][128];        // +0x7400
    unsigned int mFree_num[2];  // +0x7800
    unsigned char pad7808[0x7840 - 0x7808];
    SCREFC_MODULE *mpModule;    // +0x7840
    unsigned char mPre_done;    // +0x7844
    unsigned char mPost_done;   // +0x7845
    unsigned char mPre_once;    // +0x7846
    unsigned char pad7847;
    unsigned int mFrame;        // +0x7848

    void call_module(int id);
    unsigned char begin_module(SCREFC_MODULE *pM);
    SCREFC_MODULE *end_module();
    void exec_module(SCREFC_MODULE *pM);
    void screfc_base(SCREFC_WORK *pWk);
    void screfc_edge_detect(SCREFC_WORK *pWk);
    void screfc_depth_of_field(SCREFC_WORK *pWk);
    void screfc_focus(SCREFC_WORK *pWk);
    void screfc_gradation_fog(SCREFC_WORK *pWk);
    void screfc_anti_flicker(SCREFC_WORK *pWk);
    void screfc_directional_glow(SCREFC_WORK *pWk);
    void screfc_star_glare(SCREFC_WORK *pWk);
    void screfc_bloom_glare(SCREFC_WORK *pWk);
    void screfc_edge_antialiase(SCREFC_WORK *pWk);
    void screfc_random_noise(SCREFC_WORK *pWk);
    void screfc_light_scattering(SCREFC_WORK *pWk);
    void screfc_light_glare(SCREFC_WORK *pWk);
    void screfc_lens_flare(SCREFC_WORK *pWk);
    void screfc_bloom_glow(SCREFC_WORK *pWk);
    void screfc_color_correction(SCREFC_WORK *pWk);
    void screfc_heat_haze(SCREFC_WORK *pWk);
    void screfc_water(SCREFC_WORK *pWk);
    void screfc_procedural_mist(SCREFC_WORK *pWk);
    void screfc_cross_fade(SCREFC_WORK *pWk);
    void screfc_gamma_correct(SCREFC_WORK *pWk);
    void screfc_after_image(SCREFC_WORK *pWk);
    void screfc_thermography(SCREFC_WORK *pWk);
    void update_directional_glow(SCREFC_WORK *pWk);
    void update_random_noise(SCREFC_WORK *pWk);
    void update_light_scattering(SCREFC_WORK *pWk);
    void update_light_glare(SCREFC_WORK *pWk);
    void update_lens_flare(SCREFC_WORK *pWk);
    void update_heat_haze(SCREFC_WORK *pWk);
    void update_procedural_mist(SCREFC_WORK *pWk);
    void update_cross_fade(SCREFC_WORK *pWk);
    void update_after_image(SCREFC_WORK *pWk);
    void update_thermography(SCREFC_WORK *pWk);
    int is_ready(SCREFC_MODULE *pM) { return pM && pM->pData[mFrame]; }
    void free_module(SCREFC_MODULE *pM);
    void set_module(SCREFC_MODULE *pM);
    unsigned int apply_effect(SCREFC_WORK *pWk);
};

inline unsigned int calc_hash(unsigned int *p, unsigned int n)
{
    unsigned int hash = 0;
    unsigned int i;

    for (i = 0; i < n; i++) {
        unsigned int d = p[i];
        hash += (d >> (i & 31)) | (d << (32 - (i & 31)));
    }
    return hash;
}

inline unsigned int rot(unsigned int d, unsigned int s) { s &= 31; return (d >> s) | (d << (32 - s)); }
inline unsigned int rot2(unsigned int s, unsigned int d) { s &= 31; return (d >> s) | (d << (32 - s)); }
inline void classSCREFC::free_module(SCREFC_MODULE *pM)
{
    if (pM) {
        if (pM->pData[0]) {
            mFree[0][mFree_num[0]++] = pM->pData[0];
        }
        if (pM->pData[1]) {
            mFree[1][mFree_num[1]++] = pM->pData[1];
        }
        pM->pData[0] = 0;
        pM->pData[1] = 0;
    }
}

inline void classSCREFC::set_module(SCREFC_MODULE *pM)
{
    if (pM) {
        mpModule = pM;
        mpModule->pBase = mpModule->pData[mFrame];
        mpModule->mark_pt = 0;
    }
}

unsigned int classSCREFC::apply_effect(SCREFC_WORK *pWk)
{
    unsigned int *p;
    unsigned int hash;
    unsigned int i;
    SCREFC_MODULE *pM;

    if (pWk->attr & 0x20) {
        if (mPre_once) {
            if (!mPre_done) {
                mPre_done = 1;
                call_module(1);
            }
        } else {
            call_module(0);
        }
    }
    p = pWk->data;
    hash = 0;
    for (i = 0; i < pWk->data_size; i++) {
        unsigned int d = p[i];
        hash += (d >> (i & 31)) | (d << (32 - (i & 31)));
    }
    if (pWk->hashcode != hash) {
        pM = pWk->pModule;
        free_module(pM);
        pWk->pModule = 0;
        pWk->hashcode = hash;
    }
    pM = pWk->pModule;
    if (pM == 0 || (pM != 0 && pM->pData[mFrame] == 0)) {
        if (!(pWk->attr & 0x1000)) {
            begin_module(pM);
        }
        switch (pWk->id) {
        case 0:
            break;
        case 1:
            screfc_base(pWk);
            break;
        case 2:
            screfc_edge_detect(pWk);
            break;
        case 3:
            screfc_depth_of_field(pWk);
            break;
        case 4:
            screfc_focus(pWk);
            break;
        case 5:
            screfc_gradation_fog(pWk);
            break;
        case 6:
            screfc_anti_flicker(pWk);
            break;
        case 7:
            screfc_directional_glow(pWk);
            break;
        case 8:
            screfc_star_glare(pWk);
            break;
        case 9:
            screfc_bloom_glare(pWk);
            break;
        case 10:
            screfc_edge_antialiase(pWk);
            break;
        case 11:
            screfc_random_noise(pWk);
            break;
        case 12:
            screfc_light_scattering(pWk);
            break;
        case 13:
            screfc_light_glare(pWk);
            break;
        case 14:
            screfc_lens_flare(pWk);
            break;
        case 15:
            screfc_bloom_glow(pWk);
            break;
        case 16:
            screfc_color_correction(pWk);
            break;
        case 17:
            screfc_heat_haze(pWk);
            break;
        case 18:
            screfc_water(pWk);
            break;
        case 19:
            screfc_procedural_mist(pWk);
            break;
        case 20:
            screfc_cross_fade(pWk);
            break;
        case 21:
            screfc_gamma_correct(pWk);
            break;
        case 22:
            screfc_after_image(pWk);
            break;
        case 23:
            screfc_thermography(pWk);
            break;
        }
        if (!(pWk->attr & 0x1000)) {
            pWk->pModule = end_module();
        } else {
            pWk->pModule = 0;
        }
    }
    if (pWk->pModule) {
        set_module(pWk->pModule);
        switch (pWk->id) {
        case 7:
            update_directional_glow(pWk);
            break;
        case 11:
            update_random_noise(pWk);
            break;
        case 12:
            update_light_scattering(pWk);
            break;
        case 13:
            update_light_glare(pWk);
            break;
        case 14:
            update_lens_flare(pWk);
            break;
        case 17:
            update_heat_haze(pWk);
            break;
        case 18:
            break;
        case 19:
            update_procedural_mist(pWk);
            break;
        case 20:
            update_cross_fade(pWk);
            break;
        case 22:
            update_after_image(pWk);
            break;
        case 23:
            update_thermography(pWk);
            break;
        }
        mpModule = 0;
    }
    if (!(pWk->attr & 0x800)) {
        exec_module(pWk->pModule);
    }
    if (pWk->attr & 0x4000) {
        call_module(2);
        mPost_done = 1;
    }
    return 0;
}

#endif
