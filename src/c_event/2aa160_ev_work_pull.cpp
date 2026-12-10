// Recovered from c_event.cpp: ev_work_pull at 0x2aa160, 552 bytes.
// small clean C

// classEVENT::ev_work_pull at 0x2aa160, 552 bytes. Recovered from c_event.cpp.
// Event command: allocate a work object (group, id, type, kind) into event
// slot idx and make it the current object. Mode 1 also attaches it to the
// object in another slot, mode 0 resets its display state, mode 2 only
// records the kind. When the slot is unused (-1) or the event is skipping,
// a mode-1 command's three extra bytes are stepped over.

#ifndef RECOVERED_EV_WORK_PULL_CPP
#define RECOVERED_EV_WORK_PULL_CPP

class classOBJ_MODEL {
public:
    unsigned char _pad_0[3];
    unsigned char m3;               // +0x3
    unsigned char m4;               // +0x4
    unsigned char _pad_5;
    unsigned short m6;              // +0x6
    unsigned char _pad_8[0x18 - 0x8];
    unsigned char m18;              // +0x18
    unsigned char m19;              // +0x19
    unsigned char _pad_1a[0x384 - 0x1a];
    classOBJ_MODEL *mpParent;       // +0x384
    unsigned char _pad_388[0x6a7 - 0x388];
    unsigned char m6a7;             // +0x6a7
};

class classWORK_MAN {
public:
    void *malloc(unsigned int, unsigned int, unsigned int, unsigned int);
};

extern classWORK_MAN DAT_004e69e0;

class classEVENT {
public:
    char pad0[0x284];
    unsigned int m284;              // +0x284
    char pad288[0x28e - 0x288];
    unsigned char m28e;             // +0x28e
    char pad28f[0x2b0 - 0x28f];
    unsigned char *mp2b0;           // +0x2b0
    char pad2b4[0x2b8 - 0x2b4];
    classOBJ_MODEL *mp2b8;          // +0x2b8
    char pad2bc[0x2be - 0x2bc];
    unsigned char m2be;             // +0x2be
    char pad2bf;
    classOBJ_MODEL *m2c0[48];       // +0x2c0
    int ev_work_pull(void);
};

int classEVENT::ev_work_pull(void)
{
    classOBJ_MODEL *pObj;
    unsigned char mode;
    unsigned char idx;
    unsigned char group;
    unsigned char id;
    unsigned char type;
    unsigned char kind;

    mp2b0++;
    mode = *mp2b0++;
    idx = *mp2b0++;
    group = *mp2b0++;
    id = *mp2b0++;
    type = *mp2b0++;
    kind = *mp2b0++;
    mp2b8 = 0;
    if (m2c0[idx] != (classOBJ_MODEL *)-1 && !(m284 & 0x802)) {
        m2be++;
        pObj = (classOBJ_MODEL *)DAT_004e69e0.malloc(group, id, type, kind);
        switch (mode) {
        case 1:
            m2c0[idx] = pObj;
            mp2b8 = pObj;
            mp2b8->m18 = 0;
            pObj->mpParent = m2c0[*mp2b0++];
            pObj->m18 = *mp2b0++;
            pObj->m19 = *mp2b0++;
            break;
        case 0:
            m2c0[idx] = pObj;
            mp2b8 = pObj;
            mp2b8->m18 = 0;
            pObj->m3 = 255;
            if (m28e < 2)
                pObj->m6 &= ~2;
            pObj->m18 = 0;
            pObj->m19 = 0;
            pObj->m6a7 = 0;
            break;
        case 2:
            mp2b8 = pObj;
            mp2b8->m18 = 0;
            pObj->m4 = kind;
            break;
        default:
            m2c0[idx] = pObj;
            mp2b8 = pObj;
            mp2b8->m18 = 0;
            break;
        }
    } else {
        switch (group) {
        case 1:
            mp2b0 += 3;
            break;
        }
    }
    return 1;
}

#endif
