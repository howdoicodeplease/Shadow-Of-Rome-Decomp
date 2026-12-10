class classEMNPC_CORE {
public:
    int arm_enable_check(int);
};
class classEM_CONTROLLER;
class classEMNPC_EX : public classEMNPC_CORE {
};

int Human_hand_attack_possible_check(classEMNPC_EX *p,
                                     classEM_CONTROLLER *pCtrl, int type)
{
    switch (type) {
    case 0:
        return p->arm_enable_check(0);
    case 1:
        return p->arm_enable_check(1);
    }
    return 1;
}
