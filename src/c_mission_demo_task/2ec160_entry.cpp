// Recovered from c_mission_demo_task.cpp: entry at 0x2ec160, 212 bytes.
// Ten-case cut dispatcher on m0: img_entry_00/01/02, cases 3-7 all call img_entry_03, then 08/09; switch table at 0x4a0960.

#ifndef RECOVERED_ENTRY_CPP
#define RECOVERED_ENTRY_CPP

class classMISSION_DEMO_IMAGE {
public:
    unsigned char m0;
    void entry(unsigned char cut_no);
};
extern "C" void img_entry_00(classMISSION_DEMO_IMAGE *, unsigned char);
extern "C" void img_entry_01(classMISSION_DEMO_IMAGE *, unsigned char);
extern "C" void img_entry_02(classMISSION_DEMO_IMAGE *, unsigned char);
extern "C" void img_entry_03(classMISSION_DEMO_IMAGE *, unsigned char);
extern "C" void img_entry_08(classMISSION_DEMO_IMAGE *, unsigned char);
extern "C" void img_entry_09(classMISSION_DEMO_IMAGE *, unsigned char);
void classMISSION_DEMO_IMAGE::entry(unsigned char cut_no)
{
    switch (m0) {
    case 0:
        img_entry_00(this, cut_no);
        break;
    case 1:
        img_entry_01(this, cut_no);
        break;
    case 2:
        img_entry_02(this, cut_no);
        break;
    case 3:
        img_entry_03(this, cut_no);
        break;
    case 4:
        img_entry_03(this, cut_no);
        break;
    case 5:
        img_entry_03(this, cut_no);
        break;
    case 6:
        img_entry_03(this, cut_no);
        break;
    case 7:
        img_entry_03(this, cut_no);
        break;
    case 8:
        img_entry_08(this, cut_no);
        break;
    case 9:
        img_entry_09(this, cut_no);
        break;
    }
}

#endif
