// Recovered from com_damage.cpp: Com_damage_haziki at 0x1c9070, 368 bytes.
// Damage haziki: state 0 branches on m665 (0: com_wep(1,0), frame 1412/64, haziki_efc_set(1), m668+=2 and break; else: com_wep(1,0), frame 1428/64, OR 1 into m30, haziki_efc_set(2), then m668+=1 falls into state 1 when m665==1 or m668+=2 and breaks); state 1 advances when Dir_move(m4fe,256) returns 0; state 2 sets the return on motion end; tail ORs 0x100000000 into m20 and 2 into m30.

#ifndef RECOVERED_COM_DAMAGE_HAZIKI_CPP
#define RECOVERED_COM_DAMAGE_HAZIKI_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};
class classCHARACTER {
public:
    char pad0[0x20];
    unsigned long long m20;
    char pad1[0x30 - 0x28];
    unsigned long long m30;
    char pad2[0xb2 - 0x38];
    short mB2;
    char pad3[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;
    char pad4[0x4fe - 0x220];
    short m4fe;
    char pad5[0x665 - 0x500];
    signed char m665;
    char pad6[0x668 - 0x666];
    signed char m668;
};

extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" void Com_damage_haziki_efc_set(classCHARACTER *, int);
extern "C" int Dir_move(short *pDir, short tgt_dir, short add_dir);

int Com_damage_haziki(classCHARACTER *pCom)
{
    int ret = 0;
    switch (pCom->m668) {
    case 0:
        if (pCom->m665 == 0) {
            com_wep_ex_motion_set(pCom, 1, 0);
            pCom->mpMotion->frame_add_set(1412, 64);
            Com_damage_haziki_efc_set(pCom, 1);
            pCom->m668 += 2;
            break;
        } else {
            com_wep_ex_motion_set(pCom, 1, 0);
            pCom->mpMotion->frame_add_set(1428, 64);
            pCom->m30 |= 1;
            Com_damage_haziki_efc_set(pCom, 2);
            if (pCom->m665 == 1) {
                pCom->m668 += 1;
            } else {
                pCom->m668 += 2;
                break;
            }
        }
    case 1:
        if (Dir_move(&pCom->mB2, pCom->m4fe, 256) == 0)
            pCom->m668++;
        break;
    case 2:
        if (pCom->mpMotion->v1(0) != 0)
            ret = 1;
        break;
    }
    pCom->m20 |= 0x100000000ULL;
    pCom->m30 |= 2;
    return ret;
}

#endif
