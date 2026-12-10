// Recovered from c_particle.cpp: packet_malloc at 0x3b9f80, 216 bytes.
// small thread clean C

#ifndef RECOVERED_PACKET_MALLOC_CPP
#define RECOVERED_PACKET_MALLOC_CPP

// classPARTICLE::packet_malloc  0x3b9f80  (216 bytes)  from c_particle.cpp
// Sizes a particle packet (header, vertices, index and uv areas, plus the
// rgba area for types 2 and 3), allocates it and lays it out.

enum PARTICLE_TYPE { PARTICLE_TYPE_0, PARTICLE_TYPE_1, PARTICLE_TYPE_2, PARTICLE_TYPE_3 };

struct PARTICLE_HEADER;
class classSYSTEM;

class classPARTICLE {
public:
    PARTICLE_HEADER *replace_malloc(void *pMemory, PARTICLE_TYPE type, unsigned int num);
    PARTICLE_HEADER *packet_malloc(PARTICLE_TYPE type, unsigned int num);
};

extern unsigned char DAT_004ea140[];

extern "C" void *FUN_001e8f00(classSYSTEM *, unsigned int);

PARTICLE_HEADER *classPARTICLE::packet_malloc(PARTICLE_TYPE type, unsigned int num)
{
    unsigned int size;
    void *pMemory;

    size = 0x40;
    size += num * 16;
    size += (num + 15) & ~15;
    size += ((num * 4 + 15) & ~15) * 4;
    switch ((unsigned char)type) {
    case PARTICLE_TYPE_2:
    case PARTICLE_TYPE_3:
        size += ((num * 2 + 15) & ~15) * 2;
        break;
    }
    pMemory = FUN_001e8f00((classSYSTEM *)DAT_004ea140, size);
    if (!pMemory)
        return 0;
    return replace_malloc(pMemory, type, num);
}

#endif
