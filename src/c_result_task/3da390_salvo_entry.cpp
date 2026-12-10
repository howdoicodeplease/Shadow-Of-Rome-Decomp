// Recovered from c_result_task.cpp: salvo_entry at 0x3da390, 2512 bytes.
// fable2 clean C

// Recovered from c_result_task.cpp: salvo_entry at 0x3da390, 2512 bytes.

#ifndef RECOVERED_SALVO_ENTRY_CPP
#define RECOVERED_SALVO_ENTRY_CPP

class classMESSAGE {
public:
    short mess_print(unsigned short, unsigned char, short, short, unsigned int, unsigned int, unsigned char);
};

class classPAPER {
public:
    int mPos_x;                 // +0x00
    int mPos_y;                 // +0x04
    unsigned char _pad_8[0x18 - 8];
    int mOfs_x;                 // +0x18
    int mOfs_y;                 // +0x1c
    unsigned char _pad_20[0x2a - 0x20];
    unsigned short mTop;        // +0x2a
    unsigned char _pad_2c[4];
    unsigned char mPage;        // +0x30

    void clear_time_entry(short x, short y, unsigned int z, unsigned int frame);
    void salvo_entry(unsigned int z, unsigned int page_num, unsigned int hiscore);
};

extern classMESSAGE DAT_004f0830;
extern unsigned char DAT_00551404;
extern unsigned char DAT_0055140f;
extern unsigned char DAT_004be2fe;
extern int DAT_004be31c;
extern unsigned int DAT_004be324;
extern unsigned int DAT_004be328;
extern int DAT_004be32c;
extern int DAT_004be330;
extern unsigned int DAT_004be334;
extern unsigned int DAT_004c8a54;
extern int DAT_004ff598;
extern unsigned char DAT_0055fd00[];

extern "C" short Num_print(int, short, short, unsigned int, unsigned int, unsigned char);

#define PX ((mPos_x + mOfs_x) >> 16)
#define PY ((mPos_y + mOfs_y) >> 16)
#define COL(a, b) (DAT_00551404 != 1 ? (a) : (b))

void classPAPER::salvo_entry(unsigned int z, unsigned int page_num, unsigned int hiscore)
{
    int id;
    int num;
    unsigned int cnt;
    short x;
    short y;

    x = PX + 140;
    y = PY - 108;
    if (mPage < 9) {
        DAT_004f0830.mess_print(652, DAT_0055140f ? 3 : 0, x, y, COL(119, 102) | 0xc00, z, 64);
        x += 8;
    }
    Num_print(mPage + 1, x, y, COL(119, 102) | 0xc00, z, 64);
    x = PX + 156;
    DAT_004f0830.mess_print(654, DAT_0055140f ? 3 : 0, x, y, COL(119, 102) | 0xc00, z, 64);
    Num_print(page_num, x + 8, y, COL(119, 102) | 0xc00, z, 64);

    switch (DAT_004be2fe) {
    case 34:
        x = PX - 148;
        y = PY - 23;
        DAT_004f0830.mess_print(263, DAT_0055140f ? 4 : 1, x, y, COL(153, 136) | 0xc00, z, 64);
        Num_print(DAT_004be31c, x + 320, y, COL(136, 119) | 0x220c00, z, 64);
        break;
    case 35:
        clear_time_entry(PX - 148, PY - 23, z, DAT_004be328);
        break;
    case 36:
        x = PX - 148;
        y = PY - 23;
        DAT_004f0830.mess_print(266, DAT_0055140f ? 4 : 1, x, y, COL(152, 135) | 0xc00, z, 64);
        Num_print(DAT_004be32c, x + 320, y, COL(136, 119) | 0x220c00, z, 64);
        break;
    case 37:
        clear_time_entry(PX - 148, PY - 23, z, DAT_004be324);
        break;
    case 38:
        clear_time_entry(PX - 148, PY - 95, z, DAT_004be334);
        x = PX - 180;
        y = PY - 23;
        DAT_004f0830.mess_print(267, DAT_0055140f ? 4 : 1, x, y, COL(153, 136) | 0xc00, z, 64);
        Num_print(DAT_004be330, x + 320, y, COL(136, 119) | 0x220c00, z, 64);
        DAT_004f0830.mess_print(654, DAT_0055140f ? 3 : 0, x + 320, y, COL(153, 136) | 0xc00, z, 64);
        Num_print(80, x + 346, y, COL(136, 119) | 0x220c00, z, 64);
        break;
    default:
        if (mPage == 0) {
            clear_time_entry(PX - 180, PY - 95, z, DAT_004c8a54);
        }
        cnt = 0;
        for (id = mTop; id < 256; id++) {
            num = DAT_0055fd00[id + 0x730];
            if (num) {
                x = PX - 180;
                y = PY - 47 + cnt * 24;
                DAT_004f0830.mess_print(id, DAT_0055140f ? 4 : 1, x, y, COL(153, 136) | 0xc00, z, 64);
                Num_print(num, x + 352, y, COL(136, 119) | 0x220c00, z, 64);
                cnt++;
                if (cnt >= 6) {
                    break;
                }
            }
        }
        if (cnt < 6 && id >= 256) {
            x = PX - 180;
            y = PY - 47 + cnt * 24;
            DAT_004f0830.mess_print(261, DAT_0055140f ? 4 : 1, x, y, COL(153, 136) | 0xc00, z, 64);
            Num_print(DAT_004ff598, x + 352, y, COL(136, 119) | 0x220c00, z, 64);
        }
        break;
    }

    if (hiscore) {
        x = PX;
        y = PY + 73;
        DAT_004f0830.mess_print(268, DAT_0055140f ? 4 : 1, x, y, COL(153, 136) | 0x2000c00, z, 64);
    }
}

#endif
