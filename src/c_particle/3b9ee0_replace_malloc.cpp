// Recovered from c_particle.cpp: replace_malloc at 0x3b9ee0, 160 bytes.
// inline_miner clean C; uses #pragma opt_unpromotetypes on

#ifndef RECOVERED_REPLACE_MALLOC_CPP
#define RECOVERED_REPLACE_MALLOC_CPP

// classPARTICLE::replace_malloc  0x3b9ee0  (160 bytes)  from c_particle.cpp
// Lays out a particle packet in caller memory: 64-byte header, then num
// 16-byte vertices, the index area and (type 3 only) the rgba area.

enum PARTICLE_TYPE { PARTICLE_TYPE_0, PARTICLE_TYPE_1, PARTICLE_TYPE_2, PARTICLE_TYPE_3 };

struct PARTICLE_HEADER {
    unsigned int m0;
    unsigned int m4;
    unsigned char type;
    char pad9[3];
    unsigned int num;
    void *pVertex;
    void *pIndex;
    void *pUv;
    void *pRgba;
};

class classPARTICLE {
public:
    PARTICLE_HEADER *replace_malloc(void *pMemory, PARTICLE_TYPE type, unsigned int num);
};

#pragma opt_unpromotetypes on
PARTICLE_HEADER *classPARTICLE::replace_malloc(void *pMemory, PARTICLE_TYPE type, unsigned int num)
{
    unsigned int size;
    PARTICLE_HEADER *pHeader = (PARTICLE_HEADER *)pMemory;
    unsigned int index_ptr;
    unsigned int rgba_ptr;

    pHeader->m0 = 0;
    pHeader->m4 = 0;
    size = 0x40;
    size += num * 16;
    index_ptr = size;
    size += (num + 15) & ~15;
    rgba_ptr = size;
    size += ((num * 4 + 15) & ~15) * 4;
    pHeader->type = type;
    pHeader->num = num;
    pHeader->pVertex = (char *)pMemory + 0x40;
    pHeader->pIndex = (char *)pMemory + index_ptr;
    pHeader->pUv = (char *)pMemory + rgba_ptr;
    switch ((unsigned char)type) {
    case PARTICLE_TYPE_2:
    case PARTICLE_TYPE_3:
        pHeader->pRgba = (char *)pMemory + size;
        break;
    default:
        pHeader->pRgba = 0;
        break;
    }
    return pHeader;
}
#pragma opt_unpromotetypes reset

#endif
