class classEMNPC_CORE;
class classOM {
public:
    unsigned char pad0[2];
    unsigned char m2;
    unsigned char pad1[0x1a - 3];
    unsigned char m1a;
};

int om_search_opt04(classEMNPC_CORE* self, classOM* om, unsigned long opt)
{
    if (om->m2 != 0x56) goto zero;
    if (om->m1a != 0) goto zero;
    return 1;
zero:
    return 0;
}
