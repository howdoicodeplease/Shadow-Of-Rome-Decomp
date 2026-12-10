// Recovered from c_event.cpp: ev_work_pull_sp_id at 0x2aa690, 272 bytes.
// sibling of ev_work_pull_id

// Recovered from c_event.cpp: classEVENT::ev_work_pull_sp_id at 0x2aa690, 272 bytes.

#ifndef RECOVERED_EV_WORK_PULL_SP_ID_CPP
#define RECOVERED_EV_WORK_PULL_SP_ID_CPP

struct WORK {
    char pad0[8];
    unsigned char m8;
    unsigned char m9;
    char pad1[0x18 - 0xa];
    unsigned char m18;
};

class classWORK_MAN {
public:
    WORK* malloc(unsigned int, unsigned int, unsigned int, unsigned int);
};

extern classWORK_MAN DAT_004e69e0;

class classEVENT {
public:
    int ev_work_pull_id();
    int ev_work_pull_sp_id();
    char pad0[0x284];
    unsigned int m284;
    char pad1[0x2b0 - 0x288];
    unsigned char *mp2b0;
    char pad2[0x2b8 - 0x2b4];
    WORK *mpCurrent_work;
    char pad3[0x2be - 0x2bc];
    unsigned char m2be;
    char pad4[0x2c0 - 0x2bf];
    WORK *mpWork[64];
};

int classEVENT::ev_work_pull_sp_id()
{
    unsigned char id;
    unsigned char a;
    unsigned char b;
    WORK *w;
    mp2b0++;
    id = *mp2b0++;
    a = *mp2b0++;
    b = *mp2b0++;
    mp2b0++;
    mpCurrent_work = 0;
    if ((m284 & 0x802) == 0 && mpWork[id] != (WORK*)-1) {
        m2be++;
        w = DAT_004e69e0.malloc(3, 0, 0, 0);
        mpWork[id] = w;
        mpCurrent_work = w;
        mpCurrent_work->m18 = 0;
        mpCurrent_work->m18 = 0x81;
        w->m8 = a;
        w->m9 = b;
    }
    if (mpCurrent_work != 0) {
        mpCurrent_work->m18 = 0x81;
    }
    return 1;
}

#endif
