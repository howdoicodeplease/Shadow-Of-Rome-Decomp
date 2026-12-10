// Recovered from c_enemy_plot.cpp: emr_nearest_node_get at 0x317130, 340 bytes.
// emr_nearest_node_get

#ifndef RECOVERED_EMR_NEAREST_NODE_GET_CPP
#define RECOVERED_EMR_NEAREST_NODE_GET_CPP

// classENEMY_PLOT::emr_nearest_node_get at 0x317130 (340 bytes, c_enemy_plot.cpp).

struct EMPLOT_EMR_NODE_WORK {
    unsigned char _pad_0[0x20];
    float mPos[4];             // +0x20
};

struct EMPLOT_EMR_COURSE_WORK {
    short m0;
    short mNode_num;           // +0x2
    EMPLOT_EMR_NODE_WORK * mpNode; // +0x4
};

class classENEMY_PLOT {
public:
    int mEmr_course_num;       // +0x0
    EMPLOT_EMR_COURSE_WORK * mpEmr_course_adr; // +0x4
    EMPLOT_EMR_NODE_WORK * emr_nearest_node_get(float * ckpos);
};

extern "C" float Vu0_distance(float *, float *);

static inline EMPLOT_EMR_NODE_WORK * course_nearest_node_get(EMPLOT_EMR_COURSE_WORK * pCwk, float * ckpos)
{
    EMPLOT_EMR_NODE_WORK * pNode;
    EMPLOT_EMR_NODE_WORK * pNear;
    float near_dis;
    float dis;
    int i;

    pNode = pCwk->mpNode;
    if (!pNode)
        return 0;
    pNear = 0;
    near_dis = 3.4028235e38f;
    for (i = 0; i < pCwk->mNode_num; i++, pNode++) {
        dis = Vu0_distance(ckpos, pNode->mPos);
        if (dis < near_dis) {
            near_dis = dis;
            pNear = pNode;
        }
    }
    return pNear;
}

EMPLOT_EMR_NODE_WORK * classENEMY_PLOT::emr_nearest_node_get(float * ckpos)
{
    EMPLOT_EMR_NODE_WORK * pNear_node;
    EMPLOT_EMR_COURSE_WORK * pCwk;
    EMPLOT_EMR_NODE_WORK * pNode;
    int i;
    float near_dis;
    float dis;

    pCwk = mpEmr_course_adr;
    if (!pCwk)
        return 0;
    pNear_node = 0;
    near_dis = 3.4028235e38f;
    for (i = 0; i < mEmr_course_num; i++, pCwk++) {
        pNode = course_nearest_node_get(pCwk, ckpos);
        if (pNode) {
            dis = Vu0_distance(ckpos, pNode->mPos);
            if (dis < near_dis) {
                pNear_node = pNode;
                near_dis = dis;
            }
        }
    }
    return pNear_node;
}

#endif
