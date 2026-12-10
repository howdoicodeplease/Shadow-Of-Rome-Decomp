class classEMNPC_EX;

class EM40_OBJ {
public:
    char pad0[0x62c];
    int m62c;
};

extern void (*DAT_0046f0f0[])(classEMNPC_EX *, EM40_OBJ *);
void Human_motion_play_func_move(classEMNPC_EX *);

void Em40_task(classEMNPC_EX *p)
{
    EM40_OBJ *q = *(EM40_OBJ **)((char *)p + 0xa00);
    if (q != 0) {
        DAT_0046f0f0[q->m62c](p, q);
        Human_motion_play_func_move(p);
    }
}
