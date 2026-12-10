// Salvo_check_trga5  0x3b2380  (296 bytes)  from salvo_check_opt.cpp
// Salvo_check_trga5.  Rejects when the NPC byte at +0x77c is set, bit 37 of
// +0x30 is clear or bit 42 of +0x460 is clear.  Otherwise it runs
// standard_damage_salvo_check(p, pl, npc), takes pressed_count_check(p) and
// opens work 165 when that returns 0, else 166, linking the NPC into the
// returned object's +8 slot.  A null open returns.  Bit 60 of +0x28 selects
// work 168 and returns; otherwise bits 0x28 of +0x38 select work 167.
//
// The three early rejects must use a shared `ret0` label so MWCC branches
// straight to the epilogue (`bnez/beqz -> ret0`) instead of inverting into a
// branch-to-body.  The mask constants are 0x20/0x400 shifted left 32
// (0x2000000000/0x40000000000), and `(rep != 0) ? 166 : 165` is the spelling
// that gives retail's `movz` encoding (the == 0 order produces movn).

class classSALVO_CHECK {
};

class classPLAYER {
};

class classEMNPC_CORE {
public:
    char pad28[0x28];
    unsigned long long m28;
    unsigned long long m30;
    unsigned long long m38;
    char pad460[0x460 - 0x40];
    unsigned long long m460;
    char pad77c[0x77c - 0x468];
    signed char m77c;
};

extern unsigned char DAT_0055fd00[];

extern "C" void *salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
    void *, int, void *);
extern "C" void
standard_damage_salvo_check__FP16classSALVO_CHECKP11classPLAYERP15classEMNPC_CORE(
    classSALVO_CHECK *, classPLAYER *, classEMNPC_CORE *);
extern "C" int pressed_count_check__16classSALVO_CHECKFv(void *);

int Salvo_check_trga5(classSALVO_CHECK *p, classPLAYER *pl,
                      classEMNPC_CORE *npc)
{
    if (npc->m77c != 0) {
        goto ret0;
    }
    if ((npc->m30 & 0x2000000000ULL) == 0) {
        goto ret0;
    }
    if ((npc->m460 & 0x40000000000ULL) == 0) {
        goto ret0;
    }
    standard_damage_salvo_check__FP16classSALVO_CHECKP11classPLAYERP15classEMNPC_CORE(
        p, pl, npc);
    int rep = pressed_count_check__16classSALVO_CHECKFv(p);
    void *q = salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
        DAT_0055fd00, (rep != 0) ? 166 : 165, npc);
    if (q != 0 && npc != 0) {
        *(classEMNPC_CORE **)((char *)q + 8) = npc;
    }
    if (q == 0) {
        goto ret0;
    }
    if ((npc->m28 & 0x1000000000000000ULL) != 0) {
        q = salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
            DAT_0055fd00, 168, npc);
        if (q != 0 && npc != 0) {
            *(classEMNPC_CORE **)((char *)q + 8) = npc;
        }
        goto ret0;
    }
    if ((npc->m38 & 0x28) != 0) {
        q = salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
            DAT_0055fd00, 167, npc);
        if (q != 0 && npc != 0) {
            *(classEMNPC_CORE **)((char *)q + 8) = npc;
        }
    }
ret0:
    return 0;
}
