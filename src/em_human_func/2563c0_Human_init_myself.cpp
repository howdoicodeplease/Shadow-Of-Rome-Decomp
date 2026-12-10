// Recovered from em_human_func.cpp: Human_init_myself at 0x2563c0, 208 bytes.
// small thread clean C

#ifndef RECOVERED_HUMAN_INIT_MYSELF_CPP
#define RECOVERED_HUMAN_INIT_MYSELF_CPP

// Human_init_myself  0x2563c0  (208 bytes)  from em_human_func.cpp
// Registers the NPC with the sharing manager, allocates and sets up its
// controller and installs the human move/quit handlers.

class classHEAP;
class classWORK_CORE;
class classEM_SHARING_MAN;
class classEMNPC_EX;

class classEM_SHARING {
public:
    char pad[4];
};

class classEM_CONTROLLER {
public:
    char pad0[0x648];
    classEM_SHARING *mpSharing; // +0x648
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup; // +0x1
    unsigned char mId; // +0x2
    unsigned char _pad_3[13];
    unsigned char mCtrl_type; // +0x10
    unsigned char _pad_11[0x90 - 0x11];
    float mPos[4]; // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mRot_y; // +0xb2
    unsigned char _pad_b4[0x698 - 0xb4];
    void (*mpMove_func_adr)(classEMNPC_EX *); // +0x698
    unsigned char _pad_69c[24];
    void (*mpQuit_func_adr)(classEMNPC_EX *); // +0x6b4
    unsigned char _pad_6b8[0x870 - 0x6b8];
    classEM_SHARING mSharing; // +0x870
    unsigned char _pad_874[0xa00 - 0x874];
    classEM_CONTROLLER *mpController_adr; // +0xa00
};

extern unsigned char DAT_00558540[];
extern unsigned char DAT_004bd6c0[];
extern unsigned short DAT_004be2e8;

extern "C" void *entry(classEM_SHARING_MAN *, classEM_SHARING *);
extern "C" unsigned int *malloc(classHEAP *, unsigned int, int);
extern "C" void controller_init(classEM_CONTROLLER *);
extern "C" void ctrl_env_set(classEM_CONTROLLER *, int, classWORK_CORE *);
extern "C" void code_init(classEM_CONTROLLER *, unsigned int);
extern "C" void init_pos_set(classEM_CONTROLLER *, float *, int, int);
extern "C" void Human_move_myself(classEMNPC_EX *);
extern "C" void Human_quit_myself(classEMNPC_EX *);

void Human_init_myself(classEMNPC_EX *pEm)
{
    entry((classEM_SHARING_MAN *)DAT_00558540, &pEm->mSharing);
    pEm->mpController_adr = (classEM_CONTROLLER *)malloc((classHEAP *)DAT_004bd6c0, 3024, 16);
    if (pEm->mpController_adr) {
        controller_init(pEm->mpController_adr);
        ctrl_env_set(pEm->mpController_adr, 1, (classWORK_CORE *)pEm);
        code_init(pEm->mpController_adr, pEm->mCtrl_type | (pEm->mGroup << 16 | pEm->mId << 8));
        init_pos_set(pEm->mpController_adr, pEm->mPos, pEm->mRot_y, DAT_004be2e8);
        pEm->mpController_adr->mpSharing = &pEm->mSharing;
        pEm->mpMove_func_adr = Human_move_myself;
        pEm->mpQuit_func_adr = Human_quit_myself;
    }
}

#endif
