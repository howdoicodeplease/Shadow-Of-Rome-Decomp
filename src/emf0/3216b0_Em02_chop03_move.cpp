// Em02_chop03_move  0x3216b0  (160 B)  from emf0.cpp
// Chop state machine.  state 0 advances through com_damage_move,
// frame_add_set, Set_SOR_Dead_blood(p,0) and the state increment;
// state 1 sets m16/m17, m270 = 180, then releases the helmet and
// weapon.  A switch on state is required: an if/else in state order
// puts the state-1 arm first and loses sixteen bytes.  Verified
// byte-exact.

class classEMNPC_CORE {
public:
    char pad[0x1000];
};

extern "C" int com_damage_move__14classCHARACTERFv(void *);
extern "C" void helmet_release_set__15classEMNPC_COREFv(void *);
extern "C" void weapon_release_check__14classCHARACTERFv(void *);
extern "C" void frame_add_set__18classMOTION_SPLINEFiUi(void *, int,
                                                        unsigned int);
extern "C" void Set_SOR_Dead_blood__FP14classCHARACTERUc(void *,
                                                         unsigned char);

void Em02_chop03_move(classEMNPC_CORE *p)
{
    unsigned char *q = (unsigned char *)p;
    switch (q[0x738]) {
    case 0:
        if (com_damage_move__14classCHARACTERFv(p) != 0) {
            frame_add_set__18classMOTION_SPLINEFiUi(*(void **)(q + 0x21c),
                                                    0, 0);
            Set_SOR_Dead_blood__FP14classCHARACTERUc(p, 0);
            q[0x738] = q[0x738] + 1;
        }
        break;
    case 1:
        q[0x16] = 1;
        q[0x17] = 0;
        *(short *)(q + 0x270) = 180;
        helmet_release_set__15classEMNPC_COREFv(p);
        weapon_release_check__14classCHARACTERFv(p);
        break;
    }
}
