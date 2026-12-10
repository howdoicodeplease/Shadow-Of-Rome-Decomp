// lockon_work_set  0x1736f0  (104 bytes)  from c_lockon.cpp
// classLOCKON::lockon_work_set.  Resolves the 64-byte work record for id and
// fills it: byte 0 = 1, bytes 2 and 0x34 = attr, byte 3 = prio, +8 = the
// 4x4 matrix pointer, +0xc = the position pointer, +0x30 = rad.  Returns the
// record, or 0 when id is out of range or the count/base are zero.
//
// The `mNum == 0 || mBase == 0` short-circuit shape is what produces the shared
// null return (see get_hit_work_adr).

typedef float MAT44[4][4];
typedef float MAT4[4];

struct LOCK_WORK {
    unsigned char m0;
    char pad1;
    unsigned char m2;
    unsigned char m3;
    char pad4[0x8 - 4];
    MAT44 *m8;
    MAT4 *mc;
    char pad10[0x30 - 0x10];
    float m30;
    unsigned char m34;
};

class classLOCKON {
public:
    signed char mNum;
    char pad[3];
    int mBase;

    LOCK_WORK *lockon_work_set(int id, unsigned char attr, unsigned char prio,
                               MAT44 *pMat, MAT4 *pPos, float rad);
};

LOCK_WORK *classLOCKON::lockon_work_set(int id, unsigned char attr,
                                        unsigned char prio, MAT44 *pMat,
                                        MAT4 *pPos, float rad)
{
    if (id >= mNum) {
        return 0;
    }
    if (mNum == 0 || mBase == 0) {
        return 0;
    }
    LOCK_WORK *pLock = (LOCK_WORK *)(mBase + id * 64);
    pLock->m0 = 1;
    pLock->m2 = attr;
    pLock->m34 = attr;
    pLock->m3 = prio;
    pLock->m8 = pMat;
    pLock->mc = pPos;
    pLock->m30 = rad;
    return pLock;
}
