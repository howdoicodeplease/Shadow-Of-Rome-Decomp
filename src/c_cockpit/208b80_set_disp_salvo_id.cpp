// Recovered from c_cockpit.cpp: set_disp_salvo_id at 0x208b80, 264 bytes.
// set_disp_salvo_id matched (group2)

#ifndef RECOVERED_SET_DISP_SALVO_ID_CPP
#define RECOVERED_SET_DISP_SALVO_ID_CPP

// classCOCKPIT::set_disp_salvo_id at 0x208b80 (c_cockpit.cpp).

class classCOCKPIT {
public:
    unsigned char _pad_0[0x4434];
    unsigned short mDisp_salvo_id;   // +0x4434
    unsigned short mSalvo_id;        // +0x4436
    int mSalvo_timer;                // +0x4438
    unsigned char _pad_443c[0x444c - 0x443c];
    int m444c;                       // +0x444c
    unsigned char _pad_4450[0x4470 - 0x4450];
    unsigned char m4470;             // +0x4470
    unsigned char m4471;             // +0x4471
    unsigned char _pad_4472[2];
    unsigned int mSalvo_bit[8];      // +0x4474
    short m4494;                     // +0x4494
    void set_disp_salvo_id(unsigned char id, unsigned char flag);
};

void classCOCKPIT::set_disp_salvo_id(unsigned char id, unsigned char flag)
{
    if (id != 0xff) {
        if (!((mSalvo_bit[id / 32] >> (id % 32)) & 1)) {
            mSalvo_id = id;
            mSalvo_timer = 300;
            m4470 = 0;
            if (m444c) {
                if (m444c < 100) {
                    m4470 = 20;
                } else if (m444c < 1000) {
                    m4470 = 10;
                } else {
                    m4470 = 0;
                }
            }
        }
        mSalvo_bit[id / 32] |= 1 << (id % 32);
        mDisp_salvo_id = id;
        m4494 = 0;
        if (flag & 0x80) {
            mDisp_salvo_id |= 0xf00;
        }
    } else {
        mDisp_salvo_id |= 0xf000;
    }
    if (id == 7) {
        m4471 = 0;
    }
}

#endif
