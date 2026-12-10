// Recovered from area0c2.cpp: area0c2_prog at 0x3d9350, 2256 bytes.
// group3 clean C

#ifndef RECOVERED_AREA0C2_PROG_CPP
#define RECOVERED_AREA0C2_PROG_CPP

// area0c2_prog at 0x3d9350, 2256 bytes (area0c2.cpp).

class classLOCKON_MAN { public: void pl_check_model_set(int); };
class classENEMY_MAN { public: void unit_call(int, int, int); int unit_set_area_by_file(int, int, int); };
class classACT_ATR { public: void *act_atr_check(unsigned char, unsigned char, unsigned char, unsigned char); };
class classAREA { public: int area_jump_req_set(unsigned char, unsigned short, unsigned char, unsigned char); };
class classMESSAGE { public: int queue(short, unsigned char, unsigned int); };
class classWORLD_ROUTE { public: void *area_resume(int, int); void *area_suspend(int, int); };
class classCOLOSSEUM { public: void battle_ctrl(); void battle_ctrl_set(int); };

struct GAME_FLAG {
    unsigned int mFlag[0xb5];
};

extern classLOCKON_MAN DAT_004e7080;
extern classENEMY_MAN DAT_004e7ce0;
extern classACT_ATR DAT_004e8080;
extern classAREA DAT_004ea0d0;
extern classMESSAGE DAT_004f0830;
extern classWORLD_ROUTE DAT_00526f50;
extern classCOLOSSEUM DAT_0055f830;
extern GAME_FLAG DAT_00552230;
extern float DAT_00485890[4];
extern float DAT_004858a0[4];
extern float DAT_004858b0[4];
extern float DAT_004858c0[4];
extern short DAT_004be2e0;
extern unsigned char DAT_004be2f4;
extern unsigned char DAT_004be2f8;
extern unsigned char DAT_004be2f9;
extern unsigned char DAT_004be2fa;
extern unsigned char DAT_004be305;
extern unsigned char DAT_004be307;
extern unsigned int DAT_004ea16c;
extern unsigned char DAT_00552504;
extern unsigned char DAT_00552505;

void *Kill_floor_set(float *, float *, int);
void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
signed char Get_Npc_situation(unsigned char, unsigned char, unsigned int, unsigned char);
void Torch_SE_Controler_0c2_49(int);

#define FLAG1 (*(volatile unsigned int *)&DAT_00552230.mFlag[1])

static inline void route_suspend()
{
    DAT_00526f50.area_suspend(-1, 38);
    DAT_00526f50.area_suspend(-1, 39);
    DAT_00526f50.area_suspend(-1, 40);
    DAT_00526f50.area_suspend(-1, 41);
    DAT_00526f50.area_suspend(-1, 42);
    DAT_00526f50.area_suspend(-1, 43);
    DAT_00526f50.area_suspend(-1, 44);
    DAT_00526f50.area_suspend(-1, 45);
}

static inline void route_resume()
{
    DAT_00526f50.area_resume(-1, 38);
    DAT_00526f50.area_resume(-1, 39);
    DAT_00526f50.area_resume(-1, 40);
    DAT_00526f50.area_resume(-1, 41);
    DAT_00526f50.area_resume(-1, 42);
    DAT_00526f50.area_resume(-1, 43);
    DAT_00526f50.area_resume(-1, 44);
    DAT_00526f50.area_resume(-1, 45);
}

void area0c2_prog(classAREA *pArea, int rno)
{
    float pos[4];
    signed char sit;

    pos[0] = -2547.0f;
    pos[1] = 88.0f;
    pos[2] = 444.0f;
    pos[3] = 1.0f;
    if (rno == 0) {
        DAT_004e7080.pl_check_model_set(0);
        Kill_floor_set(DAT_00485890, DAT_004858b0, 0);
        Kill_floor_set(DAT_004858a0, DAT_004858c0, 0);
        switch (DAT_004be2e0) {
        case 1:
        case 2:
            se_call(0x350c00, 0xc20, 0, 0, 0, 0);
            se_call(0x190c00, 0xc21, pos, 0, 0, 0);
            Torch_SE_Controler_0c2_49(rno);
            if (DAT_004be307) {
                DAT_004e7ce0.unit_set_area_by_file(1, -1, 1);
                route_suspend();
                DAT_004be307 = 0;
            } else if (DAT_004be305) {
                DAT_004e7ce0.unit_set_area_by_file(1, -1, 1);
                route_suspend();
            } else if (DAT_004be2f4 == 0) {
                DAT_004e7ce0.unit_set_area_by_file(1, -1, 1);
                route_suspend();
            } else if (DAT_004be2f4 == 1) {
                DAT_004e7ce0.unit_call(4, 196, 1);
                route_suspend();
            } else if (DAT_004be2f4 == 2) {
                DAT_004e7ce0.unit_call(4, 196, 2);
                route_resume();
            } else if (DAT_004be2f4 == 4) {
                DAT_004e7ce0.unit_call(4, 205, 4);
                route_resume();
            }
            break;
        }
        if (DAT_00552505 < 69) {
            DAT_00552505 = 69;
            DAT_00552504 = 2;
            FLAG1 &= ~0x100000;
            FLAG1 &= ~0x200000;
            FLAG1 &= ~0x400000;
            FLAG1 &= ~0x800000;
            FLAG1 &= ~0x1000000;
            FLAG1 &= ~0x2000000;
        } else if (DAT_00552505 == 69 && DAT_00552504 < 2) {
            DAT_00552504 = 2;
            DAT_00552230.mFlag[1] &= ~0x2000000;
        }
        DAT_0055f830.battle_ctrl_set(6);
    } else {
        switch (DAT_004be2e0) {
        case 1:
        case 2:
            se_call(0x190c00, 0xc21, pos, 4, 0, 0);
            Torch_SE_Controler_0c2_49(rno);
            break;
        }
        sit = Get_Npc_situation(2, 53, 500, 255);
        if (sit == -1) {
            DAT_004ea16c |= 0x800;
            DAT_004be2f8 = 2;
            DAT_004be2f9 = 18;
            DAT_004be2fa = 1;
        }
        if (DAT_004e8080.act_atr_check(1, 5, 0, 255)) {
            if (sit == 1)
                DAT_004ea0d0.area_jump_req_set(1, 196, 0, 255);
            else
                DAT_004f0830.queue(15, 255, 0);
        }
        if (DAT_004e8080.act_atr_check(1, 5, 1, 255)) {
            if (sit == 1)
                DAT_004ea0d0.area_jump_req_set(1, 196, 1, 255);
            else
                DAT_004f0830.queue(15, 255, 0);
        }
        if (DAT_004e8080.act_atr_check(1, 5, 2, 255)) {
            if (sit == 1)
                DAT_004ea0d0.area_jump_req_set(1, 205, 0, 255);
            else
                DAT_004f0830.queue(15, 255, 0);
        }
        DAT_0055f830.battle_ctrl();
    }
}

#endif
