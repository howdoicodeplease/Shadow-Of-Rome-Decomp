// Recovered from c_shadow.cpp: draw at 0x3c1a80, 256 bytes.
// classSHADOW::draw

#ifndef RECOVERED_DRAW_CPP
#define RECOVERED_DRAW_CPP

// classSHADOW::draw  0x3c1a80  (256 bytes)
// Draws the shadow panel, planner and reflection passes when enabled, then
// a shadow map for every model work of type 3 or 4.

struct SHADOW_MODEL_WORK {
    unsigned int mType;             // +0x0
    unsigned char _pad_4[0x40 - 4];
};

extern unsigned int DAT_004ea1a4;

class classSHADOW {
public:
    SHADOW_MODEL_WORK mWork[128];   // +0x0
    unsigned int mModel_num;        // +0x2000
    unsigned char _pad_2004[8];
    unsigned char mPanel_flag;      // +0x200c
    unsigned char mPlanner_flag;    // +0x200d
    unsigned char mMap_flag;        // +0x200e
    unsigned char mReflect_flag;    // +0x200f
    void draw();
    void shadowpanel_draw();
    void shadowplanner_draw();
    void shadowreflect_draw();
    void shadowmap_draw(SHADOW_MODEL_WORK *pWork);
};

void classSHADOW::draw()
{
    unsigned int model;

    if (DAT_004ea1a4 & 0x8000)
        return;
    if (mPanel_flag)
        shadowpanel_draw();
    if (mPlanner_flag)
        shadowplanner_draw();
    if (mReflect_flag)
        shadowreflect_draw();
    if (mMap_flag) {
        for (model = 0; model < mModel_num; model++) {
            switch (mWork[model].mType) {
            case 3:
            case 4:
                shadowmap_draw(&mWork[model]);
                break;
            case 5:
                break;
            }
        }
    }
}

#endif
