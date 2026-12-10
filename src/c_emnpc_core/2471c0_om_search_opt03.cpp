class classOM {
public:
    char pad0[2];
    unsigned char mType;
    char pad1[0x100];
};

class classEMNPC_CORE;

int om_search_opt03(classEMNPC_CORE *pCore, classOM *pOm, unsigned long id)
{
    for (int i = 0; i < 8; i++) {
        long c = (long)(id & 0xff);
        if (c != 0xff && c == pOm->mType) {
            return 1;
        }
        id >>= 8;
    }
    return 0;
}
