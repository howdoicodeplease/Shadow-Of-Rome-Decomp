// Recovered from c_result_task.cpp: clear_time_entry at 0x3da0d0, 692 bytes.

#ifndef RECOVERED_CLEAR_TIME_ENTRY_CPP
#define RECOVERED_CLEAR_TIME_ENTRY_CPP

class classMESSAGE {
public:
    short mess_print(unsigned short, unsigned char, short, short, unsigned int, unsigned int, unsigned char);
};

extern classMESSAGE DAT_004f0830;
extern unsigned char DAT_00551404;
extern unsigned char DAT_0055140f;

extern "C" short Num_print(int, short, short, unsigned int, unsigned int, unsigned char);

class classPAPER {
public:
    void clear_time_entry(short x, short y, unsigned int z, unsigned int frame);
};

void classPAPER::clear_time_entry(short x, short y, unsigned int z, unsigned int frame)
{
    unsigned int hour;
    unsigned int minute;
    unsigned int second;

    DAT_004f0830.mess_print(259, DAT_0055140f ? 4 : 1, x, y, (DAT_00551404 != 1 ? 0x99 : 0x88) | 0xc00, z, 64);
    hour = frame / 60 / 60 / 60;
    if (hour > 99) {
        hour = 99;
        minute = 59;
        second = 59;
    } else {
        minute = frame / 60 / 60 % 60;
        second = frame / 60 % 60;
    }
    Num_print(hour, x + 240, y, (DAT_00551404 != 1 ? 0x99 : 0x88) | 0x120c00, z, 64);
    DAT_004f0830.mess_print(653, DAT_0055140f ? 3 : 0, x + 260, y, (DAT_00551404 != 1 ? 0x99 : 0x88) | 0xc00, z, 64);
    Num_print(minute, x + 266, y, (DAT_00551404 != 1 ? 0x99 : 0x88) | 0x120c00, z, 64);
    DAT_004f0830.mess_print(653, DAT_0055140f ? 3 : 0, x + 286, y, (DAT_00551404 != 1 ? 0x99 : 0x88) | 0xc00, z, 64);
    Num_print(second, x + 292, y, (DAT_00551404 != 1 ? 0x99 : 0x88) | 0x120c00, z, 64);
}

#endif
