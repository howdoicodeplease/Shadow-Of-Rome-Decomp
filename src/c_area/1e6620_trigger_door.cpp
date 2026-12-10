// Recovered from c_area.cpp: trigger_door at 0x1e6620, 320 bytes.
// group1 clean C

#ifndef RECOVERED_TRIGGER_DOOR_CPP
#define RECOVERED_TRIGGER_DOOR_CPP

// Recovered from c_area.cpp: classAREA::trigger_door at 0x1e6620, 320 bytes.
// When the player stands in a door, queues the jump it leads to: an area
// below 0xf00, a scene jump below 0xff0, else a scene-local exit.

struct PL_WORK {
    unsigned char _pad_0[0x20];
    unsigned long mFlag;           // +0x20
    unsigned char _pad_28[0x382 - 0x28];
    short m382;                    // +0x382
};

class classWORK_MAN {
public:
    PL_WORK *get_pl_work_adr(int, float (*)[4]);
};

struct ACT_ATR_PARAM {
    unsigned char _pad_0[0xe];
    short mDoor;                   // +0x0e
};

class classACT_ATR {
public:
    ACT_ATR_PARAM *door_check();
};

extern classWORK_MAN DAT_004e69e0;
extern classACT_ATR DAT_004e8080;
extern unsigned int DAT_004ea168;

class classAREA {
public:
    int area_jump_req_set(unsigned char req_id, unsigned short area_no, unsigned char door_no, unsigned char scene_no);
    int trigger_door();
};

int classAREA::trigger_door()
{
    PL_WORK *pPl = DAT_004e69e0.get_pl_work_adr(0, 0);
    ACT_ATR_PARAM *pAtr;
    short door;
    int area;

    if (DAT_004ea168 & 0x4000000) {
        return 0;
    }
    if (pPl == 0 || pPl->m382 < 0) {
        return 0;
    }
    if (pPl->mFlag & 0x400000000) {
        return 0;
    }
    pAtr = DAT_004e8080.door_check();
    if (pAtr != 0) {
        door = pAtr->mDoor;
        area = door & 0xfff;
        if (area < 0xf00) {
            area_jump_req_set(1, area, (door >> 12) & 0xf, 0xff);
        } else if (area < 0xff0) {
            area_jump_req_set(4, 0xff, door, 0xff);
        } else if (area >= 0xff0) {
            area_jump_req_set(4, door & 0xf, (door >> 12) & 0xf, 0xff);
        }
        return 1;
    } else {
        return 0;
    }
}

#endif
