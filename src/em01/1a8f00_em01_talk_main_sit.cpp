#ifndef RECOVERED_EM01_TALK_MAIN_SIT_CPP
#define RECOVERED_EM01_TALK_MAIN_SIT_CPP

// Recovered from em01.cpp: em01_talk_main_sit at 0x1a8f00, 152 bytes.
// State 0 queues Message.set(mMsg_no, list_no, 0) with list_no 4 normally and
// 1 when Configdata.mMess_type is zero, then falls through into state 1.
// State 1, when the global message counter at 0x4f5742 is zero, clears the
// neck-adj flag and returns to state 3.  The default case skips state 1.
//
// The list_no ternary must be written `Configdata.mMess_type ? 4 : 1`: the
// ==0 form makes MWCC emit movn a2 instead of retail's movz v0,a2,v1.

class classMESSAGE {
public:
    int set(short mess_id, unsigned char list_no, unsigned int flag);
};

class classCONFIGDATA {
public:
    char pad0[0xf];
    unsigned char mMess_type;
};

class classEMNPC_EX {
public:
    char pad0[0x16];
    unsigned char mRno2;
    unsigned char mRno3;
    char pad1[0x750 - 0x18];
    short mNeck_adj_flag;
    char pad2[0x758 - 0x752];
    short mMsg_no;
};

extern classCONFIGDATA Configdata;
extern short DAT_004f5742;
extern classMESSAGE Message;

void em01_talk_main_sit(classEMNPC_EX *pEm)
{
    switch (pEm->mRno3) {
    case 0:
        Message.set(pEm->mMsg_no,
                    Configdata.mMess_type ? 4 : 1, 0);
        pEm->mRno3++;
    case 1:
        if (DAT_004f5742 == 0) {
            pEm->mNeck_adj_flag = 0;
            pEm->mRno2 = 3;
            pEm->mRno3 = 0;
        }
        break;
    default:
        break;
    }
}

#endif
