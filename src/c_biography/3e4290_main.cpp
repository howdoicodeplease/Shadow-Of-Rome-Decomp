#ifndef RECOVERED_C_BIOGRAPHY_MAIN_CPP
#define RECOVERED_C_BIOGRAPHY_MAIN_CPP

// Recovered from c_biography.cpp: classBIOGRAPHY::main at 0x3e4290, 164 B.
// Nested state dispatch: sub-state 0 runs menu_mode (0xfad 0) or profile_mode
// (0xfad 1); sub-state 1 returns -1.  Every path increments the 32-bit mCount.

class classBIOGRAPHY {
public:
    char pad0[0xfac];
    unsigned char mSub_rno0;
    unsigned char mSub_rno1;
    char pad1[0xfb0 - 0xfae];
    unsigned int mCount;

    void menu_mode();
    void profile_mode();
    int main();
};

int classBIOGRAPHY::main()
{
    int ret = 0;

    switch (mSub_rno0) {
    case 0:
        switch (mSub_rno1) {
        case 0:
            menu_mode();
            break;
        case 1:
            profile_mode();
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
