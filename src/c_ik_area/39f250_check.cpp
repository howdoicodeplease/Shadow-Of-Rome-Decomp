// Recovered from c_ik_area.cpp: check at 0x39f250, 656 bytes.
// tooling clean C

#ifndef RECOVERED_CHECK_CPP
#define RECOVERED_CHECK_CPP

#ifndef RECOVERED_IK_AREA_CHECK_CPP
#define RECOVERED_IK_AREA_CHECK_CPP

// classIK_AREA::check at 0x39f250 (656 bytes, c_ik_area.cpp).

struct IK_AREA_BOX {
    float mMin[3];
    float mMax[3];
};

struct IK_AREA_DATA {
    unsigned int mNum;
    unsigned int mFlag;
    IK_AREA_BOX mBox[1];
};

class classIK_AREA {
public:
    IK_AREA_DATA *mpIka_data;
    unsigned char check(float *pos, float *oya_pos);
};

inline unsigned char box_in(IK_AREA_BOX *pBox, float *pos)
{
    if (pos[0] >= pBox->mMin[0] && pos[0] <= pBox->mMax[0]
        && pos[1] >= pBox->mMin[1] && pos[1] <= pBox->mMax[1]
        && pos[2] >= pBox->mMin[2] && pos[2] <= pBox->mMax[2])
        return 1;
    return 0;
}

unsigned char classIK_AREA::check(float *pos, float *oya_pos)
{
    IK_AREA_BOX *pPos;
    int i;

    if (mpIka_data->mFlag & 1) {
        for (i = 0; i < mpIka_data->mNum; i++) {
            pPos = &mpIka_data->mBox[i];
            if (box_in(pPos, oya_pos))
                return 0;
            if (box_in(pPos, pos))
                return 0;
        }
        return 1;
    }
    for (i = 0; i < mpIka_data->mNum; i++) {
        pPos = &mpIka_data->mBox[i];
        if (box_in(pPos, oya_pos) && box_in(pPos, pos))
            return 1;
    }
    return 0;
}

#endif

#endif
