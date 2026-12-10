class classEMNPC_CORE;
class classENEMY_MAN {
public:
    int atck_disable_time_add(classEMNPC_CORE* pEm, int add_time);
};

int classENEMY_MAN::atck_disable_time_add(classEMNPC_CORE* pEm, int add_time)
{
    if (*(int *)(((char*)pEm + 0x514)) != *(int*)0x4e6e60) {
        return 0;
    }
    *(short *)(((char*)this + 0x1ba)) += (short)add_time;
    return 1;
}
