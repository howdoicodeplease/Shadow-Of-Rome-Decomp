extern "C" void retail_emf2_damage_guard_slide__FP13classEMNPC_EX(void*);
extern "C" void retail_emf2_damage_guard_normal__FP13classEMNPC_EX(void*);

class classEMNPC_EX;
void emf2_damage_guard(classEMNPC_EX* pEm)
{
    unsigned char state = *(unsigned char *)(((char*)pEm + 0x739));
    if (state != 1) {
        switch (state) {
        case 0:
            retail_emf2_damage_guard_normal__FP13classEMNPC_EX((void*)(pEm));
            break;
        }
        goto Lend;
    }
    retail_emf2_damage_guard_slide__FP13classEMNPC_EX((void*)(pEm));
Lend:
    return;
}
