struct EMPLOT_EMR_COURSE_WORK {
    unsigned short id;
    unsigned char pad[6];
};

class classENEMY_PLOT {
public:
    EMPLOT_EMR_COURSE_WORK* course_work_get_id(int id);
};

EMPLOT_EMR_COURSE_WORK* classENEMY_PLOT::course_work_get_id(int id)
{
    int i;
    EMPLOT_EMR_COURSE_WORK* p =
        *(EMPLOT_EMR_COURSE_WORK **)((char*)this + 4);
    if (p == 0) {
        return 0;
    }
    int count = *(int *)((char*)this + 0);
    for (i = 0; i < count; i++) {
        if (p->id == id) {
            return p;
        }
        p = (EMPLOT_EMR_COURSE_WORK *)((char*)p + 8);
    }
    return 0;
}
