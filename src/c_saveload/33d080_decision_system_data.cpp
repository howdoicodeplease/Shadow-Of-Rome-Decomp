// Recovered from c_saveload.cpp: decision_system_data at 0x33d080, 768 bytes.
// big10 clean C

#ifndef RECOVERED_DECISION_SYSTEM_DATA_CPP
#define RECOVERED_DECISION_SYSTEM_DATA_CPP

// classSAVELOAD::decision_system_data  0x33d080  (768 bytes)
// from c_saveload.cpp.  Takes the loaded system data as the live config and
// system record, keeping the console's version, region, video mode,
// language, message type and cut limit settings.

struct CONFIG_PAIR_F {
    float m0;
    float m4;
};

struct CONFIG_PAIR_I {
    int m0;
    int m4;
};

class classCONFIGDATA {
public:
    unsigned char m0;
    unsigned char m1;
    unsigned char m2;
    unsigned char m3;
    unsigned char m4;
    signed char mScr_x;             // +0x5
    signed char mScr_y;             // +0x6
    unsigned char m7;
    unsigned char m8;
    unsigned char m9;
    unsigned char ma;
    unsigned char mb;
    unsigned char mc;
    unsigned char md;
    unsigned char me;
    unsigned char mf;
    unsigned char m10;
    unsigned char m11;
    unsigned char m12;
    unsigned char m13;
    int m14;                        // +0x14
    CONFIG_PAIR_F m18;              // +0x18
    CONFIG_PAIR_I m20[192];         // +0x20
};

struct SYSTEM_RECORD {
    int m0;                         // +0x00
    CONFIG_PAIR_F m4;               // +0x04
    int mc;                         // +0x0c
    int m10;
    int m14;
    int m18;
    int m1c;
    int m20;
    float m24[3];                   // +0x24
    int m30;                        // +0x30
    float m34[2][4];                // +0x34
    float m54[2][4];                // +0x54
    int m74[91];                    // +0x74
};

struct SYSTEM_DATA {
    classCONFIGDATA mConfig;        // +0x000
    SYSTEM_RECORD mRecord;          // +0x620
    unsigned char m800;             // +0x800
    unsigned char mSlot_flag;       // +0x801
    signed char mSlot_no;           // +0x802
    unsigned char _pad_803[0x81c - 0x803];
    unsigned int mSum;              // +0x81c
    unsigned int mXor;              // +0x820
};

class classSAVELOAD {
public:
    unsigned char _pad_0[0x84];
    SYSTEM_DATA mSystem;            // +0x84
    void decision_system_data(void);
};

extern classCONFIGDATA Configdata;
extern SYSTEM_RECORD DAT_00551a20;

void classSAVELOAD::decision_system_data(void)
{
    unsigned char Version;
    unsigned char Region;
    unsigned char Freq_mode;
    unsigned char Language;
    unsigned char Mess_type;
    unsigned char Cut_limit;

    Version = Configdata.m0;
    Region = Configdata.m1;
    Freq_mode = Configdata.m2;
    Language = Configdata.m4;
    Mess_type = Configdata.mf;
    Cut_limit = Configdata.m10;
    Configdata = mSystem.mConfig;
    DAT_00551a20 = mSystem.mRecord;
    Configdata.m0 = Version;
    Configdata.m1 = Region;
    Configdata.m2 = Freq_mode;
    Configdata.m4 = Language;
    Configdata.mf = Mess_type;
    Configdata.m10 = Cut_limit;
}

#endif
