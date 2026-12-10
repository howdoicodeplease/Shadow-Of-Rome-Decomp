// Recovered from c_message.cpp: Num_print at 0x213190, 608 bytes.
// group3 clean C

#ifndef RECOVERED_NUM_PRINT_CPP
#define RECOVERED_NUM_PRINT_CPP

// Num_print at 0x213190 (c_message.cpp).

class classMESSAGE {
public:
    unsigned char _pad_0[0x4f74];
    short mPrint_num;               // +0x4f74
    short mess_print(unsigned short mess_no, unsigned char list_no, short pos_x, short pos_y, unsigned int flag, unsigned int pos_z, unsigned char alpha);
};

extern classMESSAGE DAT_004f0830;
extern unsigned char DAT_0055140f;
// static char num_str_d[11] = "0123456789";
extern char DAT_004415e0[11];

short Num_print(int num, short pos_x, short pos_y, unsigned int flag, unsigned int pos_z, unsigned char alpha)
{
    char num_str[32];
    int num_tmp;
    int cnt;
    double step;
    char * p;
    unsigned int f;

    cnt = 0;
    num_tmp = num;
    if (num_tmp < 0) {
        num_tmp *= -1;
    }
    for (;;) {
        num_str[cnt++] = DAT_004415e0[num_tmp % 10];
        if (num_tmp < 10) {
            break;
        }
        num_tmp /= 10;
    }
    if (flag & 0x100000) {
        for (; cnt < ((flag >> 16) & 0xf); cnt++) {
            num_str[cnt] = DAT_004415e0[0];
        }
    }
    if (num < 0) {
        num_str[cnt++] = '?';
    }
    if (flag & 0x200000) {
        pos_x = pos_x - cnt * (flag & 0xf) * 1.2;
    }
    p = &num_str[cnt];
    *p = 0;
    f = flag & 0xffff;
    step = (flag & 0xf) * 1.2;
    do {
        p--;
        cnt--;
        DAT_004f0830.mess_print((int)(*p - '0') + 640, DAT_0055140f ? 3 : 0, pos_x, pos_y, f, pos_z, alpha);
        pos_x = pos_x + step;
    } while (cnt > 0);
    return DAT_004f0830.mPrint_num;
}

#endif
