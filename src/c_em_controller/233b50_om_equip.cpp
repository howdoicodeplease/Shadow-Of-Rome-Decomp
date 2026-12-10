class classEMNPC_CORE;
class classOM;

class classWORK_MAN {
public:
    void* malloc(unsigned int size, unsigned int a, unsigned int b, unsigned int c);
};
extern classWORK_MAN DAT_004e69e0;

extern int* DAT_00432c40[];

class classEM_CONTROLLER {
public:
    classOM* om_equip(classEMNPC_CORE* pEm, int om_id, int type, int kind, int parts);
};

classOM* classEM_CONTROLLER::om_equip(classEMNPC_CORE* pEm, int om_id,
                                      int type, int kind, int parts)
{
    classOM* pOm = (classOM*)DAT_004e69e0.malloc(8, om_id, type, kind);
    if (pOm != 0) {
        *(int *)((char*)pOm + 0x690) = (int)pEm;
        int idx1 = *(unsigned char *)((char*)pEm + 8);
        int idx2 = *(unsigned char *)((char*)pEm + 9);
        int offset = DAT_00432c40[idx1][idx2];
        *(unsigned char *)((char*)pOm + 0x694) = *(unsigned char *)((char*)parts + offset);
    }
    return pOm;
}
