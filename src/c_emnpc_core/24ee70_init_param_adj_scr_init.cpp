// init_param_adj_scr_init  0x24ee70  (108 B)  from c_emnpc_core.cpp
// If the ADJ_SCR init table is present, initialises the cylinder at
// this+0x3b0 through classADJ_SCR_CYLINDER::init(man, this+0x90,
// this+0xa0, tbl->m0/m4/m8, this), sets the floor-check ratio from
// tbl->mC, and returns 1.  A local result variable is required: the
// early-return form schedules move v0,zero after the register saves and
// differs by 26 words.  Verified byte-exact.

extern char g_adj_scr_man;

struct EM_ADJ_SCR_INIT_TBL {
    float m0;
    float m4;
    float m8;
    float mC;
};

class classEMNPC_CORE {
public:
    char pad[0x1000];
    int init_param_adj_scr_init(EM_ADJ_SCR_INIT_TBL *tbl);
};

extern "C" void adj_cyl_init(void *, void *, float (*)[4], float (*)[4],
                             float, float, float, void *);
extern "C" void adj_ratio_set(void *, float);

int classEMNPC_CORE::init_param_adj_scr_init(EM_ADJ_SCR_INIT_TBL *tbl)
{
    int result = 0;
    if (tbl != 0) {
        char *q = (char *)this;
        adj_cyl_init(q + 0x3b0, &g_adj_scr_man, (float (*)[4])(q + 0x90),
                     (float (*)[4])(q + 0xa0), tbl->m0, tbl->m4, tbl->m8,
                     this);
        adj_ratio_set(q + 0x3b0, tbl->mC);
        result = 1;
    }
    return result;
}
