struct EMPLOT_EMR_COURSE_WORK {
    unsigned short pad0;
    short mCount;
    int pad1;
    void* mpNode;
};

struct EMPLOT_EMR_NODE_WORK {
    unsigned short id;
    unsigned char pad[46];
};

class classENEMY_PLOT {
public:
    EMPLOT_EMR_NODE_WORK* node_work_get_id(EMPLOT_EMR_COURSE_WORK* work, int id);
};

EMPLOT_EMR_NODE_WORK* classENEMY_PLOT::node_work_get_id(
    EMPLOT_EMR_COURSE_WORK* work, int id)
{
    int i;
    EMPLOT_EMR_NODE_WORK* p = *(EMPLOT_EMR_NODE_WORK **)((char*)work + 4);
    if (p == 0) {
        return 0;
    }
    int count = *(short *)((char*)work + 2);
    for (i = 0; i < count; i++) {
        if (p->id == id) {
            return p;
        }
        p = (EMPLOT_EMR_NODE_WORK *)((char*)p + 48);
    }
    return 0;
}
