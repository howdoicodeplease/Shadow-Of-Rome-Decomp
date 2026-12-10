// Recovered from c_screfc.cpp: call_module at 0x2e29b0, 296 bytes.
// group3 clean C

#ifndef RECOVERED_CALL_MODULE_CPP
#define RECOVERED_CALL_MODULE_CPP

typedef unsigned char SCREFC_MODULE_ID;

struct SCREFC_MODULE {
    int mValid[1];
};

class classSCREFC {
public:
    unsigned char _pad_0[0x7808];
    SCREFC_MODULE *mpModule[16];   // +0x7808
    int mBuff_no;                  // +0x7848
    void call_module(SCREFC_MODULE_ID id);
};

extern "C" unsigned char begin_module(classSCREFC *, SCREFC_MODULE *);
extern "C" void zbuffer24_to_stencil(classSCREFC *);
extern "C" void zbuffer24_to_cache(classSCREFC *);
extern "C" void screen_capture(classSCREFC *);
extern "C" void rb_to_alpha(classSCREFC *);
extern "C" void debug_show_alpha(classSCREFC *, unsigned int, unsigned int, unsigned int);
extern "C" SCREFC_MODULE *end_module(classSCREFC *);
extern "C" void FUN_002e2ae0(classSCREFC *, SCREFC_MODULE *);

void classSCREFC::call_module(SCREFC_MODULE_ID id)
{
    if (!mpModule[id] || !(mpModule[id])->mValid[mBuff_no]) {
        if (!begin_module(this, mpModule[id])) {
            return;
        }
        switch (id) {
        case 0:
            zbuffer24_to_stencil(this);
            break;
        case 1:
            zbuffer24_to_cache(this);
            break;
        case 2:
            screen_capture(this);
            break;
        case 3:
            rb_to_alpha(this);
            break;
        case 4:
            debug_show_alpha(this, 0, 512, 224);
            break;
        }
        mpModule[id] = end_module(this);
    }
    FUN_002e2ae0(this, mpModule[id]);
}

#endif
