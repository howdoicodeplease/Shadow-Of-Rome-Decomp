// info_get  0x158890  (200 B)  from c_mdr_man.cpp
// Uses the object's own bytes as the search key: q[1] = group, q[2] = id,
// q[3] = type (sign-extended).  On a hit it writes the node's m4 to out+0x40
// and copies q[1..4] to q[8..11]; returns 1, or 0 on a miss.
//
// The post-hit stores re-read q[1..4] instead of reusing the search arguments;
// that reload is what retail does and is required for the byte layout.  search
// must be declared inline.  Verified byte-exact.

struct MDR_MAN_INFO {
    MDR_MAN_INFO *mNext;
    int m4;
    unsigned char m8;
    unsigned char m9;
    unsigned char m10;
};

class classOBJ_MODEL {
public:
    char pad[0x100];
};

class classMDR_MAN {
public:
    MDR_MAN_INFO *mpInfo_top;
    MDR_MAN_INFO *mpInfo_end;
    MDR_MAN_INFO *search(unsigned char group, unsigned char id, short type);
    int info_get(classOBJ_MODEL *obj);
};

inline MDR_MAN_INFO *classMDR_MAN::search(unsigned char group,
                                          unsigned char id, short type)
{
    MDR_MAN_INFO *pInfo = mpInfo_top;
    while (pInfo != 0) {
        if (pInfo->m8 == group && pInfo->m9 == id
            && (pInfo->m10 == type || type < 0))
            return pInfo;
        pInfo = pInfo->mNext;
    }
    return 0;
}

int classMDR_MAN::info_get(classOBJ_MODEL *obj)
{
    unsigned char *q = (unsigned char *)obj;
    MDR_MAN_INFO *pInfo = search(q[1], q[2], (short)q[3]);
    if (pInfo == 0)
        return 0;
    *(int *)((char *)obj + 0x40) = pInfo->m4;
    q[8] = q[1];
    q[9] = q[2];
    q[10] = q[3];
    q[11] = q[4];
    return 1;
}
