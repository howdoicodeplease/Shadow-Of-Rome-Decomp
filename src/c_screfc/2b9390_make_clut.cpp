// Recovered from c_screfc.cpp: make_clut at 0x2b9390, 224 bytes.
// group1 clean C

#ifndef RECOVERED_MAKE_CLUT_CPP
#define RECOVERED_MAKE_CLUT_CPP

// Recovered from c_screfc.cpp: classSCREFC::make_clut at 0x2b9390, 224 bytes.
// Builds a 256-entry grey CLUT by piecewise-linear interpolation of the
// alpha curve given as (threshold, alpha) pairs.

class classSCREFC {
public:
    void make_clut(unsigned int *pClut, unsigned char *pAlpha, unsigned char *pAlpha_t, unsigned int alpha_num);
};

void classSCREFC::make_clut(unsigned int *pClut, unsigned char *pAlpha, unsigned char *pAlpha_t, unsigned int alpha_num)
{
    unsigned int i;
    unsigned int j;
    int prev;
    int rate;
    int a;

    if (alpha_num < 2) {
        return;
    }
    for (i = 0; i < 0x100; i++) {
        a = 0;
        for (j = 0; j < alpha_num; j++) {
            if ((int)i <= pAlpha_t[j]) {
                prev = 0;
                if (j != 0) {
                    prev = j - 1;
                }
                if (i == pAlpha_t[prev]) {
                    rate = 0;
                } else {
                    rate = (int)((i - pAlpha_t[prev]) * 0x80) / (int)(pAlpha_t[j] - pAlpha_t[prev]);
                }
                a = pAlpha[prev] + ((rate * (pAlpha[j] - pAlpha[prev])) >> 7);
                break;
            }
        }
        *pClut = a + (a << 8) + (a << 16) + (a << 24);
        pClut++;
    }
}

#endif
