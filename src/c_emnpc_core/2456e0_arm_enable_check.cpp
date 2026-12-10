class classEMNPC_CORE {
public:
    int arm_enable_check(int type);
    char pad0[0x6e8];
    unsigned int m6e8;
    char pad1[0x760 - 0x6ec];
    unsigned int m760;
};

int classEMNPC_CORE::arm_enable_check(int type)
{
    int a = 0;
    int b = 0;
    switch (type) {
    case 0:
        a = 1;
        b = 1;
        break;
    case 1:
        a = 2;
        b = 2;
        break;
    }
    if ((m6e8 & a) == 0) goto RET0;
    if ((m760 & b) == 0) goto RET1;
RET0:
    return 0;
RET1:
    return 1;
}
