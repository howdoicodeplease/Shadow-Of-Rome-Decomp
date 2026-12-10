// Recovered from c_mission_demo_task.cpp: move at 0x2ec240, 212 bytes.
// Ten-case cut dispatcher on m0: img_move_00..09; switch table at 0x4a0990.

#ifndef RECOVERED_MOVE_CPP
#define RECOVERED_MOVE_CPP

class classMISSION_DEMO_IMAGE {
public:
    unsigned char m0;
    void move(unsigned char cut_no);
};
extern "C" void img_move_00(classMISSION_DEMO_IMAGE *, unsigned char);
extern "C" void img_move_01(classMISSION_DEMO_IMAGE *, unsigned char);
extern "C" void img_move_02(classMISSION_DEMO_IMAGE *, unsigned char);
extern "C" void img_move_03(classMISSION_DEMO_IMAGE *, unsigned char);
extern "C" void img_move_04(classMISSION_DEMO_IMAGE *, unsigned char);
extern "C" void img_move_05(classMISSION_DEMO_IMAGE *, unsigned char);
extern "C" void img_move_06(classMISSION_DEMO_IMAGE *, unsigned char);
extern "C" void img_move_07(classMISSION_DEMO_IMAGE *, unsigned char);
extern "C" void img_move_08(classMISSION_DEMO_IMAGE *, unsigned char);
extern "C" void img_move_09(classMISSION_DEMO_IMAGE *, unsigned char);
void classMISSION_DEMO_IMAGE::move(unsigned char cut_no)
{
    switch (m0) {
    case 0:
        img_move_00(this, cut_no);
        break;
    case 1:
        img_move_01(this, cut_no);
        break;
    case 2:
        img_move_02(this, cut_no);
        break;
    case 3:
        img_move_03(this, cut_no);
        break;
    case 4:
        img_move_04(this, cut_no);
        break;
    case 5:
        img_move_05(this, cut_no);
        break;
    case 6:
        img_move_06(this, cut_no);
        break;
    case 7:
        img_move_07(this, cut_no);
        break;
    case 8:
        img_move_08(this, cut_no);
        break;
    case 9:
        img_move_09(this, cut_no);
        break;
    }
}

#endif
