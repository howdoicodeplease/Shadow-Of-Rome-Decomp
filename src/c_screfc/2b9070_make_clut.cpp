// Recovered from c_screfc.cpp: make_clut at 0x2b9070, 496 bytes.
// big10 clean C

#ifndef RECOVERED_MAKE_CLUT_CPP
#define RECOVERED_MAKE_CLUT_CPP

// Recovered from c_screfc.cpp: classSCREFC::make_clut at 0x2b9070.
// Builds a 256-entry CLUT by piecewise-linear interpolation: RGB between
// the colours in pColor at the thresholds in pColor_t, alpha between the
// values in pAlpha at the thresholds in pAlpha_t.

#ifndef RECOVERED_MAKE_CLUT_2B9070_CPP
#define RECOVERED_MAKE_CLUT_2B9070_CPP

class classSCREFC {
public:
    void make_clut(unsigned int *pClut, unsigned int *pColor, unsigned char *pColor_t, unsigned int color_num,
                                     unsigned char *pAlpha, unsigned char *pAlpha_t, unsigned int alpha_num);
};

static inline unsigned int prev_no(unsigned int j)
{
    if (j != 0) {
        return j - 1;
    }
    return 0;
}

void classSCREFC::make_clut(unsigned int *pClut, unsigned int *pColor, unsigned char *pColor_t, unsigned int color_num,
                                     unsigned char *pAlpha, unsigned char *pAlpha_t, unsigned int alpha_num)
{
    unsigned int i;
    unsigned int tr;
    unsigned int tg;
    unsigned int ta;
    unsigned int tb;
    unsigned int j;
    int t;
    unsigned int prev;

    if (alpha_num < 2) {
        return;
    }
    if (color_num < 2) {
        return;
    }
    for (i = 0; i < 0x100; i++) {
        tb = tg = tr = 0x80;
        ta = 0;
        for (j = 0; j < color_num; j++) {
            if ((int)i <= pColor_t[j]) {
                prev = prev_no(j);
                if (i == pColor_t[prev]) {
                    t = 0;
                } else {
                    t = (int)((i - pColor_t[prev]) << 7) / (int)(pColor_t[j] - pColor_t[prev]);
                }
                tr = (pColor[prev] & 0xff) + ((t * ((pColor[j] & 0xff) - (pColor[prev] & 0xff))) >> 7);
                tg = ((pColor[prev] >> 8) & 0xff) + ((t * (((pColor[j] >> 8) & 0xff) - ((pColor[prev] >> 8) & 0xff))) >> 7);
                tb = ((pColor[prev] >> 16) & 0xff) + ((t * (((pColor[j] >> 16) & 0xff) - ((pColor[prev] >> 16) & 0xff))) >> 7);
                break;
            }
        }
        {
            unsigned int j;

            for (j = 0; j < alpha_num; j++) {
                if ((int)i <= pAlpha_t[j]) {
                    prev = prev_no(j);
                    if (i == pAlpha_t[prev]) {
                        t = 0;
                    } else {
                        t = (int)((i - pAlpha_t[prev]) << 7) / (int)(pAlpha_t[j] - pAlpha_t[prev]);
                    }
                    ta = pAlpha[prev] + ((t * (pAlpha[j] - pAlpha[prev])) >> 7);
                    break;
                }
            }
        }
        *pClut = tr + (tg << 8) + (tb << 16) + (ta << 24);
        pClut++;
    }
}

#endif

#endif
