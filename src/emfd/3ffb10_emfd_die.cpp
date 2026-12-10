// Recovered from emfd.cpp: emfd_die at 0x3ffb10, 200 bytes.
// emfd_die: kill counter clamp, single-case switch on mRno2

#ifndef RECOVERED_EMFD_DIE_CPP
#define RECOVERED_EMFD_DIE_CPP

class classEMNPC_CORE {
public:
    char pad0[22];
    unsigned char mRno2;
    char pad17[0x30 - 23];
    unsigned long mFlag;
    char pad38[0x94 - 0x38];
    float m94;
    char pad98[0x4cd - 0x98];
    signed char m4cd;
    void dead_start(void);
};

class classEMNPC_EX : public classEMNPC_CORE {
};

class classENEMY_MAN {
public:
    void kill_set(classEMNPC_CORE *);
};

extern classENEMY_MAN DAT_004e7ce0;
extern unsigned int DAT_004ea16c;
extern int DAT_004be32c;

void emfd_die(classEMNPC_EX *pEm)
{
    pEm->mFlag |= 0x400000000UL;
    switch (pEm->mRno2) {
    case 0:
        if (pEm->m94 < 100.0f && !(DAT_004ea16c & 4)) {
            DAT_004be32c++;
            if (DAT_004be32c > 999)
                DAT_004be32c = 999;
        }
        pEm->m4cd = -1;
        DAT_004e7ce0.kill_set(pEm);
        pEm->dead_start();
        break;
    }
}

#endif
