// Recovered from c_world_unit_man.cpp: work_unq_id_get at 0x2881a0, 200 bytes.

// Sibling clone of work_unq_id_get (0x16dfc0) onto work_unq_id_get (0x2881a0) by tools/siblings.py.
// Calls, globals and immediates were mapped from the aligned retail code;
// check the substitutions (README.md) before trusting names.

// Recovered from c_work_man.cpp: work_unq_id_get at 0x16dfc0, 192 bytes.
// group1 clean C

#ifndef RECOVERED_WORK_UNQ_ID_GET_CPP
#define RECOVERED_WORK_UNQ_ID_GET_CPP

// Recovered from c_work_man.cpp: classWORLD_UNIT_MAN::work_unq_id_get at 0x16dfc0, 192 bytes.
// Gives the object a unique id in its group if it has none: the first bit
// free in both the use and lock maps, marked used; id = group << 16 | bit.

class classWORLD_UNIT {
public:
    unsigned char _pad_0[0xc];
    int mUnq_id;                    // +0x0c
};

struct WORK_UNQ_MAP {
    unsigned int mUse[8];                  // +0x00
    int mLock[8];                   // +0x20
};

class classWORLD_UNIT_MAN {
public:
    unsigned char _pad_0[0x80];
    WORK_UNQ_MAP mUnq[8];           // +0x80
    int work_unq_id_get(classWORLD_UNIT *pObj, int group);
};

int classWORLD_UNIT_MAN::work_unq_id_get(classWORLD_UNIT *pObj, int group)
{
    int i;
    int j;
    int use;
    int lock;

    if (pObj->mUnq_id >= 0) {
        return pObj->mUnq_id;
    }
    for (i = 0; i < 8; i++) {
        use = mUnq[group - 64].mUse[i];
        lock = mUnq[group - 64].mLock[i];
        for (j = 0; j < 32; j++) {
            if (!(use & 1) && !(lock & 1)) {
                mUnq[group - 64].mUse[i] |= 1 << j;
                pObj->mUnq_id = j + i * 32;
                pObj->mUnq_id |= (group - 64) << 16;
                return pObj->mUnq_id;
            }
            use >>= 1;
            lock >>= 1;
        }
    }
    return -1;
}

#endif
