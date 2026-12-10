class classMODEL {
public:
    void parts_disp_change(int status, int value);
};

class classEMNPC_EX;

void npc01_move(classEMNPC_EX* pEm)
{
    char* tail = (char*)pEm + 0x9a0;
    int flag = 0;
    if (*(int *)((char*)pEm + 0x548) == 0) {
        flag = 1;
    }
    ((classMODEL*)((char*)pEm + 0x50))->parts_disp_change(flag, 8);
    tail[5] = flag;
    *(unsigned char *)((char*)pEm + 0x4d2) = flag ^ 1;
}
