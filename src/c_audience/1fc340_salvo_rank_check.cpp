// Recovered from c_audience.cpp: salvo_rank_check at 0x1fc340, 204 bytes.
// salvo_rank_check matched (group2)

#ifndef RECOVERED_SALVO_RANK_CHECK_CPP
#define RECOVERED_SALVO_RANK_CHECK_CPP

// classAUDIENCE::salvo_rank_check at 0x1fc340 (c_audience.cpp).

class classAUDIENCE {
public:
    unsigned char salvo_rank_check(unsigned short area, int salvo);
};

extern "C" int salvo_area_check(classAUDIENCE *, unsigned short, unsigned char);

unsigned char classAUDIENCE::salvo_rank_check(unsigned short area, int salvo)
{
    int salvo_copper_min;
    int salvo_silver_min;
    int salvo_gold_min;
    unsigned char rank;

    salvo_copper_min = salvo_area_check(this, area, 2);
    if (salvo_copper_min < 0) {
        return 0;
    }
    salvo_silver_min = salvo_area_check(this, area, 3);
    salvo_gold_min = salvo_area_check(this, area, 4);
    if (salvo < salvo_copper_min) {
        rank = 0;
    } else if (salvo < salvo_silver_min) {
        rank = 2;
    } else if (salvo < salvo_gold_min) {
        rank = 3;
    } else {
        rank = 4;
    }
    return rank;
}

#endif
