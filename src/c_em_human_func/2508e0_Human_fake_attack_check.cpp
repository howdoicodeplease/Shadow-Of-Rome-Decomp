class classEM_CONTROLLER {
public:
    int sys_call_thread_exec(int);
};

class classWEAPON_OBJ;

class classEMNPC_EX {
public:
    char pad0[0x51c];
    classWEAPON_OBJ *mp51c;
    char pad1[0x66c - 0x520];
    signed char m66c;
    char pad2[0xa00 - 0x66d];
    classEM_CONTROLLER *mpA00;
};

int Human_fake_attack_check(classEMNPC_EX *p)
{
    classEM_CONTROLLER *c = p->mpA00;
    if (c == 0) {
        return 0;
    }
    p->m66c = 0;
    if (c->sys_call_thread_exec(1) == 1) {
        p->m66c = 1;
    }
    classWEAPON_OBJ *w = p->mp51c;
    if (w != 0) {
        if ((*(unsigned long *)((char *)w + 0x4e8) & 0x08000000UL) == 0) {
            p->m66c = 0;
        }
    }
    return p->m66c;
}
