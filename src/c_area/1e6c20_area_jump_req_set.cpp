// Recovered from c_area.cpp: area_jump_req_set at 0x1e6c20, 312 bytes.
// group1 clean C

#ifndef RECOVERED_AREA_JUMP_REQ_SET_CPP
#define RECOVERED_AREA_JUMP_REQ_SET_CPP

// Recovered from c_area.cpp: classAREA::area_jump_req_set at 0x1e6c20, 312 bytes.
// Queues an area jump: refused while the player is missing, dead or in a
// no-jump state; exits to area 15 (or request 1) also lock the pad.

struct PL_WORK {
    unsigned char _pad_0[0x20];
    unsigned long mFlag;           // +0x20
    unsigned char _pad_28[0x382 - 0x28];
    short m382;                    // +0x382
    unsigned char _pad_384[0x4cd - 0x384];
    signed char m4cd;              // +0x4cd
};

class classWORK_MAN {
public:
    PL_WORK *get_pl_work_adr(int, float (*)[4]);
};

extern classWORK_MAN DAT_004e69e0;
extern unsigned int DAT_004ea168;
extern unsigned int DAT_004ea184;
extern unsigned int DAT_004ea188;

class classAREA {
public:
    unsigned char _pad_0[0x65];
    unsigned char mReq_id;         // +0x65
    unsigned char mDoor_no;        // +0x66
    unsigned char mScene_no;       // +0x67
    unsigned short mArea_no;       // +0x68
    int area_jump_req_set(unsigned char req_id, unsigned short area_no, unsigned char door_no, unsigned char scene_no);
};

int classAREA::area_jump_req_set(unsigned char req_id, unsigned short area_no, unsigned char door_no, unsigned char scene_no)
{
    PL_WORK *pPl = DAT_004e69e0.get_pl_work_adr(0, 0);
    if (pPl == 0 || pPl->m382 < 0) {
        return 0;
    }
    if (pPl->mFlag & 0x400000000) {
        return 0;
    }
    if (req_id == 1 || (req_id == 4 && area_no == 0xf)) {
        if (DAT_004ea168 & 0x4000000) {
            return 0;
        }
        DAT_004ea188 |= 0xff618000;
        DAT_004ea184 |= 0xff618000;
        pPl->m4cd = -1;
    }
    mReq_id = req_id;
    mArea_no = area_no;
    mDoor_no = door_no;
    mScene_no = scene_no;
    return 1;
}

#endif
