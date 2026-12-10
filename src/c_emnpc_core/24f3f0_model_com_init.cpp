// Recovered from c_emnpc_core.cpp: model_com_init at 0x24f3f0, 456 bytes.
// model_com_init

#ifndef RECOVERED_MODEL_COM_INIT_CPP
#define RECOVERED_MODEL_COM_INIT_CPP

// Recovered from c_emnpc_core.cpp: classEMNPC_CORE::model_com_init at
// 0x24f3f0, 456 bytes. Sets up an enemy or NPC's model. It looks up the
// model's entry for the character's group, id and type and finds its
// texture handle (in VRAM area 3, else area 2). It allocates the model's
// work buffer; when that fails the character is dropped from the enemy
// manager's counts and marked for removal. Otherwise it builds the model in
// place, initialises it with the loaded model, texture and buffer, points
// its scale at the character's scale, sets which parts show, and places it
// at the character's starting position and direction.

#include "include/vu0.h"

class classENEMY_MAN;
class classHEAP;
class classMDR_MAN;
class classOBJ_MODEL;
class classTEX_HANDLE;
class classVRAM;
struct MOD_HEAD;

struct MDR_MAN_INFO {
    unsigned char _pad_0[0x18];
    unsigned char mTex_id[3];      // +0x18
};

// The vtable pointer sits at +0x1b0, after the data, as MWCC lays it out.
class classMODEL_BASE {
public:
    unsigned char _pad_0[0x40];
    sceVu0FVECTOR mPos;            // +0x40
    unsigned char _pad_50[0x60 - 0x50];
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

class classEMNPC_CORE {
public:
    unsigned char mBe_flag;        // +0x00
    unsigned char mGroup;          // +0x01
    unsigned char mId;             // +0x02
    unsigned char mType;           // +0x03
    unsigned char mKind;           // +0x04
    unsigned char _pad_5[0x40 - 5];
    MOD_HEAD * mpLoad_model;       // +0x40
    unsigned char _pad_44[0x50 - 0x44];
    classMODEL mModel;             // +0x50
    unsigned char _pad_210[0x260 - 0x210];
    float mScale[4];               // +0x260
    unsigned char _pad_270[0x390 - 0x270];
    sceVu0FVECTOR mInit_pos;       // +0x390
    short mInit_dir[3];            // +0x3a0
    unsigned char _pad_3a6[0x6e0 - 0x3a6];
    unsigned char * mpModel_buf;   // +0x6e0
    void model_com_init(void);
};

extern classMDR_MAN DAT_004b1bf8 __attribute__((section(".sdata")));
extern int DAT_004ecd50;
extern int DAT_004bd6c0;
extern int DAT_004e7ce0;

extern "C" int info_get(classMDR_MAN *, classOBJ_MODEL *);
extern "C" MDR_MAN_INFO * search(classMDR_MAN *, unsigned char, unsigned char, short);
extern "C" classTEX_HANDLE * get_tex_handle(classVRAM *, unsigned char, unsigned int);
extern "C" int Model_need_work_size(MOD_HEAD *, unsigned int);
extern "C" unsigned int * malloc(classHEAP *, unsigned int, int);
extern "C" void set_fail_num_set(classENEMY_MAN *, classEMNPC_CORE *);
extern "C" void set_num_remove(classENEMY_MAN *, classEMNPC_CORE *);
extern "C" void live_num_remove(classENEMY_MAN *, classEMNPC_CORE *);
extern "C" unsigned char * init(classMODEL *, MOD_HEAD *, classTEX_HANDLE *, unsigned char *, unsigned int);
extern "C" void init_parts_disp_control(classMODEL *, unsigned char, unsigned char, unsigned char);

void * operator new(unsigned int, void * pMem);

#define TEX_ID(p) ((p)->mTex_id[0] + (((p)->mTex_id[2] << 16) + ((p)->mTex_id[1] << 8)))

void classEMNPC_CORE::model_com_init(void)
{
    classTEX_HANDLE * pTex_handle;
    MDR_MAN_INFO * pInfo;

    info_get(&DAT_004b1bf8, (classOBJ_MODEL *)this);
    pInfo = search(&DAT_004b1bf8, mGroup, mId, mType);
    if (pInfo) {
        pTex_handle = get_tex_handle((classVRAM *)&DAT_004ecd50, 3, TEX_ID(pInfo));
        if (!pTex_handle) {
            pTex_handle = get_tex_handle((classVRAM *)&DAT_004ecd50, 2, TEX_ID(pInfo));
        }
    }
    mpModel_buf = (unsigned char *)malloc((classHEAP *)&DAT_004bd6c0, Model_need_work_size(mpLoad_model, 0), 16);
    if (!mpModel_buf) {
        set_fail_num_set((classENEMY_MAN *)&DAT_004e7ce0, this);
        set_num_remove((classENEMY_MAN *)&DAT_004e7ce0, this);
        live_num_remove((classENEMY_MAN *)&DAT_004e7ce0, this);
        mBe_flag = 8;
        return;
    }
    new (&mModel) classMODEL;
    init(&mModel, mpLoad_model, pTex_handle, mpModel_buf, 0);
    mModel.mpScale = (float (*)[4])mScale;
    init_parts_disp_control(&mModel, mGroup, mId, mKind);
    sceVu0CopyVector(mModel.mPos, mInit_pos);
    mModel.mPos[3] = 1.0f;
    mModel.mDir[0] = mInit_dir[0];
    mModel.mDir[1] = mInit_dir[1];
    mModel.mDir[2] = mInit_dir[2];
}

#endif
