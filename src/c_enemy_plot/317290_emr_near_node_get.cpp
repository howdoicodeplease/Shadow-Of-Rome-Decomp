// Recovered from c_enemy_plot.cpp: emr_near_node_get at 0x317290, 300 bytes.
// classENEMY_PLOT::emr_near_node_get; group2; course_get inline + near_node_get inline

// Recovered from c_enemy_plot.cpp: emr_near_node_get at 0x317290, 300 bytes.
// Finds the course's node nearest to ckpos.
// NOT byte-exact yet: exact size 300, 31 words. Nearest-node logic complete;
// course-loop layout/register colouring is the same family issue as emr_node_get.

#ifndef RECOVERED_EMR_NEAR_NODE_GET_CPP
#define RECOVERED_EMR_NEAR_NODE_GET_CPP

struct EMPLOT_EMR_NODE_WORK {
    unsigned short mNode_id;        // +0x00
    unsigned char _pad_2[0x1e];
    float mPos[4];                  // +0x20
};

struct EMPLOT_EMR_COURSE_WORK {
    unsigned short mCourse_id;      // +0x00
    short mCount;                   // +0x02
    EMPLOT_EMR_NODE_WORK *mpNode;   // +0x04
};

class classENEMY_PLOT {
public:
    int mCourse_num;                // +0x00
    EMPLOT_EMR_COURSE_WORK *mpCourse; // +0x04
    EMPLOT_EMR_NODE_WORK * emr_near_node_get(float * ckpos, int course_id);
};

extern classENEMY_PLOT Enemy_plot;
extern "C" float Vu0_distance(float *, float *);

static inline EMPLOT_EMR_COURSE_WORK * course_get(int course_id)
{
    EMPLOT_EMR_COURSE_WORK * pCourse;
    int i;
    int num;

    pCourse = Enemy_plot.mpCourse;
    if (!pCourse) return 0;
    num = Enemy_plot.mCourse_num;
    for (i = 0; i < num; i++, pCourse++) {
        if (pCourse->mCourse_id == course_id) return pCourse;
    }
    return 0;
}

static inline EMPLOT_EMR_NODE_WORK * near_node_get(float * ckpos, EMPLOT_EMR_COURSE_WORK * pCwk)
{
    EMPLOT_EMR_NODE_WORK * pNear = 0;
    EMPLOT_EMR_NODE_WORK * pNode;
    float near_dist;
    float d;
    int i;

    pNode = pCwk->mpNode;
    if (!pNode) return pNear;
    pNear = 0;
    near_dist = 3.4028235e38f;
    i = 0;
    for (; i < pCwk->mCount; i++, pNode++) {
        d = Vu0_distance(ckpos, pNode->mPos);
        if (d < near_dist) {
            near_dist = d;
            pNear = pNode;
        }
    }
    return pNear;
}

EMPLOT_EMR_NODE_WORK * classENEMY_PLOT::emr_near_node_get(float * ckpos, int course_id)
{
    EMPLOT_EMR_COURSE_WORK * pCwk;

    pCwk = course_get(course_id);
    if (!pCwk) return 0;
    return near_node_get(ckpos, pCwk);
}

#endif
