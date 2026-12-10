// Recovered from c_vram.cpp: Mapping_oim_clut at 0x12e850, 444 bytes.
// group3 clean C

#ifndef RECOVERED_MAPPING_OIM_CLUT_CPP
#define RECOVERED_MAPPING_OIM_CLUT_CPP

// Mapping_oim_clut at 0x12e850 (c_vram.cpp).

struct sceGsLoadImage {
    unsigned long d[12];
} __attribute__((aligned(16)));

extern sceGsLoadImage DAT_004be200;
extern "C" int FUN_001014e0(void *, short, short, short, short, short, short, short);   // sceGsSetDefLoadImage
extern "C" int FlushCache(int);
extern "C" int FUN_001016c8(void *, void *);    // sceGsExecLoadImage
extern "C" int FUN_001011c8(int, int);          // sceGsSyncPath

static inline unsigned short clut_adr4(unsigned short cbp, unsigned int ofs)
{
    if (cbp < 7584) {
        ofs += ((cbp & 0xf8) >> 1) | (cbp & 3);
        if (ofs >= 128) {
            return ofs + 7456;
        }
        return ((ofs << 1) & 0xfff8) + 7428 + (ofs & 3);
    }
    return cbp + ofs;
}

static inline unsigned int clut_adr8(unsigned short cbp, unsigned int ofs)
{
    unsigned int clut_adr;

    ofs <<= 2;
    if (cbp < 7584) {
        ofs += (cbp & 0xf8) >> 1;
        if (ofs >= 128) {
            clut_adr = ofs + 7456;
        } else {
            clut_adr = ((ofs << 1) & 0xfff8) + 7428;
        }
    } else {
        clut_adr = cbp + ofs;
    }
    return clut_adr;
}

void Mapping_oim_clut(unsigned int image_adrs, unsigned int v_adrs, unsigned int num, unsigned int mode)
{
    unsigned int i;
    unsigned int clut_adr;
    unsigned int ofs;

    for (i = 0; i < num; i++) {
        if (mode) {
            FUN_001014e0(&DAT_004be200, v_adrs, 1, 0, 0, 0, 16, 16);
            clut_adr = clut_adr8(v_adrs, 1);
            v_adrs = (unsigned short)clut_adr;
        } else {
            FUN_001014e0(&DAT_004be200, v_adrs, 1, 0, 0, 0, 8, 2);
            v_adrs = clut_adr4(v_adrs, 1);
        }
        FlushCache(0);
        FUN_001011c8(0, 0);
        FUN_001016c8(&DAT_004be200, (void *)image_adrs);
        image_adrs += mode ? 1024 : 64;
    }
    FUN_001011c8(0, 0);
}

#endif
