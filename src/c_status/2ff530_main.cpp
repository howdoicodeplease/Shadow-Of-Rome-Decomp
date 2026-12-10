#ifndef RECOVERED_C_STATUS_MAIN_CPP
#define RECOVERED_C_STATUS_MAIN_CPP

// Recovered from c_status.cpp: classSTATUS::main at 0x2ff530, 164 bytes.
// Nested state dispatch: sub-state 0 runs normal_mode (sub-rno1 0) or
// detail_mode (1); sub-state 1 returns -1.  Every path bumps mCount.

class classSTATUS {
public:
    unsigned char mSub_rno0;
    unsigned char mSub_rno1;
    unsigned char mSub_rno2;
    unsigned char mCount;

    void normal_mode();
    void detail_mode();
    int main();
};

int classSTATUS::main()
{
    int ret = 0;

    switch (mSub_rno0) {
    case 0:
        switch (mSub_rno1) {
        case 0:
            normal_mode();
            break;
        case 1:
            detail_mode();
            break;
        }
        break;
    case 1:
        ret = -1;
        break;
    }
    mCount++;
    return ret;
}

#endif
