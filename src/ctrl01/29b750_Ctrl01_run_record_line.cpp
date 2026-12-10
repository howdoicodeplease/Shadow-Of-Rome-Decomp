// Recovered from ctrl01.cpp: Ctrl01_run_record_line at 0x29b750, 528 bytes.
// small clean C

// Ctrl01_run_record_line at 0x29b750, 528 bytes. Recovered from ctrl01.cpp.
// Race runner steering: flags another runner close beside this one (within
// 530 along the lap and 21..259 sideways), then turns toward the next
// recorded route point, slower while a hold count runs down and sharper
// when a neighbour is close.

#ifndef RECOVERED_CTRL01_RUN_RECORD_LINE_CPP
#define RECOVERED_CTRL01_RUN_RECORD_LINE_CPP

struct RACE_ROUTE_NODE;

class classRACE_ROUTE {
public:
    void get_next_node_record_point(RACE_ROUTE_NODE *pNode, float *rpos, float *vec, float *pos);
};

class classCTRL;

struct CTRL01_FREE {
    classCTRL *mpMain;              // +0x0
    unsigned char _pad_4[0x28 - 0x4];
    float mSide;                    // +0x28
    unsigned char _pad_2c[0x5a - 0x2c];
    unsigned char mHold;            // +0x5a
    unsigned char mNo_near;         // +0x5b
    unsigned char _pad_5c[0x64 - 0x5c];
    RACE_ROUTE_NODE *mpNode;        // +0x64
    float mTotal_dist;              // +0x68
};

struct CTRL02_FREE {
    classCTRL *mpCtrl[14];          // +0x0
    signed char mNum;               // +0x38
};

class classCTRL {
public:
    unsigned char _pad_0[0x90];
    float mPos[4];                  // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0x3a4 - 0xb4];
    CTRL01_FREE *mpFree;            // +0x3a4
};

extern classRACE_ROUTE DAT_00545210;

int Dir_get(float, float, float, float);
void Dir_move_slowdown(short *, short, short, short);

void Ctrl01_run_record_line(classCTRL *pCtrl)
{
    CTRL01_FREE *pCf;
    CTRL02_FREE *pCf2;
    CTRL01_FREE *pCf_t;
    int i;
    short dir_y;
    short near_flg;
    short rec_dir_y;
    float record_pos[4];
    float record_vec[4];
    int d0;
    int dist;

    pCf = pCtrl->mpFree;
    pCf2 = (CTRL02_FREE *)pCf->mpMain->mpFree;
    near_flg = 0;
    for (i = 0; i < pCf2->mNum; i++) {
        pCf_t = pCf2->mpCtrl[i]->mpFree;
        if (pCf_t == pCf)
            continue;
        d0 = (int)pCf_t->mTotal_dist % 91200;
        d0 -= (int)pCf->mTotal_dist % 91200;
        d0 = d0 < 0 ? -d0 : d0;
        if ((float)d0 < 530.0f) {
            dist = (int)(pCf->mSide - pCf_t->mSide);
            if (dist < 260 && dist > 20)
                near_flg = 1;
            if (dist > -260 && dist < -20)
                near_flg = 1;
        }
    }
    DAT_00545210.get_next_node_record_point(pCf->mpNode, record_pos, record_vec, pCtrl->mPos);
    dir_y = Dir_get(0.0f, 0.0f, record_vec[0], record_vec[2]);
    Dir_move_slowdown(&pCtrl->mDir_y, dir_y, 10, 6);
    rec_dir_y = Dir_get(pCtrl->mPos[0], pCtrl->mPos[2], record_pos[0], record_pos[2]);
    if (pCf->mHold) {
        if (pCf->mHold > 0)
            pCf->mHold--;
    } else if (!pCf->mNo_near && !near_flg) {
        Dir_move_slowdown(&pCtrl->mDir_y, rec_dir_y, 16, 10);
    } else if (near_flg) {
        Dir_move_slowdown(&pCtrl->mDir_y, rec_dir_y, 36, 4);
    } else {
        Dir_move_slowdown(&pCtrl->mDir_y, rec_dir_y, 20, 8);
    }
}

#endif
