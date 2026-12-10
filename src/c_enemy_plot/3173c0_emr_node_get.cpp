// Recovered from c_enemy_plot.cpp: emr_node_get at 0x3173c0, 216 bytes.
// classENEMY_PLOT::emr_node_get; group2; course_get + node_get inlines

// Recovered from c_enemy_plot.cpp: emr_node_get at 0x3173c0, 216 bytes.
// Looks up a course by id, then a node by id inside that course.
// NOT byte-exact yet: exact size (216), 22 words (loop layout/regalloc).

#ifndef RECOVERED_EMR_NODE_GET_CPP
#define RECOVERED_EMR_NODE_GET_CPP

struct EMPLOT_EMR_NODE_WORK {
    unsigned short mNode_id;        // +0x00
    unsigned char _pad_2[0x2e];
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
    EMPLOT_EMR_NODE_WORK * emr_node_get(int course_id, int node_id);
};

extern classENEMY_PLOT Enemy_plot;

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

static inline EMPLOT_EMR_NODE_WORK * node_get(EMPLOT_EMR_COURSE_WORK * pCourse, int node_id)
{
    EMPLOT_EMR_NODE_WORK * pNode;
    int i;

    pNode = pCourse->mpNode;
    if (!pNode) return 0;
    for (i = 0; i < pCourse->mCount; i++, pNode++) {
        if (pNode->mNode_id == node_id) return pNode;
    }
    return 0;
}

EMPLOT_EMR_NODE_WORK * classENEMY_PLOT::emr_node_get(int course_id, int node_id)
{
    EMPLOT_EMR_COURSE_WORK * pCourse;

    pCourse = course_get(course_id);
    if (!pCourse) return 0;
    return node_get(pCourse, node_id);
}

#endif
