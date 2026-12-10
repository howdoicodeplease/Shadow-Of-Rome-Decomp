// Recovered from om3d.cpp: om3d_snd_manager at 0x3ac370, 432 bytes.
// group3 clean C

#ifndef RECOVERED_OM3D_SND_MANAGER_CPP
#define RECOVERED_OM3D_SND_MANAGER_CPP

// om3d_snd_manager at 0x3ac370 (om3d.cpp).

class classOM {
public:
    unsigned char _pad_0[0x18];
    unsigned char m18;              // +0x18
    unsigned char _pad_19[0x90 - 0x19];
    float mPos[4];                  // +0x90
};

extern signed char DAT_0055fce8[9];

void se_call(unsigned int no, unsigned int id, float *pos, unsigned int flag, signed char vol, unsigned char pan);
void Se_kill(unsigned int no, unsigned int id);

void om3d_snd_manager(classOM *pOm, unsigned char type)
{
    unsigned char i;
    unsigned char no;

    switch (type) {
    case 0:
        for (i = 0; i < 9; i++) {
            DAT_0055fce8[i] = -1;
        }
        break;
    case 1:
        no = pOm->m18 & 0xf;
        if (DAT_0055fce8[no] != -1) {
            se_call(no << 24 | 0x3d0b00, (unsigned int)pOm, pOm->mPos, 4, 0, 0);
        } else {
            se_call(no << 24 | 0x3d0b00, (unsigned int)pOm, pOm->mPos, 0, 0, 0);
            DAT_0055fce8[no] = no;
        }
        break;
    case 2:
        DAT_0055fce8[pOm->m18 & 0xf] = -1;
        break;
    case 3:
        no = pOm->m18 & 0xf;
        Se_kill(no << 24 | 0x3d0b00, (unsigned int)pOm);
        se_call(0xa3d0b00, (unsigned int)pOm, pOm->mPos, 0, 0, 0);
        DAT_0055fce8[no] = -1;
        break;
    }
}

#endif
