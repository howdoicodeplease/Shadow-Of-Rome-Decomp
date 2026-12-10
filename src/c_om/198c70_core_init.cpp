// Recovered from c_om.cpp: core_init at 0x198c70, 920 bytes.
// object model setup

#ifndef RECOVERED_CORE_INIT_CPP
#define RECOVERED_CORE_INIT_CPP

// Recovered from c_om.cpp: classOM::core_init at 0x198c70, 920 bytes.
// Sets up an object model: marks it live, flags breakable ids, loads its
// model resource (or the replacement resource when one is set), finds the
// texture handle (VRAM area 3, else 2) and allocates the model work, freeing
// the object when that fails. It builds the model in place, sets its parts,
// adds physics when the model has any, places it at its initial position
// unless it hangs from a parent, sets up the screen adjust line, fetches its
// programs for its id and runs the main program once.

#ifndef RECOVERED_C_OM_CORE_INIT_CPP
#define RECOVERED_C_OM_CORE_INIT_CPP

#include "include/vu0.h"

class classHEAP;
class classMDR_MAN;
class classOBJ_MODEL;
class classTEX_HANDLE;
class classVRAM;
class classADJ_SCR_LINE;
class classADJ_SCR_MAN;
class classOM_COLOR;
class classOM_MAN;
class classOM;
struct MOD_HEAD;

struct MDR_MAN_INFO {
    unsigned char _pad_0[0x18];
    unsigned char mTex_id[3];      // +0x18
};

class classMODEL_BASE {
public:
    unsigned char _pad_0[0x40];
    sceVu0FVECTOR mPos;            // +0x40
    sceVu0FVECTOR mPos_old;        // +0x50
    short mDir[4];                 // +0x60
    unsigned char _pad_68[0x124 - 0x68];
    float (*mpScale)[4];           // +0x124
    unsigned char _pad_128[0x1b0 - 0x128];
    virtual void f0(void);
    virtual void f1(void);
    unsigned char _pad_1b4[0x1c0 - 0x1b4];
};

class classMODEL : public classMODEL_BASE {
public:
    void f0(void);
    void f1(void);
};

class classPHYSICS {
public:
    unsigned char _pad_0[0x14];
};

class classOM {
public:
    unsigned char mBe_flag;        // +0x00
    unsigned char mGroup;          // +0x01
    unsigned char mId;             // +0x02
    unsigned char mType;           // +0x03
    unsigned char _pad_4[2];
    unsigned short mWork_status;   // +0x06
    unsigned char mRes_group;      // +0x08
    unsigned char mRes_id;         // +0x09
    unsigned char mRes_type;       // +0x0a
    unsigned char _pad_b[0x14 - 0xb];
    int mRno;                      // +0x14
    unsigned char _pad_18[0x40 - 0x18];
    MOD_HEAD *mpLoad_model;        // +0x40
    unsigned char _pad_44[0x50 - 0x44];
    classMODEL mModel;             // +0x50
    unsigned char _pad_210[0x234 - 0x210];
    classPHYSICS *mpPhysics;       // +0x234
    unsigned char _pad_238[0x260 - 0x238];
    float mScale[4];               // +0x260
    unsigned char _pad_270[0x390 - 0x270];
    sceVu0FVECTOR mInit_pos;       // +0x390
    short mInit_dir[3];            // +0x3a0
    unsigned char _pad_3a6[0x690 - 0x3a6];
    classOM *mpParent;             // +0x690
    unsigned char _pad_694[0x6aa - 0x694];
    unsigned char mBreak;          // +0x6aa
    unsigned char _pad_6ab[1];
    unsigned char *mpModel_buf;    // +0x6ac
    unsigned char _pad_6b0[4];
    unsigned int mModel_attribute; // +0x6b4
    unsigned char _pad_6b8[0x6c0 - 0x6b8];
    unsigned char mAdj_line[0x760 - 0x6c0]; // +0x6c0
    void (*mpProg_adr)(classOM *);       // +0x760
    void (*mpAfter_prog_adr)(classOM *); // +0x764
    void (*mpQuit_prog_adr)(classOM *);  // +0x768
    void core_init(void);
};

typedef void (*OM_PROG)(classOM *);

extern classMDR_MAN DAT_004b1bf8 __attribute__((section(".sdata")));
extern int DAT_004ecd50;
extern int DAT_004bd6c0;
extern classOM_MAN DAT_004e69e0;
extern classADJ_SCR_MAN DAT_004c8ad0;
extern classOM_COLOR DAT_00551110;
extern unsigned char DAT_0042be58[];
extern OM_PROG DAT_00436900[];
extern OM_PROG DAT_00436d00[];
extern OM_PROG DAT_00437100[];

extern "C" int info_get(classMDR_MAN *, classOBJ_MODEL *);
extern "C" int info_get_d(classMDR_MAN *, classOBJ_MODEL *, unsigned char, unsigned char, unsigned char);
extern "C" MDR_MAN_INFO *search(classMDR_MAN *, unsigned char, unsigned char, short);
extern "C" classTEX_HANDLE *get_tex_handle(classVRAM *, unsigned char, unsigned int);
extern "C" int Model_need_work_size(MOD_HEAD *, unsigned int);
extern "C" unsigned int *malloc(classHEAP *, unsigned int, int);
extern "C" void free(classOM_MAN *, classOM *);
extern "C" unsigned char *init(classMODEL *, MOD_HEAD *, classTEX_HANDLE *, unsigned char *, unsigned int);
extern "C" void init_parts_disp_control(classMODEL *, unsigned char, unsigned char, unsigned char);
extern "C" int PHYSICS_get_need_work_size(classMODEL *, int, int);
extern "C" void FUN_0032ce30(classPHYSICS *, unsigned char *, classMODEL *, int, int);
extern "C" void FUN_00154f90(classADJ_SCR_LINE *, classADJ_SCR_MAN *, int);
extern "C" void init_indirect(classADJ_SCR_LINE *, classADJ_SCR_MAN *, float *, float *, int);
extern "C" void color_set_om(classOM_COLOR *, classOM *, int);
extern "C" void swap_wb(classMODEL *);
extern "C" void update_matrix(classMODEL *, unsigned int);

void *operator new(unsigned int, void *pMem);

#define TEX_ID(p) ((p)->mTex_id[0] + (((p)->mTex_id[2] << 16) + ((p)->mTex_id[1] << 8)))

void classOM::core_init(void)
{
    classTEX_HANDLE *pTex_handle;
    int i;
    MDR_MAN_INFO *pInfo;
    unsigned int need_size;

    mBe_flag = 7;
    mWork_status |= 7;
    for (i = 0; DAT_0042be58[i] != 255; i++) {
        if (mId == DAT_0042be58[i]) {
            mBreak = 1;
            break;
        }
    }
    if (mRes_group == 255) {
        info_get(&DAT_004b1bf8, (classOBJ_MODEL *)this);
    } else {
        info_get_d(&DAT_004b1bf8, (classOBJ_MODEL *)this, mRes_group, mRes_id, mRes_type);
    }
    pInfo = search(&DAT_004b1bf8, mGroup, mId, mType);
    if (pInfo) {
        pTex_handle = get_tex_handle((classVRAM *)&DAT_004ecd50, 3, TEX_ID(pInfo));
        if (!pTex_handle) {
            pTex_handle = get_tex_handle((classVRAM *)&DAT_004ecd50, 2, TEX_ID(pInfo));
        }
    }
    mpModel_buf = (unsigned char *)malloc((classHEAP *)&DAT_004bd6c0, Model_need_work_size(mpLoad_model, 0), 16);
    if (!mpModel_buf) {
        free(&DAT_004e69e0, this);
        return;
    }
    if (mRes_id >= 128) {
        mModel_attribute |= 0x800;
    }
    new (&mModel) classMODEL;
    init(&mModel, mpLoad_model, pTex_handle, mpModel_buf, mModel_attribute);
    mModel.mpScale = (float (*)[4])mScale;
    init_parts_disp_control(&mModel, mRes_group, mRes_id, mRes_type);
    need_size = PHYSICS_get_need_work_size(&mModel, mGroup, mId);
    if (need_size) {
        need_size += 20;
        mpPhysics = (classPHYSICS *)malloc((classHEAP *)&DAT_004bd6c0, need_size, 16);
        if (mpPhysics) {
            new (mpPhysics) classPHYSICS;
            FUN_0032ce30(mpPhysics, (unsigned char *)mpPhysics + 20, &mModel, mGroup, mId);
        }
    }
    if (!mpParent) {
        sceVu0CopyVector(mModel.mPos, mInit_pos);
        sceVu0CopyVector(mModel.mPos_old, mInit_pos);
        mModel.mDir[0] = mInit_dir[0];
        mModel.mDir[1] = mInit_dir[1];
        mModel.mDir[2] = mInit_dir[2];
    }
    FUN_00154f90((classADJ_SCR_LINE *)mAdj_line, &DAT_004c8ad0, 0);
    init_indirect((classADJ_SCR_LINE *)mAdj_line, &DAT_004c8ad0, mModel.mPos, mModel.mPos_old, 0);
    mpProg_adr = DAT_00436900[mId];
    mpAfter_prog_adr = DAT_00436d00[mId];
    mpQuit_prog_adr = DAT_00437100[mId];
    color_set_om(&DAT_00551110, this, 0);
    if (mBe_flag & 1) {
        if (mpProg_adr) {
            mpProg_adr(this);
        }
    }
    mRno = 1;
    swap_wb(&mModel);
    update_matrix(&mModel, 0);
}

#endif

#endif
