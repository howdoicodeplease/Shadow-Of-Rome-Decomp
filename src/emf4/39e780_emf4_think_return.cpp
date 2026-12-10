#ifndef RECOVERED_EMF4_THINK_RETURN_CPP
#define RECOVERED_EMF4_THINK_RETURN_CPP

// Recovered from emf4.cpp: emf4_think_return at 0x39e780, 332 bytes.
// Four-state bow-return machine on EMF4_FREE::m19 (+0x19):
//   state 0: seed the two return target floats (x=97250.0f, z=102390.0f),
//            set classEMNPC_EX m16=2 / m17=0, advance.
//   state 1: dir = Dir_get(em->m90, em->m98, free->m0, free->m8); result of
//            Dir_move(&em->mB2, dir, 32) is re-assigned to dir and tested
//            `dir < 16` (always true for Dir_move's 0/1), then m16=1, m17=0,
//            advance.
//   state 2: if (Vu0_distance(&em->m90, &free->m0) < 10.0f), reseed
//            x=97250.0f / z=103500.0f and advance.
//   state 3: if the same distance < 10.0f, clear free->m18 and free->m19.
// Cases listed 0,1,2,3 give retail's descending 3/2/1/0 dispatch.  The two
// floats at +0x90/+0x98 have a 4-byte hole between them, and the +0xb2 short
// is the direction field also used by the r2 run leaves.

short Dir_get(float Pos_x, float Pos_z, float Tgt_x, float Tgt_z);
int Dir_move(short *pDir, short tgt_dir, short add_dir);
float Vu0_distance(float *vec0, float *vec1);

class classEMNPC_EX {
public:
    unsigned char pad0[0x16];
    unsigned char m16;
    unsigned char m17;
    unsigned char pad1[0x90 - 0x18];
    float m90;
    unsigned char padFloat[0x98 - 0x94];
    float m98;
    unsigned char pad2[0xb2 - 0x9c];
    short mB2;
};

struct EMF4_FREE {
    float m0;
    unsigned char pad0[4];
    float m8;
    unsigned char pad1[0x18 - 0xc];
    unsigned char m18;
    unsigned char m19;
};

void emf4_think_return(classEMNPC_EX *pEm, EMF4_FREE *pFree)
{
    int dir;
    switch (pFree->m19) {
    case 0:
        pFree->m0 = 97250.0f;
        pFree->m8 = 102390.0f;
        pEm->m16 = 2;
        pEm->m17 = 0;
        pFree->m19++;
        break;
    case 1:
        dir = Dir_get(pEm->m90, pEm->m98, pFree->m0, pFree->m8);
        dir = Dir_move(&pEm->mB2, dir, 32);
        if (dir < 16) {
            pEm->m16 = 1;
            pEm->m17 = 0;
            pFree->m19++;
        }
        break;
    case 2:
        if (Vu0_distance(&pEm->m90, &pFree->m0) < 10.0f) {
            pFree->m0 = 97250.0f;
            pFree->m8 = 103500.0f;
            pFree->m19++;
        }
        break;
    case 3:
        if (Vu0_distance(&pEm->m90, &pFree->m0) < 10.0f) {
            pFree->m18 = 0;
            pFree->m19 = 0;
        }
        break;
    }
}

#endif
