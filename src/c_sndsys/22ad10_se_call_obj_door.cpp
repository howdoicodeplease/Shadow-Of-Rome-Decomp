// Recovered from c_sndsys.cpp: se_call_obj_door at 0x22ad10, 340 bytes.

// Recovered from se_call.cpp: se_call_obj_door at 0x22ad10, 340 bytes.
// Plays a door sound for object dis_id. Door object ids 128..179 map to a
// sound bank entry through door_id_tbl (id 4 is treated as door 137). The
// sound sits midway between the door and its child door when it has one.

#ifndef RECOVERED_SE_CALL_OBJ_DOOR_CPP
#define RECOVERED_SE_CALL_OBJ_DOOR_CPP

#include "include/vu0.h"

class classOM {
public:
    unsigned char mBe_flag;         // +0x0
    unsigned char mGroup;           // +0x1
    unsigned char mId;              // +0x2
    unsigned char _pad_3[0x8d];
    sceVu0FVECTOR mPos;             // +0x90
};

unsigned char Get_Child_Door_position(classOM *pOm, float (*snd_pos)[4]);
void se_call(unsigned int G_I_T_R, unsigned int dis_id, float *Fv, unsigned int flg, signed char Par0, unsigned char Par1);

void se_call_obj_door(unsigned char se_type, unsigned int dis_id)
{
    unsigned long G_I_T_R;
    unsigned char dummy_id;
    sceVu0FVECTOR snd_pos;
    unsigned char ret;
    unsigned char door_id_tbl[52] = {
        128, 129, 128, 128, 132, 133, 128, 128, 136, 137, 137, 137, 128,
        141, 141, 141, 141, 133, 146, 141, 128, 141, 129, 141, 152, 141,
        141, 133, 128, 157, 158, 137, 128, 141, 133, 163, 164, 141, 141,
        141, 141, 128, 133, 141, 128, 173, 174, 175, 176, 152, 152, 152,
    };

    dummy_id = ((classOM *)dis_id)->mId;
    if (dummy_id == 4) {
        dummy_id = 137;
    }
    if (dummy_id < 128 || dummy_id > 179) {
        return;
    }
    dummy_id -= 128;
    G_I_T_R = (int)((se_type << 24) | (door_id_tbl[dummy_id] << 16) | 0xb00);
    ret = Get_Child_Door_position((classOM *)dis_id, &snd_pos);
    if (ret == 0) {
        sceVu0CopyVector(snd_pos, ((classOM *)dis_id)->mPos);
    } else {
        snd_pos[0] = (snd_pos[0] + ((classOM *)dis_id)->mPos[0]) / 2.0f;
        snd_pos[1] = (snd_pos[1] + ((classOM *)dis_id)->mPos[1]) / 2.0f;
        snd_pos[2] = (snd_pos[2] + ((classOM *)dis_id)->mPos[2]) / 2.0f;
        snd_pos[3] = 1.0f;
    }
    se_call(G_I_T_R, dis_id, snd_pos, 0, 0, 0);
}

#endif
