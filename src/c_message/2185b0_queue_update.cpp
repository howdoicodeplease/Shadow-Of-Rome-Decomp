// Recovered from c_message.cpp: queue_update at 0x2185b0, 432 bytes.
// queue_update

#ifndef RECOVERED_QUEUE_UPDATE_CPP
#define RECOVERED_QUEUE_UPDATE_CPP

// classMESSAGE::queue_update at 0x2185b0 (c_message.cpp).

struct MESS_QUEUE {
    short mMess_id;                 // +0x0
    unsigned char mList_no;         // +0x2
    unsigned char mFlag;            // +0x3
    unsigned int _pad_4;
};

class classMESSAGE {
public:
    unsigned char _pad_0[0x3fd8];
    MESS_QUEUE mQueue[16];          // +0x3fd8
    unsigned char _pad_4058[0x4c58 - 0x4058];
    MESS_QUEUE mNow;                // +0x4c58
    unsigned char _pad_4c60[0x4e6c - 0x4c60];
    MESS_QUEUE * mpQueue_out;       // +0x4e6c
    unsigned char _pad_4e70[0x4efd - 0x4e70];
    unsigned char m4efd;            // +0x4efd
    unsigned char m4efe;            // +0x4efe
    unsigned char _pad_4eff[3];
    unsigned char mFlag;            // +0x4f02
    unsigned char _pad_4f03[0x4f12 - 0x4f03];
    short mQueue_num;               // +0x4f12
    int queue_update(short mess_id, unsigned char list_no);
};

extern unsigned int DAT_004ea16c;
extern unsigned int DAT_004ea170;
extern unsigned int DAT_004ea184;
extern unsigned int DAT_004ea188;
extern unsigned int DAT_004ea18c;
extern unsigned int DAT_004ea190;
extern unsigned int DAT_004ea194;

extern "C" void mess_stream_stop(void);
extern "C" void FUN_00125ba0(void *, void *, unsigned int);

int classMESSAGE::queue_update(short mess_id, unsigned char list_no)
{
    int ret;

    if (!mQueue_num) {
        return -1;
    }
    if (DAT_004ea170 & 0x100000) {
        return -1;
    }
    if (mess_id >= 0) {
        if (list_no < 10 && mpQueue_out->mList_no != list_no) {
            return -1;
        }
        if (mess_id != mpQueue_out->mMess_id) {
            return -1;
        }
    }
    mFlag |= 0x20;
    if (!(mpQueue_out->mFlag & 0x10)) {
        mess_stream_stop();
    }
    FUN_00125ba0(&mNow, mpQueue_out, 8);
    if (mQueue_num > 0) {
        mQueue_num--;
        mpQueue_out->mFlag = 0;
        mpQueue_out++;
        if (mpQueue_out >= &mQueue[16]) {
            mpQueue_out -= 16;
        }
    }
    ret = mQueue_num;
    if (ret > 0) {
        m4efd = 0;
        m4efe = 0;
    } else {
        DAT_004ea16c &= ~0x80000;
        DAT_004ea190 &= 0x167fff;
        DAT_004ea184 = DAT_004ea194 | (DAT_004ea190 | (DAT_004ea188 | DAT_004ea18c));
        mFlag &= ~1;
        m4efd = 0;
        m4efe = 0;
    }
    return ret;
}

#endif
