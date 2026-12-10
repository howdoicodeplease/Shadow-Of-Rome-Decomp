// entry  0x158a50  (324 B)  from c_mdr_man.cpp
// Looks up (id,type,value) with search, creating the node through info_create
// when absent, then stores the data pointer in m4 and fills m18..m1a.
//
// The group argument selects the payload format with a switch: case 0xc0
// stores value32 as three little-endian bytes, the default case stores
// id/type/value.  An if/else on `group == 0xc0` lays the arms out the other
// way round and loses sixteen bytes; the switch produces retail's
// branch-to-case / jump-to-default triangle.  info_create is linked at its
// retail address so the jal displacement matches.  Verified byte-exact.

struct MDR_MAN_INFO {
    MDR_MAN_INFO *mNext;
    int m4;
    unsigned char m8;
    unsigned char m9;
    unsigned char m10;
    unsigned char m11;
    unsigned char pad12[12];
    unsigned char m18;
    unsigned char m19;
    unsigned char m1a;
    unsigned char pad1b[1];
    int m1c;
};

class classMDR_MAN {
public:
    MDR_MAN_INFO *mpInfo_top;
    MDR_MAN_INFO *mpInfo_end;
    MDR_MAN_INFO *search(unsigned char group, unsigned char id, short type);
    MDR_MAN_INFO *info_create(unsigned char group, unsigned char id,
                              unsigned char type, unsigned char extra);
    int entry(void *data, unsigned char group, unsigned char id,
              unsigned char type, unsigned char value,
              unsigned int value32, unsigned char extra);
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

int classMDR_MAN::entry(void *data, unsigned char group,
                        unsigned char id, unsigned char type,
                        unsigned char value, unsigned int value32,
                        unsigned char extra)
{
    MDR_MAN_INFO *pInfo = search(id, type, value);
    if (pInfo == 0) {
        pInfo = info_create(id, type, value, extra);
        if (pInfo == 0)
            return 0;
    }
    switch (group) {
    case 0xc0:
        pInfo->m4 = (int)data;
        pInfo->m18 = value32;
        pInfo->m19 = value32 >> 8;
        pInfo->m1a = value32 >> 16;
        break;
    default:
        pInfo->m4 = (int)data;
        pInfo->m18 = id;
        pInfo->m19 = type;
        pInfo->m1a = value;
        break;
    }
    return 1;
}
