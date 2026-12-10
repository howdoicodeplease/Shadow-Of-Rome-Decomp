#ifndef RECOVERED_C_PRIM_INIT_CPP
#define RECOVERED_C_PRIM_INIT_CPP

// Recovered from c_prim.cpp: classPRIM_OT::init at 0x137980, 24 bytes.
// Stores the base pointer, the one-past-last pointer and the depth.

class classPRIM_OT {
public:
    unsigned int* mpOt;
    unsigned int* mpOtEnd;
    unsigned int mUnused;
    unsigned int mDepth;
    void init(unsigned int* pOt, unsigned int depth);
};

void classPRIM_OT::init(unsigned int* pOt, unsigned int depth)
{
    mpOt = pOt;
    mpOtEnd = &pOt[depth];
    mDepth = depth;
}

#endif
