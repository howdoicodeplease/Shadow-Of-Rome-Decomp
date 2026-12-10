// Recovered from c_salvo_list.cpp: complete_check at 0x3ec190, 192 bytes.
// inline_miner clean C

#ifndef RECOVERED_COMPLETE_CHECK_CPP
#define RECOVERED_COMPLETE_CHECK_CPP

// classSALVO_LIST::complete_check (0x3ec190)

struct SALNUM {
    unsigned short num : 15;
    unsigned short flg : 1;
};
class SAVEDATA_VIEW {
public:
    unsigned char _pad_0[1040];
    SALNUM mSalvo_num[256];
};
class classCONFIGDATA {
public:
    unsigned char _pad_0[1620];
    unsigned int mSalvo_flg[8];
    unsigned int mSalvo_new[8];
};
class classSALVO_LIST {
public:
    int complete_check(unsigned char mode);
};
extern classCONFIGDATA Configdata;
extern unsigned short DAT_00493b00[];
extern int DAT_00551c00 __attribute__((section(".data")));
#define Savedata ((SAVEDATA_VIEW *)&DAT_00551c00)
#define FLAG_CHK(a, n) ((a)[(n) >> 5] & (1 << ((n) & 0x1f)))

int classSALVO_LIST::complete_check(unsigned char mode)
{
    int i;
    int flg;

    flg = 1;
    if (!mode) {
        for (i = 0; i < 192; i++) {
            if (!Savedata->mSalvo_num[(unsigned char)DAT_00493b00[i]].flg) {
                flg = 0;
                break;
            }
        }
    } else {
        for (i = 0; i < 192; i++) {
            if (!FLAG_CHK(Configdata.mSalvo_new, (unsigned char)DAT_00493b00[i])) {
                flg = 0;
                break;
            }
        }
    }
    return flg;
}

#endif
