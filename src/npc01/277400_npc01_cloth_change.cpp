class classMODEL {
public:
    void parts_disp_change(int status, int value);
};

class classWEAPON {
public:
    void weapon_quit();
};

class classEMNPC_EX {
public:
    char pad0[0x4d2];
    unsigned char m4d2;
    char pad1[0x548 - 0x4d3];
    int m548;
    char pad2[0x9a0 - 0x54c];
    char m9a0[8];
};

void npc01_cloth_change(classEMNPC_EX* pEm, int flag)
{
    switch (flag) {
    case 0:
        if (pEm->m548 != 0) {
            ((classWEAPON *)pEm->m548)->weapon_quit();
            pEm->m548 = 0;
        }
        char* tail = (char*)pEm + 0x9a0;
        int f = 0;
        if (pEm->m548 == 0) {
            f = 1;
        }
        ((classMODEL *)((char*)pEm + 0x50))->parts_disp_change(f, 8);
        tail[5] = f;
        pEm->m4d2 = f ^ 1;
        break;
    }
}
