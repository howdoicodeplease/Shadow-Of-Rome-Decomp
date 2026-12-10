// Recovered from c_screfc.cpp: make_clut at 0x2b9260, 304 bytes.
// big10 clean C

#ifndef RECOVERED_MAKE_CLUT_CPP
#define RECOVERED_MAKE_CLUT_CPP

// Recovered from c_screfc.cpp: classSCREFC::make_clut at 0x2b9260, 304 bytes.
// Builds a 256-entry CLUT by piecewise-linear interpolation between the
// colours in pColor at the thresholds in pColor_t. Alpha is fixed at 0x80.

#ifndef RECOVERED_MAKE_CLUT_2B9260_CPP
#define RECOVERED_MAKE_CLUT_2B9260_CPP

class classSCREFC {
public:
    void make_clut(unsigned int *pClut, unsigned int *pColor, unsigned char *pColor_t, unsigned int color_num);
};

void classSCREFC::make_clut(unsigned int *pClut, unsigned int *pColor, unsigned char *pColor_t, unsigned int color_num)
{
    unsigned int i;
    int t;
    unsigned int tr;
    unsigned int tg;
    unsigned int tb;
    unsigned int j;
    unsigned int prev;

    if (color_num < 2) {
        return;
    }
    for (i = 0; i < 0x100; i++) {
        tb = tg = tr = 0x80;
        for (j = 0; j < color_num; j++) {
            if ((int)i <= pColor_t[j]) {
                prev = 0;
                if (j != 0) {
                    prev = j - 1;
                }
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
        *pClut = tr + (tg << 8) + (tb << 16) + 0x80000000;
        pClut++;
    }
}

#endif

#endif
