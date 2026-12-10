// Adj_scr_detail_model_regulate  0x1447e0  (296 B)  from c_adj_scr.cpp
// Initialises the "simple" adjustment manager from the "detail" one: when the
// simple manager has no model work tagged yet, copies the whole record, sets
// its virtual flag and points its substance field at the detail manager.
//
// The two records are adjacent 112-byte slots of one global array at
// 0x4c8a60 (the second slot starts at 0x4c8ad0).  That shared array is what
// keeps retail's base pointers alive: writing the source as two separate
// extern globals lets MWCC prove they do not alias and fold every access into
// absolute `lui at` / `lw` pairs (72 of 74 words off).  The recovered class is
// 108 bytes of members plus four trailing padding bytes, so the array must be
// a wrapper of { classADJ_SCR_MAN man; unsigned int tail; } -- declaring the
// four bytes as a class member instead makes the implicit copy assignment
// copy them as well (328 bytes, 73 words off).  Verified byte-exact.

class ADJ_SCR_MODEL_WORK;
class SCA_POLY;
class SCA_VERTEX;

class classADJ_SCR_MAN {
public:
    float mVertex_min[4];
    float mVertex_max[4];
    float mBase_div_rad[4];
    float mEx_div_rad[4];
    short mBase_div_num;
    short mEx_div_num;
    unsigned int mCheck_cnt;
    int mVirtual_flag;
    void *mpSubstance_adr;
    int mVirtual_floor_flag;
    float mVirtual_floor_height;
    ADJ_SCR_MODEL_WORK *mpModel_work_tag;
    ADJ_SCR_MODEL_WORK *mpModel_work_last;
    unsigned char mBlow_char_group_bit;
    unsigned char mThrough_char_group_bit;
    signed char reserved0[2];
    SCA_VERTEX *mpSca_vertex_adr;
    SCA_POLY *mpSca_poly_adr;
};

struct ADJ_MAN_SLOT {
    classADJ_SCR_MAN man;
    unsigned int tail;
};

extern ADJ_MAN_SLOT g_adj_scr_man[2];

void Adj_scr_detail_model_regulate(void);

void Adj_scr_detail_model_regulate(void)
{
    classADJ_SCR_MAN *pDetail = &g_adj_scr_man[0].man;
    classADJ_SCR_MAN *pSimple = &g_adj_scr_man[1].man;

    if (pSimple->mpModel_work_tag != 0)
        return;

    *pSimple = *pDetail;
    pSimple->mVirtual_flag = 1;
    pSimple->mpSubstance_adr = pDetail;
}
