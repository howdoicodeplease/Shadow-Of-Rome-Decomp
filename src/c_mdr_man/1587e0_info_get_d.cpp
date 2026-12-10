// info_get_d  0x1587e0  (168 B)  from c_mdr_man.cpp
// Searches for (group,id,type), writes the node's m4 to out+0x40 and copies
// group/id/type into out+8/+9/+10 with out+11 = 0.  Returns 1 on a hit, 0 on a
// miss.  This is search(group,id,type) inlined at the call site; search must
// be declared inline or the function becomes a call wrapper.  Verified
// byte-exact.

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
    int info_get_d(classOBJ_MODEL *out, unsigned char group,
                   unsigned char id, unsigned char type);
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

int classMDR_MAN::info_get_d(classOBJ_MODEL *out, unsigned char group,
                             unsigned char id, unsigned char type)
{
    MDR_MAN_INFO *pInfo = search(group, id, type);
    if (pInfo == 0)
        return 0;
    *(int *)((char *)out + 0x40) = pInfo->m4;
    ((unsigned char *)out)[8] = group;
    ((unsigned char *)out)[9] = id;
    ((unsigned char *)out)[10] = type;
    ((unsigned char *)out)[11] = 0;
    return 1;
}
