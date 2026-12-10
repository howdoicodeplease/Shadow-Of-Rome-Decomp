#ifndef RECOVERED_C_LIGHT_CREATE_CPP
#define RECOVERED_C_LIGHT_CREATE_CPP

// Recovered from c_light.cpp: classLIGHT::create at 0x226a00, 196 bytes.
// Scans the 32 LIGHT_WORK records (96 bytes each) for one whose 3-bit id
// field is zero, memsets it, sets `id` from the LIGHT_ID argument, stores
// `pri << 24` at +4, appends the record to mList.pLight at the old count and
// returns it (null if no free record).
//
// The byte at +0 is a 3/5-bit bitfield pair, not a plain byte: DWARF lists
// both `id` and `group` at offset 0.  Declaring `unsigned char id : 3;
// unsigned char group : 5;` makes both the free test (`p->id != 0` -> lbu +
// andi 7) and the assignment (`p->id = id` -> lbu/li -8/andi 7/and/or/sb)
// reproduce retail exactly.  Writing the assignment as a manual
// `(p->group & ~7) | (id & 7)` leaves a four-word register permutation in the
// store; reading `group` in the guard instead of `id` adds the dsll32/dsrl32
// extraction of the high five bits.

enum LIGHT_ID {
    LIGHT_ID_DUMMY = 0
};

struct LIGHT_HDR {
    unsigned char id : 3;
    unsigned char group : 5;
    unsigned char attr;
    unsigned char color_no;
    unsigned char shadow_no;
    unsigned int pri;
    unsigned int color;
    float intensity;
};

struct LIGHT_WORK : LIGHT_HDR {
    unsigned char work[80];
};

struct LIGHT_LIST {
    unsigned int num;
    LIGHT_HDR *pLight[32];
};

class classLIGHT {
public:
    LIGHT_WORK mWork[32];
    LIGHT_LIST mList;

    LIGHT_HDR *create(LIGHT_ID id, unsigned char pri);
};

extern "C" void *memset(void *, int, unsigned int);

LIGHT_HDR *classLIGHT::create(LIGHT_ID id, unsigned char pri)
{
    unsigned int i;
    for (i = 0; i < 32; i++) {
        LIGHT_WORK *p = &mWork[i];
        if (p->id != 0)
            continue;
        memset(p, 0, 96);
        p->id = id;
        p->pri = pri << 24;
        mList.pLight[mList.num++] = p;
        return p;
    }
    return 0;
}

#endif
