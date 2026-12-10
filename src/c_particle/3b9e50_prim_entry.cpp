#ifndef RECOVERED_C_PARTICLE_PRIM_ENTRY_CPP
#define RECOVERED_C_PARTICLE_PRIM_ENTRY_CPP

// Recovered from c_particle.cpp: classPARTICLE::prim_entry at 0x3b9e50,
// 140 bytes.  Ignores headers with num (+0xc) == 0.  Otherwise it clears the
// two link words, appends the header to the this+4 head / this+8 tail list,
// sets dspl_lv (+9) = 12, calls 0x3ba1b0(this, pHeader, 1), sets bit 7 of the
// type byte (+8), and stores `depth` at pHeader+0x38.

class PARTICLE_HEADER {
public:
    void *pNext1;
    void *pNext2;
    unsigned char type;
    unsigned char dspl_lv;
    unsigned short alpha;
    unsigned int num;
    char pad0[0x38 - 0x10];
    unsigned int m38;
    char pad1[0x40 - 0x3c];
};

class classPARTICLE {
public:
    char pad0[4];
    PARTICLE_HEADER *m4;
    PARTICLE_HEADER *m8;

    void prim_entry(PARTICLE_HEADER *pHeader, unsigned int depth);
};

extern "C" void ext_003ba1b0(classPARTICLE *, PARTICLE_HEADER *, int);

void classPARTICLE::prim_entry(PARTICLE_HEADER *pHeader, unsigned int depth)
{
    if (pHeader->num == 0)
        return;
    pHeader->pNext1 = 0;
    pHeader->pNext2 = 0;
    if (m4 != 0) {
        *(PARTICLE_HEADER **)m8 = pHeader;
        m8 = pHeader;
    } else {
        m4 = pHeader;
        m8 = pHeader;
    }
    pHeader->dspl_lv = 12;
    ext_003ba1b0(this, pHeader, 1);
    pHeader->type |= 0x80;
    pHeader->m38 = depth;
}

#endif
