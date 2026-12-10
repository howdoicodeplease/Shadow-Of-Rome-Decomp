// Recovered from c_event.cpp: ev_mess_set at 0x2aa060, 256 bytes.
// group1 clean C

#ifndef RECOVERED_EV_MESS_SET_CPP
#define RECOVERED_EV_MESS_SET_CPP

// Recovered from c_event.cpp: classEVENT::ev_mess_set at 0x2aa060, 256 bytes.
// Event command: message <no> <time>. While recording (0x4000) it queues
// the message; otherwise, unless skipping, it shows it now.

class classMESSAGE {
public:
    void set(short, unsigned char, unsigned int);
};

extern classMESSAGE DAT_004f0830;
extern unsigned char DAT_00551407;

class classEVENT {
public:
    unsigned char mMess_num;        // +0x000
    unsigned char mMess_no[0x81];   // +0x001
    unsigned short mMess_start[0x80]; // +0x082
    unsigned short mMess_time[0x80];  // +0x182
    char pad282[0x284 - 0x282];
    unsigned int m284;              // +0x284
    char pad288[0x2a0 - 0x288];
    unsigned short mFrame;          // +0x2a0
    char pad2a2[0x2b0 - 0x2a2];
    unsigned char *mp2b0;           // +0x2b0
    char pad2b4[0x3c3 - 0x2b4];
    unsigned char mMess;            // +0x3c3
    unsigned short mMess_frame;     // +0x3c4
    unsigned short mMess_end;       // +0x3c6
    int ev_mess_set();
};

int classEVENT::ev_mess_set()
{
    unsigned char no;
    unsigned short time;

    mp2b0 = mp2b0 + 1;
    no = *mp2b0++;
    time = mp2b0[0] | (mp2b0[1] << 8);
    if (DAT_00551407 == 1) {
        if (m284 & 0x4000) {
            mMess_no[mMess_num] = no;
            mMess_start[mMess_num] = mMess_frame;
            mMess_time[mMess_num] = time;
            mMess_num++;
        } else if ((m284 & 0x802) == 0) {
            mMess = no;
            mMess_end = mFrame + time;
            DAT_004f0830.set(mMess, 0xff, 0x10);
        }
    }
    mp2b0 = mp2b0 + 2;
    return 1;
}

#endif
