// Recovered from emf8.cpp: Emf8_init at 0x3c9cf0, 824 bytes.
// emf8; #pragma opt_propagation off/reset around the function (retail keeps group/id 1/3 in saved registers via daddiu and adds 0x300 at run time); short tex_no = 0x300 passed as (unsigned short)tex_no + group, texture id as literal 3

// Emf8_init at 0x3c9cf0 (emf8.cpp)
// Sets up NPC f8: its model (group 1, id 3, the part set for its kind),
// its motion, the common and kind parameters (with a random life from the
// stage's life table), its handlers and its first state.

#ifndef RECOVERED_EMF8_INIT_CPP
#define RECOVERED_EMF8_INIT_CPP

class classHEAP;
class classMDR_MAN;
class classOBJ_MODEL;
class classTEX_HANDLE;
class classVRAM;
class classWORK_MAN;
struct MOD_HEAD;
struct EM_INIT_PARAM_TBL;

struct EM_PARAM_TBL {
    short mHeight;                  // +0x0
    short mHit_height;              // +0x2
    unsigned char _pad_4[4];
    unsigned long mAttr;            // +0x8
    short *mpLife_tbl[4];           // +0x10
    short mStun[3];                 // +0x20
    short mGuard;                   // +0x26
};

class classMODEL_BASE {
public:
    unsigned char _pad_0[0x124];
    float (*mpScale)[4];            // +0x124
    unsigned char _pad_128[0x1b0 - 0x128];
    virtual void f0(void);
    virtual void f1(void);
    unsigned char _pad_1b4[0x1c0 - 0x1b4];
};

class classMODEL : public classMODEL_BASE {
public:
    void f0(void);
    void f1(void);
    unsigned char *init(MOD_HEAD *, classTEX_HANDLE *, unsigned char *, unsigned int);
    void init_parts_disp_control(unsigned char, unsigned char, unsigned char);
};

class classMOTION_BASE {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(int, int);
    void setup(classMODEL *pModel, unsigned int attr);
};

class classEMNPC_CORE {
public:
    unsigned char mBe_flag;         // +0x00
    unsigned char mGroup;           // +0x01
    unsigned char mId;              // +0x02
    unsigned char mType;            // +0x03
    unsigned char mKind;            // +0x04
    unsigned char _pad_5[3];
    unsigned char mModel_group;     // +0x08
    unsigned char mModel_id;        // +0x09
    unsigned char _pad_a;
    unsigned char mModel_kind;      // +0x0b
    unsigned char _pad_c[9];
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[0x40 - 0x18];
    MOD_HEAD *mpLoad_model;         // +0x40
    unsigned char _pad_44[0x50 - 0x44];
    classMODEL mModel;              // +0x50
    unsigned char _pad_210[0x218 - 0x210];
    classMOTION_BASE *mpMotion_base; // +0x218
    unsigned char _pad_21c[0x260 - 0x21c];
    float mScale[4];                // +0x260
    unsigned char _pad_270[0x300 - 0x270];
    float mHeight;                  // +0x300
    short mHit_height;              // +0x304
    unsigned char _pad_306[0x380 - 0x306];
    short mLife_max;                // +0x380
    short mLife;                    // +0x382
    unsigned char _pad_384[0x448 - 0x384];
    unsigned long mAttr;            // +0x448
    unsigned char _pad_450[0x4d3 - 0x450];
    signed char mMap_color;         // +0x4d3
    unsigned char _pad_4d4[0x5e8 - 0x4d4];
    short mGuard;                   // +0x5e8
    unsigned char _pad_5ea[0x698 - 0x5ea];
    void *mpMove_func_adr;          // +0x698
    void *mpDamage_func_adr;        // +0x69c
    void *mpDie_func_adr;           // +0x6a0
    unsigned char _pad_6a4[0x6c8 - 0x6a4];
    void *mpDamage_set_func_adr;    // +0x6c8
    unsigned char _pad_6cc[0x6e0 - 0x6cc];
    unsigned char *mpModel_buf;     // +0x6e0
    unsigned char _pad_6e4[4];
    int m6e8;                       // +0x6e8
    int m6ec;                       // +0x6ec
    unsigned char _pad_6f0[0x710 - 0x6f0];
    unsigned int mCtrl_attr;        // +0x710
    unsigned char _pad_714[0x778 - 0x714];
    short m778;                     // +0x778
    unsigned char _pad_77a[0x784 - 0x77a];
    short mStun[3];                 // +0x784

    void com_attr_param_set();
    void com_wep_motion_adrs_set();
    void init_param_com_init(EM_INIT_PARAM_TBL *);
    void stun_point_max_set();
    void last_com_init();
};

class classVRAM {
public:
    classTEX_HANDLE *get_tex_handle(unsigned char, unsigned int);
};

class classMDR_MAN {
public:
    void info_get_d(classOBJ_MODEL *, unsigned char, unsigned char, unsigned char);
};

class classHEAP {
public:
    unsigned int *malloc(unsigned int size, int align);
};

class classWORK_MAN {
public:
    void free(classOBJ_MODEL *);
};

extern classVRAM DAT_004ecd50;
extern classMDR_MAN DAT_004b1bf8 __attribute__((section(".sdata")));
extern classHEAP DAT_004bd6c0;
extern classWORK_MAN DAT_004e69e0;
extern EM_INIT_PARAM_TBL *DAT_0043a820[];
extern EM_PARAM_TBL *DAT_0043b970[];
extern unsigned int DAT_004ec270;
extern unsigned char DAT_004be304;

void *operator new(unsigned int, void *pMem);
int Model_need_work_size(MOD_HEAD *, unsigned int);
unsigned int Motion_need_work_size(unsigned char, unsigned char, unsigned char, unsigned char);
unsigned int Motion_class_set(unsigned char *, void *, unsigned char, unsigned char, unsigned char, unsigned char, unsigned char);
void emf8_move(classEMNPC_CORE *pEm);
void emf8_damage(classEMNPC_CORE *pEm);
void emf8_damage_set(classEMNPC_CORE *pEm, int);
void emf8_die(classEMNPC_CORE *pEm);

#pragma opt_propagation off
void Emf8_init(classEMNPC_CORE *pEm)
{
    unsigned char emf8_kind_tbl[13] = { 2, 1, 0, 2, 1, 0, 1, 2, 0, 1, 2, 0, 0 };
    classTEX_HANDLE *pTex_handle;
    unsigned char *mot_buf;
    unsigned int file_size;
    unsigned char group;
    short tex_no;
    unsigned char id;
    unsigned char kind;
    EM_PARAM_TBL *pParam_tbl;

    group = 1;
    id = 3;
    pEm->mModel_group = group;
    pEm->mModel_id = id;
    kind = emf8_kind_tbl[pEm->mKind];
    pEm->mModel_kind = kind;
    tex_no = 0x300;
    pTex_handle = DAT_004ecd50.get_tex_handle(3, (unsigned short)tex_no + group);
    DAT_004b1bf8.info_get_d((classOBJ_MODEL *)pEm, group, id, 0);
    pEm->mpModel_buf = (unsigned char *)DAT_004bd6c0.malloc(Model_need_work_size(pEm->mpLoad_model, 0), 16);
    if (!pEm->mpModel_buf) {
        DAT_004e69e0.free((classOBJ_MODEL *)pEm);
        return;
    }
    new (&pEm->mModel) classMODEL;
    pEm->mModel.init(pEm->mpLoad_model, pTex_handle, pEm->mpModel_buf, 0xc00);
    pEm->mModel.mpScale = (float (*)[4])pEm->mScale;
    pEm->mModel.init_parts_disp_control(group, id, kind);
    file_size = Motion_need_work_size(4, 0, 0, 7);
    mot_buf = (unsigned char *)DAT_004bd6c0.malloc(file_size, 16);
    Motion_class_set(mot_buf, pEm, 4, 0, 0, 7, 0);
    pEm->mpMotion_base->setup(&pEm->mModel, 0);
    pEm->mpMotion_base->v3(pEm->mKind, 0);
    pEm->init_param_com_init(DAT_0043a820[pEm->mId]);
    pParam_tbl = DAT_0043b970[pEm->mId];
    if (pParam_tbl) {
        pEm->mLife_max = pEm->mLife = pParam_tbl->mpLife_tbl[DAT_004be304][(DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5) & 0xf];
        pEm->mHit_height = pParam_tbl->mHeight;
        pEm->mHeight = pParam_tbl->mHit_height;
        pEm->mAttr = pParam_tbl->mAttr;
        pEm->com_attr_param_set();
        pEm->mStun[0] = pParam_tbl->mStun[0];
        pEm->mStun[1] = pParam_tbl->mStun[1];
        pEm->mStun[2] = pParam_tbl->mStun[2];
        pEm->stun_point_max_set();
        pEm->mGuard = pParam_tbl->mGuard;
    }
    pEm->m6e8 = 31;
    pEm->m6ec = pEm->m6e8;
    pEm->m778 = 1800;
    pEm->last_com_init();
    pEm->mpMove_func_adr = (void *)emf8_move;
    pEm->mpDamage_func_adr = (void *)emf8_damage;
    pEm->mpDamage_set_func_adr = (void *)emf8_damage_set;
    pEm->mpDie_func_adr = (void *)emf8_die;
    pEm->mCtrl_attr |= 1;
    pEm->com_wep_motion_adrs_set();
    pEm->mMap_color = 4;
    pEm->mRno1 = 1;
    pEm->mRno2 = 0;
    pEm->mRno3 = 0;
}

#endif

#pragma opt_propagation reset
