#ifndef RECOVERED_C_ADJ_SCR_CYLINDER_INIT_CPP
#define RECOVERED_C_ADJ_SCR_CYLINDER_INIT_CPP

// Recovered from c_adj_scr.cpp: classADJ_SCR_CYLINDER::init at 0x1579c0, 172
// bytes.  Stores the manager/parent and the two position pointers into the
// classADJ_SCR base, zeroes mForm_work_num/mForm_entry_num/mpForm_work
// (mForm_entry_num twice, which retail also keeps), allocates work_num*80
// bytes from the 0x4bd6c0 heap with align 16, memsets it and records
// work_num (or leaves 0 on failure), then clears mpBreak_parent and sets
// mFloor_check_ratio to 1.0f.  The position parameters must be float (*)[4].

class classHEAP {
public:
    unsigned int malloc(unsigned int size, int align_mask);
};

class classADJ_SCR_MAN;
struct FORM_WORK;
struct VECTOR4 {
    float v[4];
};

class classADJ_SCR {
public:
    classADJ_SCR_MAN *mpManager;
    void *mpParent;
    VECTOR4 *mpPoint0;
    VECTOR4 *mpPoint1;
    short mDir_y_old;
    char pad0[2];
    int mForm_work_num;
    int mForm_entry_num;
    FORM_WORK *mpForm_work;
    float mFloor_check_ratio;
    void *mpBreak_parent;
};

class classADJ_SCR_CYLINDER : public classADJ_SCR {
public:
    char pad1[0x30 - 0x28];
    VECTOR4 mModel_pos0;
    VECTOR4 mModel_pos1;
    VECTOR4 mModel_pos_old0;
    VECTOR4 mModel_pos_old1;
    float mLen;
    void *mpCurrent_prim;

    void init(classADJ_SCR_MAN *pManager, float (*pPos)[4],
              float (*pOld)[4],
              int work_num, void *pParent);
};

extern char DAT_004bd6c0[] __attribute__((section(".data")));
extern "C" void ext_125d58(void *, int, unsigned int);

void classADJ_SCR_CYLINDER::init(classADJ_SCR_MAN *pManager,
                                 float (*pPos)[4], float (*pOld)[4],
                                 int work_num, void *pParent)
{
    mpManager = pManager;
    mpParent = pParent;
    mpPoint0 = (VECTOR4 *)pPos;
    mpPoint1 = (VECTOR4 *)pOld;
    mForm_work_num = 0;
    mForm_entry_num = 0;
    mpForm_work = 0;
    mForm_entry_num = 0;
    mpForm_work = (FORM_WORK *)((classHEAP *)DAT_004bd6c0)->malloc(
        work_num * 80, 16);
    if (mpForm_work == 0) {
        mForm_work_num = 0;
    }
    else {
        ext_125d58(mpForm_work, 0, work_num * 80);
        mForm_work_num = work_num;
    }
    mpBreak_parent = 0;
    mFloor_check_ratio = 1.0f;
}

#endif
