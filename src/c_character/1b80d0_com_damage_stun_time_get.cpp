// Recovered from c_character.cpp: com_damage_stun_time_get at 0x1b80d0, 312 bytes.
// group3 clean C

#ifndef RECOVERED_COM_DAMAGE_STUN_TIME_GET_CPP
#define RECOVERED_COM_DAMAGE_STUN_TIME_GET_CPP

struct EM_PARAM {
    unsigned char _pad_0[0x28];
    short mStun_time;              // +0x28
    short mWakeup_time;            // +0x2a
};

class classCHARACTER {
public:
    unsigned char m0;
    unsigned char mGroup;          // +0x1
    unsigned char mId;             // +0x2
    int com_damage_stun_time_get(int mode);
};

extern EM_PARAM *DAT_00441a10[];
extern EM_PARAM *DAT_0043b970[];
extern unsigned char DAT_004be304;
extern unsigned char DAT_004b1abc[] __attribute__((section(".sdata")));

int classCHARACTER::com_damage_stun_time_get(int mode)
{
    int time_normal;
    int time_wakeup;

    switch (mGroup) {
    case 0:
        time_normal = 150;
        time_wakeup = time_normal;
        break;
    case 1:
        time_normal = DAT_00441a10[mId]->mStun_time * DAT_004b1abc[DAT_004be304] / 100;
        time_wakeup = DAT_00441a10[mId]->mWakeup_time * DAT_004b1abc[DAT_004be304] / 100;
        break;
    case 2:
        time_normal = DAT_0043b970[mId]->mStun_time * DAT_004b1abc[DAT_004be304] / 100;
        time_wakeup = DAT_0043b970[mId]->mWakeup_time * DAT_004b1abc[DAT_004be304] / 100;
        break;
    default:
        return 0;
    }
    return mode ? time_wakeup : time_normal;
}

#endif
