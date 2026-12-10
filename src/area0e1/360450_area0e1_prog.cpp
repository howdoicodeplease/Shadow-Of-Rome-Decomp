// Recovered from area0e1.cpp: area0e1_prog at 0x360450, 3820 bytes.
// big10 clean C

#ifndef RECOVERED_AREA0E1_PROG_CPP
#define RECOVERED_AREA0E1_PROG_CPP

// area0e1_prog at 0x360450, 3820 bytes (area0e1.cpp).

class classACT_ATR;
class classSCENARIO;

class classAREA {
public:
    unsigned char m0;
    unsigned char m1;
    char pad2[0x3b - 2];
    unsigned char m3b;
};

class classENEMY_MAN {
public:
    void enemy_set_by_file(int);
    void unit_free(int, int);
};

struct ACT_ATR_DATA {
    char pad0[4];
    unsigned short mFlag;
};

class classMESSAGE {
public:
    void set(short, unsigned char, unsigned int);
    int queue(short, unsigned char, unsigned int);
    void queue_update(short, unsigned char);
};

class classSAVEDATA {
public:
    unsigned short get_scene_no(unsigned short);
};

struct GAME_FLAG {
    unsigned int mFlag[0xb5];       // +0x0
    unsigned char m2d4;             // +0x2d4
    unsigned char m2d5;             // +0x2d5
};

extern classAREA Area;
extern classACT_ATR DAT_004e8080;
extern classENEMY_MAN DAT_004e7ce0;
extern classMESSAGE DAT_004f0830;
extern classSAVEDATA DAT_00551c00;
extern GAME_FLAG DAT_00552230;
extern unsigned short DAT_004be2e8;
extern unsigned char DAT_004be2f4;
extern unsigned char DAT_004be2f8;
extern unsigned char DAT_004be2f9;
extern unsigned short DAT_004be338;
extern unsigned int DAT_004ea16c;
extern short DAT_004f5742;
extern unsigned char DAT_00507ec7;
extern unsigned char DAT_0055140f;
extern unsigned int DAT_00552244;
extern unsigned char DAT_00552526;
extern unsigned short DAT_00552b30;

#define FLAG1 (DAT_00552230.mFlag[1])
#define PROG_STEP (DAT_00552230.m2d4)
#define PROG_NO (DAT_00552230.m2d5)

extern "C" void *act_atr_check(classACT_ATR *, unsigned char, unsigned char, unsigned char, unsigned char);
extern "C" ACT_ATR_DATA *data_get(classACT_ATR *, unsigned char, unsigned char, unsigned char);
extern "C" int area_jump_req_set__9classAREAFUcUsUcUc(classAREA *, unsigned char, unsigned short, unsigned char, unsigned char);
extern "C" unsigned char item_check(classSAVEDATA *, int, unsigned int);
extern "C" void Call_Keyopen_SE(void);
void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
int Item_mess_queue(unsigned char, int, unsigned int);

static inline void atr_on(unsigned char a, unsigned char b, unsigned char c)
{
    ACT_ATR_DATA *pAtr = data_get(&DAT_004e8080, a, b, c);
    if (pAtr) {
        pAtr->mFlag |= 2;
    }
}

static inline void atr_off(unsigned char a, unsigned char b, unsigned char c)
{
    ACT_ATR_DATA *pAtr = data_get(&DAT_004e8080, a, b, c);
    if (pAtr) {
        pAtr->mFlag &= ~2;
    }
}

#define PROG_SET(no)                                \
    if (PROG_NO == no) {                            \
        FLAG1 |= 0x100000;                          \
    }                                               \
    if (PROG_NO < no) {                             \
        PROG_NO = no;                               \
        PROG_STEP = 1;                              \
        FLAG1 &= ~0x100000;                         \
        FLAG1 &= ~0x200000;                         \
        FLAG1 &= ~0x400000;                         \
        FLAG1 &= ~0x800000;                         \
        FLAG1 &= ~0x1000000;                        \
        FLAG1 &= ~0x2000000;                        \
    } else if (PROG_NO == no) {                     \
        if (PROG_STEP <= 0) {                       \
            PROG_STEP = 1;                          \
            FLAG1 &= ~0x2000000;                    \
        }                                           \
    }

void area0e1_prog(classAREA *pArea, int rno)
{
    int flag;

    if (rno == 0) {
        atr_on(9, 2, 0);
        switch (DAT_00551c00.get_scene_no(DAT_004be2e8)) {
        case 0:
            if (DAT_004be2f4 == 0) {
                atr_off(9, 2, 0);
            }
            PROG_SET(19);
            atr_on(5, 3, 255);
            break;
        case 1:
            se_call(0x200c00, 3600, 0, 0, 0, 0);
            DAT_00507ec7 = 1;
            break;
        case 2:
            if (DAT_00552b30 == 235) {
                DAT_00552b30 = 236;
                DAT_004e7ce0.enemy_set_by_file(48);
                PROG_SET(35);
            }
            atr_on(5, 3, 255);
            atr_on(5, 4, 255);
            atr_off(5, 5, 255);
            atr_on(3, 2, 255);
            break;
        case 3:
            DAT_00552526 = 0;
            DAT_004e7ce0.unit_free(8, -1);
            atr_on(5, 3, 255);
            if (DAT_00507ec7 == 0) {
                se_call(0x200c00, 3600, 0, 0, 0, 0);
                DAT_00507ec7 = 1;
            }
            break;
        case 4:
            DAT_004e7ce0.enemy_set_by_file(49);
            atr_on(5, 3, 255);
            atr_on(5, 4, 255);
            atr_on(5, 5, 255);
            atr_off(3, 2, 255);
            break;
        case 6:
            atr_on(3, 2, 255);
            atr_on(5, 5, 255);
            se_call(0x200c00, 3600, 0, 0, 0, 0);
            PROG_SET(54);
            break;
        }
    } else {
        flag = 0;
        switch (DAT_00551c00.get_scene_no(DAT_004be2e8)) {
        case 0:
            if (act_atr_check(&DAT_004e8080, 1, 5, 0, 255)) {
                area_jump_req_set__9classAREAFUcUsUcUc(&Area, 1, 227, 0, 255);
            }
            break;
        case 2:
            if (DAT_00552b30 >= 235 && DAT_00552b30 < 240) {
                switch (pArea->m1) {
                case 0:
                    pArea->m1++;
                    break;
                case 1:
                    if (DAT_00552526) {
                        pArea->m1++;
                        DAT_004be2f8 = 2;
                        DAT_004be2f9 = 3;
                        flag = -1;
                        DAT_004ea16c |= 0x800;
                    }
                    break;
                case 2:
                    break;
                }
            }
            if (!(DAT_00552244 & 0x100)) {
                DAT_004f0830.set(32, 255, 0);
                DAT_00552244 |= 0x100;
            }
            if (act_atr_check(&DAT_004e8080, 0, 5, 2, 255) && flag == 0) {
                DAT_004ea16c |= 0x8000;
            }
            if (act_atr_check(&DAT_004e8080, 1, 5, 5, 255)) {
                DAT_004f0830.queue(731, DAT_0055140f ? 3 : 0, 0);
            }
        case 4:
            switch (pArea->m1) {
            case 0:
                pArea->m1++;
                break;
            case 1:
                if (DAT_00552526) {
                    pArea->m1++;
                    DAT_004be2f8 = 2;
                    DAT_004be2f9 = 3;
                    DAT_004ea16c |= 0x800;
                }
                break;
            case 2:
                break;
            }
            if (act_atr_check(&DAT_004e8080, 1, 5, 0, 255)) {
                area_jump_req_set__9classAREAFUcUsUcUc(&Area, 1, 227, 0, 255);
            }
            if (act_atr_check(&DAT_004e8080, 1, 5, 1, 255)) {
                DAT_004f0830.queue_update(-1, 255);
                Item_mess_queue(136, 1, 3);
            }
            break;
        case 5:
            switch (pArea->m1) {
            case 0:
                pArea->m1++;
                break;
            case 1:
                if (DAT_00552526) {
                    pArea->m1++;
                    DAT_004be2f8 = 2;
                    DAT_004be2f9 = 3;
                    DAT_004ea16c |= 0x800;
                }
                break;
            case 2:
                break;
            }
            break;
        case 6: {
            int x;
            unsigned char f;

            if (act_atr_check(&DAT_004e8080, 1, 5, 3, 255)) {
                DAT_004f0830.queue(731, DAT_0055140f ? 3 : 0, 0);
            }
            if (FLAG1 & 0x80000000) {
                atr_on(3, 3, 255);
                atr_off(5, 4, 255);
            } else {
                atr_off(3, 3, 255);
                atr_on(5, 4, 255);
            }
            if (act_atr_check(&DAT_004e8080, 1, 5, 4, 255)) {
                DAT_004f0830.queue(730, DAT_0055140f ? 3 : 0, 0);
            }
            switch (Area.m0) {
            case 0:
                if (DAT_00552244 & 0x200) {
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
                if (item_check(&DAT_00551c00, f ? 0 : x == 1 ? 1 : 2, 136)) {
                    Area.m0 = 2;
                }
                if (act_atr_check(&DAT_004e8080, 1, 5, 1, 255)) {
                    DAT_004f0830.queue_update(-1, 255);
                    Item_mess_queue(136, 1, 3);
                }
                break;
            case 2:
                if (act_atr_check(&DAT_004e8080, 1, 5, 1, 255)) {
                    DAT_00552244 |= 0x200;
                    DAT_004f0830.queue_update(-1, 255);
                    Item_mess_queue(136, 1, 1);
                    Call_Keyopen_SE();
                    Area.m0 = 3;
                }
                break;
            case 3:
                if (DAT_004f5742 == 0) {
                    area_jump_req_set__9classAREAFUcUsUcUc(&Area, 1, 226, 1, 255);
                    Area.m0 = 4;
                }
                break;
            case 4:
            default:
                if (act_atr_check(&DAT_004e8080, 1, 5, 1, 255)) {
                    area_jump_req_set__9classAREAFUcUsUcUc(&Area, 1, 226, 1, 255);
                }
                break;
            }
            if (act_atr_check(&DAT_004e8080, 1, 5, 0, 255)) {
                DAT_004f0830.set(6, 255, 0);
            }
            break;
        }
        }
    }
}

#endif
