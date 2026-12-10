// Recovered from area0e3.cpp: area0e3_prog at 0x362840, 4068 bytes.
// big10 clean C

// Recovered from area0e3.cpp: area0e3_prog at 0x362840. On entry it sets
// up the torch sounds, units and gate attributes for the current scene.
// Each frame of scene 0 it walks the key/door state machine in Area.m0
// (find key 133, open the door, jump to area 239); the other scenes run
// the alert check and the area exit triggers.

#ifndef RECOVERED_AREA0E3_PROG_CPP
#define RECOVERED_AREA0E3_PROG_CPP

class classACT_ATR;
class classSCENARIO;

class classAREA {
public:
    unsigned char m0;
    char pad1[0x3b - 1];
    unsigned char m3b;
};

class classENEMY_MAN {
public:
    int unit_set_area_by_file(int, int, int);
    void unit_free(int, int);
};

struct ACT_ATR_DATA {
    char pad0[4];
    unsigned short mFlag;
};

class classMESSAGE {
public:
    int queue(short, unsigned char, unsigned int);
    void queue_update(short, unsigned char);
};

class classSAVEDATA {
public:
    unsigned short get_scene_no(unsigned short);
};

extern classAREA Area;
extern classACT_ATR DAT_004e8080;
extern classENEMY_MAN DAT_004e7ce0;
extern classMESSAGE DAT_004f0830;
extern classSAVEDATA DAT_00551c00;
extern unsigned short DAT_004be2e8;
extern short DAT_004be2e2;
extern short DAT_004be2e4;
extern unsigned short DAT_0053e320;
extern unsigned short DAT_004be338;
extern short DAT_004be354;
extern unsigned int DAT_004ea16c;
extern unsigned char DAT_00507ec7;
extern short DAT_004f5742;
extern unsigned char DAT_0055140f;
extern unsigned int DAT_00552230;
extern unsigned int DAT_00552234;
extern unsigned int DAT_00552244;
extern unsigned char DAT_00552526;

extern "C" void *act_atr_check(classACT_ATR *, unsigned char, unsigned char, unsigned char, unsigned char);
extern "C" ACT_ATR_DATA *data_get(classACT_ATR *, unsigned char, unsigned char, unsigned char);
extern "C" int area_jump_req_set__9classAREAFUcUsUcUc(classAREA *, unsigned char, unsigned short, unsigned char, unsigned char);
extern "C" unsigned char item_check(classSAVEDATA *, int, unsigned int);
extern "C" void Call_Keyopen_SE(void);
extern "C" void Torch_SE_Controler_0e3(int);
extern "C" void Torch_SE_Controler_0e3_Small(int);
void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
int Item_mess_queue(unsigned char, int, unsigned int);
void area0e1_alert_check(classAREA *);
void secall_clear(unsigned char);

static inline void atr_on(unsigned char a, unsigned char b)
{
    ACT_ATR_DATA *pAtr = data_get(&DAT_004e8080, a, b, 255);
    if (pAtr) {
        pAtr->mFlag |= 2;
    }
}

static inline void atr_off(unsigned char a, unsigned char b)
{
    ACT_ATR_DATA *pAtr = data_get(&DAT_004e8080, a, b, 255);
    if (pAtr) {
        pAtr->mFlag &= ~2;
    }
}

static inline void exit_check(void)
{
    if (act_atr_check(&DAT_004e8080, 1, 5, 1, 255)) {
        DAT_004f0830.queue(20, 255, 0);
    }
    if (act_atr_check(&DAT_004e8080, 1, 5, 2, 255)) {
        area_jump_req_set__9classAREAFUcUsUcUc(&Area, 1, 225, 1, 255);
    }
}

#define GATE(step)                           DAT_00552230 |= 0x4000;                  DAT_004be2e4 = step;                     DAT_004ea16c |= 0x8000;                  atr_off(3, 2);                           atr_on(5, 0);                            secall_clear(4)

void area0e3_prog(classAREA *pArea, int rno)
{
    if (rno == 0) {
        pArea->m3b = 1;
        switch (DAT_00551c00.get_scene_no(DAT_004be2e8)) {
        case 1:
            se_call(0x210c00, 3632, 0, 0, 0, 0);
            Torch_SE_Controler_0e3(rno);
            Torch_SE_Controler_0e3_Small(rno);
            DAT_00507ec7 = 1;
            atr_on(5, 7);
            atr_on(5, 8);
            atr_on(3, 2);
            atr_off(5, 0);
            break;
        case 3:
            DAT_004e7ce0.unit_set_area_by_file(48, -1, 0);
            atr_on(5, 7);
            atr_on(5, 8);
            atr_on(3, 2);
            atr_off(5, 0);
            Torch_SE_Controler_0e3(rno);
            Torch_SE_Controler_0e3_Small(rno);
            break;
        case 5:
        case 7:
            Torch_SE_Controler_0e3(rno);
            Torch_SE_Controler_0e3_Small(rno);
        case 9:
            DAT_004e7ce0.unit_set_area_by_file(49, -1, 0);
            DAT_004be2e2 = 10;
            atr_on(5, 7);
            atr_on(5, 8);
            atr_off(3, 2);
            atr_on(5, 0);
            break;
        case 0:
            atr_off(5, 7);
            atr_on(5, 8);
            atr_on(3, 2);
            atr_off(5, 0);
            Torch_SE_Controler_0e3(rno);
            Torch_SE_Controler_0e3_Small(rno);
            se_call(0x210c00, 3632, 0, 0, 0, 0);
            break;
        case 10:
            atr_on(5, 7);
            atr_on(5, 8);
            atr_off(3, 2);
            atr_on(5, 0);
            if (DAT_00507ec7 == 0) {
                se_call(0x210c00, 3632, 0, 0, 0, 0);
                Torch_SE_Controler_0e3(rno);
                Torch_SE_Controler_0e3_Small(rno);
                DAT_00507ec7 = 1;
            }
            break;
        case 2:
        case 4:
        case 6:
        case 8:
            DAT_00552526 = 0;
            if (DAT_00507ec7 == 0) {
                se_call(0x210c00, 3632, 0, 0, 0, 0);
                DAT_00507ec7 = 1;
            }
            break;
        default:
            atr_on(5, 7);
            atr_on(5, 8);
            atr_on(3, 2);
            atr_off(5, 0);
            break;
        }
    } else {
        switch (DAT_00551c00.get_scene_no(DAT_004be2e8)) {
        case 0: {
            int x;
            unsigned char f;

            exit_check();
            if (!(DAT_00552234 & 2) && DAT_004be354 == 22) {
                DAT_00552234 |= 2;
                DAT_004f0830.queue(0, 255, 0);
            }
            if (DAT_00552234 & 0x40000000) {
                atr_on(5, 8);
                atr_off(5, 7);
            } else {
                atr_off(5, 8);
                atr_on(5, 7);
            }
            if (act_atr_check(&DAT_004e8080, 1, 5, 7, 255)) {
                DAT_004f0830.queue(730, DAT_0055140f ? 3 : 0, 0);
            }
            switch (Area.m0) {
            case 0:
                if (DAT_00552244 & 0x400) {
                    Area.m0 = 4;
                } else {
                    Area.m0 = 1;
                }
                break;
            case 1:
                x = (DAT_004be338 >> 4) & 0xf;
                f = 1;
                if (x != 0 && x != 3) {
                    f = 0;
                }
                if (item_check(&DAT_00551c00, f ? 0 : x == 1 ? 1 : 2, 133)) {
                    Area.m0 = 2;
                }
                if (act_atr_check(&DAT_004e8080, 1, 5, 8, 255)) {
                    DAT_004f0830.queue_update(-1, 255);
                    Item_mess_queue(133, 1, 3);
                }
                break;
            case 2:
                if (act_atr_check(&DAT_004e8080, 1, 5, 8, 255)) {
                    DAT_00552244 |= 0x400;
                    DAT_004f0830.queue_update(-1, 255);
                    Item_mess_queue(133, 1, 1);
                    Call_Keyopen_SE();
                    Area.m0 = 3;
                }
                break;
            case 3:
                if (DAT_004f5742 == 0) {
                    area_jump_req_set__9classAREAFUcUsUcUc(&Area, 1, 239, 0, 255);
                    Area.m0 = 4;
                }
                break;
            case 4:
            default:
                if (act_atr_check(&DAT_004e8080, 1, 5, 8, 255)) {
                    area_jump_req_set__9classAREAFUcUsUcUc(&Area, 1, 239, 0, 255);
                }
                break;
            }
            Torch_SE_Controler_0e3(rno);
            Torch_SE_Controler_0e3_Small(rno);
            break;
        }
        case 1:
            if (act_atr_check(&DAT_004e8080, 0, 5, 6, 255)) {
                DAT_004ea16c |= 0x8000;
            } else {
                exit_check();
                area0e1_alert_check(pArea);
            }
            if (act_atr_check(&DAT_004e8080, 1, 5, 0, 255)) {
                DAT_004f0830.queue(731, DAT_0055140f ? 3 : 0, 0);
            }
            Torch_SE_Controler_0e3(rno);
            Torch_SE_Controler_0e3_Small(rno);
            break;
        case 4:
        case 6:
        case 8:
            if (DAT_0053e320 == 1500) {
                float pos[4];
                pos[0] = -1308.0f;
                pos[1] = 245.0f;
                pos[2] = -725.0f;
                pos[3] = 1.0f;
                se_call(0x68d0b00, 3633, pos, 0, 0, 0);
            }
        case 2:
            DAT_004e7ce0.unit_free(8, -1);
            break;
        case 3:
            if (act_atr_check(&DAT_004e8080, 0, 5, 3, 255)) {
                GATE(4);
            } else if (act_atr_check(&DAT_004e8080, 0, 5, 4, 255)) {
                GATE(6);
            } else if (act_atr_check(&DAT_004e8080, 0, 5, 5, 255)) {
                GATE(8);
            } else {
                exit_check();
                area0e1_alert_check(pArea);
            }
            if (act_atr_check(&DAT_004e8080, 1, 5, 0, 255)) {
                DAT_004f0830.queue(731, DAT_0055140f ? 3 : 0, 0);
            }
            Torch_SE_Controler_0e3(rno);
            Torch_SE_Controler_0e3_Small(rno);
            break;
        case 5:
        case 7:
        case 9:
            area0e1_alert_check(pArea);
        case 10:
            exit_check();
            Torch_SE_Controler_0e3(rno);
            Torch_SE_Controler_0e3_Small(rno);
            break;
        }
    }
}

#endif
