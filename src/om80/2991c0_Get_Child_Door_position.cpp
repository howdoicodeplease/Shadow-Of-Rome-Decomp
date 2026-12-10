// Recovered from om80.cpp: Get_Child_Door_position at 0x2991c0, 220 bytes.
// door width offset rotated by y plus position; inline Vu0AddVector

#ifndef RECOVERED_GET_CHILD_DOOR_POSITION_CPP
#define RECOVERED_GET_CHILD_DOOR_POSITION_CPP

// Recovered from om80.cpp: Get_Child_Door_position at 0x2991c0, 220 bytes.
// Returns the sound position of the child door: half the door width along
// the door's own x axis, rotated by its y direction, plus its position.

#include "include/vu0.h"

struct OM80_FREE {
    unsigned char _pad_0[0x14];
    unsigned int flag; // +0x14
};

class classOM {
public:
    unsigned char _pad_0[2];
    unsigned char mId;          // +0x2
    unsigned char _pad_3[0xb2 - 3];
    short mDir_y;               // +0xb2
    unsigned char _pad_b4[0x390 - 0xb4];
    sceVu0FVECTOR mPos;         // +0x390
    unsigned char _pad_3a0[0x780 - 0x3a0];
    OM80_FREE mFree;            // +0x780
};

struct OM80_DOOR_DATA {
    float width;
    unsigned char _pad_4[0x7c];
};

extern int DAT_00459e70[];
extern OM80_DOOR_DATA DAT_0045a370[];
extern "C" void RotVectorY(float *, float *, short);

unsigned char Get_Child_Door_position(classOM * pOm, float (*snd_pos)[4])
{
    OM80_FREE * pOf = &pOm->mFree;
    sceVu0FVECTOR pos;
    sceVu0FVECTOR tmp_pos;

    if (!pOf) {
        return 0;
    }
    if (!(pOf->flag & 0x400)) {
        return 0;
    }
    pos[0] = DAT_0045a370[DAT_00459e70[pOm->mId]].width * 2.0f;
    pos[2] = 0.0f;
    pos[1] = 0.0f;
    pos[3] = 0.0f;
    RotVectorY(pos, pos, pOm->mDir_y);
    Vu0AddVector(tmp_pos, pOm->mPos, pos);
    sceVu0CopyVector(*snd_pos, tmp_pos);
    return 1;
}

#endif
