// Recovered from c_saveload.cpp: boot_error_check at 0x344dd0, 440 bytes.
// exact; bool inline returning m0c[no] & bit gives sltu/xori

#ifndef RECOVERED_BOOT_ERROR_CHECK_CPP
#define RECOVERED_BOOT_ERROR_CHECK_CPP

class classSAVELOAD {
public:
    char pad0[2];
    unsigned char m02;
    unsigned char m03;
    unsigned char m04;
    char pad5[2];
    unsigned char m07;
    char pad8[2];
    unsigned char m0a;
    char padb;
    unsigned char m0c[2];
    char pade[6];
    unsigned short m14;
    int boot_error_check();
    bool card_flag_chk(unsigned short no, unsigned char bit) { return m0c[no] & bit; }
    void set_error(unsigned short code)
    {
        m04 = 0;
        m03 = 0;
        m02 = 0;
        m0a = 1;
        m14 = code;
    }
};

int classSAVELOAD::boot_error_check()
{
    unsigned short no;

    for (no = 0; no < 2; no++) {
        if (card_flag_chk(no, 4)) {
            m07 = no;
            set_error(4);
            return 1;
        }
        if (m0c[no] & 2) {
            m07 = no;
            set_error(2);
            return 1;
        }
    }
    for (no = 0; no < 2; no++) {
        if (card_flag_chk(no, 0x10)) {
            m07 = no;
            set_error(6);
            return 1;
        }
    }
    for (no = 0; no < 2; no++) {
        if (card_flag_chk(no, 8)) {
            m07 = no;
            set_error(5);
            return 1;
        }
    }
    for (no = 0; no < 2; no++) {
        if (card_flag_chk(no, 1)) {
            set_error(1);
            return 1;
        }
    }
    return 0;
}

#endif
