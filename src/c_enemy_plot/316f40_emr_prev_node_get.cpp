// Recovered from c_enemy_plot.cpp: emr_prev_node_get at 0x316f40, 376 bytes.
// inline course_get; rng

// classENEMY_PLOT::emr_prev_node_get at 0x316f40, 376 bytes.

#ifndef RECOVERED_EMR_PREV_NODE_GET_CPP
#define RECOVERED_EMR_PREV_NODE_GET_CPP

struct EMPLOT_EMR_NODE_WORK {
    unsigned short mNode_id;        // +0x00
    unsigned char _pad_2[2];
    int mLink_num;                  // +0x04
    unsigned char mLink_id[0x28];   // +0x08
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
    EMPLOT_EMR_NODE_WORK *emr_prev_node_get(EMPLOT_EMR_NODE_WORK *pNode, int course_id);
};

extern classENEMY_PLOT Enemy_plot;
extern unsigned int g_rng;

static inline EMPLOT_EMR_COURSE_WORK *course_get(int course_id)
{
    EMPLOT_EMR_COURSE_WORK *pCourse;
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

EMPLOT_EMR_NODE_WORK *classENEMY_PLOT::emr_prev_node_get(EMPLOT_EMR_NODE_WORK *pNode, int course_id)
{
    EMPLOT_EMR_COURSE_WORK *pCwk;
    EMPLOT_EMR_NODE_WORK *pTmp_node;
    unsigned short link_node_id[4];
    int link_cnt;
    int node_no;
    int i;
    int j;

    pCwk = course_get(course_id);
    if (!pCwk) return 0;
    pTmp_node = pCwk->mpNode;
    if (!pTmp_node) return 0;
    link_cnt = 0;
    for (i = 0; i < pCwk->mCount; i++, pTmp_node++) {
        for (j = 0; j < pTmp_node->mLink_num; j++) {
            if (pTmp_node->mLink_id[j] == pNode->mNode_id)
                link_node_id[link_cnt++] = pTmp_node->mNode_id;
        }
    }
    if (link_cnt) {
        unsigned int rng = g_rng;
        rng = ((rng << 1) + (rng >> 31) + 1) ^ 0x873ca9e5u;
        g_rng = rng;
        node_no = link_node_id[rng % link_cnt];
        return &pCwk->mpNode[node_no];
    }
    return 0;
}

#endif
