extern unsigned int g_rng;

struct EMPLOT_EMR_NODE_WORK {
    int m0;
    unsigned int mCount;
    int m8;
    int m12;
    EMPLOT_EMR_NODE_WORK* mNodes[1];
};

class classENEMY_PLOT {
public:
    EMPLOT_EMR_NODE_WORK* emr_next_node_get(EMPLOT_EMR_NODE_WORK* work);
};

EMPLOT_EMR_NODE_WORK* classENEMY_PLOT::emr_next_node_get(
    EMPLOT_EMR_NODE_WORK* work)
{
    if (work->mCount == 0) {
        return 0;
    }
    unsigned int rng = g_rng;
    rng = ((rng << 1) + (rng >> 31) + 1) ^ 0x873ca9e5u;
    g_rng = rng;
    return work->mNodes[rng % work->mCount];
}
