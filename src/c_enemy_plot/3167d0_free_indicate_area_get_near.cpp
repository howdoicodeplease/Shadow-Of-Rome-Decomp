// Recovered from c_enemy_plot.cpp: free_indicate_area_get_near at 0x3167d0, 240 bytes.
// free_indicate_area_get_near

#ifndef RECOVERED_FREE_INDICATE_AREA_GET_NEAR_CPP
#define RECOVERED_FREE_INDICATE_AREA_GET_NEAR_CPP

// classENEMY_PLOT::free_indicate_area_get_near at 0x3167d0 (240 bytes, c_enemy_plot.cpp).

struct EMPLOT_INDICATE_AREA_WORK {
    unsigned char m0;
    unsigned char mId;          // +0x1
    unsigned char mType;        // +0x2
    unsigned char _pad_3[0xc - 3];
    int mpOwner;                // +0xc
    float mPos[4];              // +0x10
    unsigned char _pad_20[0x70 - 0x20];
};

class classENEMY_PLOT {
public:
    unsigned char _pad_0[8];
    int mIndicate_area_num;                        // +0x8
    EMPLOT_INDICATE_AREA_WORK * mpIndicate_area_adr; // +0xc
    EMPLOT_INDICATE_AREA_WORK * free_indicate_area_get_near(float * pos, int id, int type);
};

extern "C" float Vu0_distance(float *, float *);

EMPLOT_INDICATE_AREA_WORK * classENEMY_PLOT::free_indicate_area_get_near(float * pos, int id, int type)
{
    EMPLOT_INDICATE_AREA_WORK * pWork;
    EMPLOT_INDICATE_AREA_WORK * pWork_near;
    float dis;
    float dis_near;
    int i;

    pWork_near = 0;
    dis_near = 3.4028235e38f;
    pWork = mpIndicate_area_adr;
    for (i = 0; i < mIndicate_area_num; i++, pWork++) {
        if (pWork->mId == id && (pWork->mType == type || type == -1) && !pWork->mpOwner) {
            dis = Vu0_distance(pWork->mPos, pos);
            if (dis < dis_near) {
                dis_near = dis;
                pWork_near = pWork;
            }
        }
    }
    return pWork_near;
}

#endif
