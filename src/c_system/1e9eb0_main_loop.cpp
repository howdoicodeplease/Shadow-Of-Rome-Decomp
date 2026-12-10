// Recovered from c_system.cpp: main_loop at 0x1e9eb0, 1316 bytes.
// clean C; the four nops in the vsync wait are the compiler's short-loop padding (volatile m0, while (m0 == 0))

// classSYSTEM::main_loop at 0x1e9eb0 (c_system.cpp)
// The game's endless frame loop: waits for vsync, advances the timers,
// flips the display buffers, runs the task manager and draws the frame.

#ifndef RECOVERED_MAIN_LOOP_CPP
#define RECOVERED_MAIN_LOOP_CPP

class QWORD {
public:
    unsigned long I64[2];
};

struct REG {
    unsigned int mTag;
    unsigned int mAttr;
    unsigned long mData;
};

class classEFFANIM { public: void init(void); void trans(void); };
class classTASK { public: int status(unsigned int); void manager(void); };
class classDISPLAY_LIST { public: void trans(unsigned int); void reset(unsigned int); };
class classSNDSYS { public: void system(void); };
class classPRINT { public: void packet_init(void); void trans(void); };
class classSCREEN_EFFECT { public: void before(void); };
class classSCENE { public: void reset(unsigned int); void gm_update(void); };
class classPRIM_OT { public: void clear(void); void draw(unsigned int); void entry(void *, unsigned int); };
class classPAD { public: void main(void); int virturl_connect_check(void); };
class classMESSAGE { public: void move(void); };
class classCINESCO { public: void move(void); };

class classSYSTEM {
public:
    volatile int m0;                // +0x0
    unsigned char _pad_4[5];
    unsigned char m9;               // +0x9
    unsigned char mA;               // +0xa
    unsigned char _pad_b;
    int mC;                         // +0xc
    unsigned char _pad_10[0x20];
    int m30[5];                     // +0x30
    int m44[5];                     // +0x44
    unsigned char _pad_58[0x2128 - 0x58];
    REG *m2128;                     // +0x2128
    REG *m212c;                     // +0x212c
    unsigned char _pad_2130[0x23b0 - 0x2130];
    classDISPLAY_LIST mDisplay_list;    // +0x23b0
    unsigned char _pad_23b1[0x2bf0 - 0x23b1];
    unsigned int m2bf0;             // +0x2bf0
    unsigned int m2bf4;             // +0x2bf4
    int m2bf8;                      // +0x2bf8
    unsigned int m2bfc;             // +0x2bfc
    unsigned int m2c00;             // +0x2c00
    void main_loop(void);
    void draw_to_disp(void);
    QWORD *display_list_tag_set(QWORD *, unsigned int);
    void wbuf_swap(void);
    void set_prim_main_reg(void);
};

extern classEFFANIM DAT_00568840;
extern classTASK DAT_004bd720;
extern void (*DAT_004bd774)(void);
extern void (*DAT_004bd7b4)(void);
extern unsigned int DAT_004ec270;
extern unsigned int DAT_004ea198;
extern int DAT_00552658;
extern int DAT_004be314;
extern unsigned char DAT_00551402;
extern classSNDSYS DAT_00504cc0;
extern classPRINT DAT_004c3520;
extern classSCREEN_EFFECT DAT_004e6980;
extern classSCENE DAT_004d3610;
extern classPRIM_OT DAT_004f07f0;
extern classPRIM_OT DAT_004f0800;
extern classPRIM_OT DAT_004f0810;
extern classPRIM_OT DAT_004f0820;
extern unsigned int DAT_004ecd3c;
extern unsigned int DAT_004ecd40;
extern classPAD DAT_004bc400;
extern unsigned int DAT_004ea16c;
extern unsigned int DAT_004ea168;
extern classMESSAGE DAT_004f0830;
extern classCINESCO DAT_004b1c20 __attribute__((section(".sdata")));

extern "C" int FUN_00101848(void *);
extern "C" int sceGsSyncPath(int, int);
extern "C" void vsync_callback(void);
void Game_main(void);
void Sub_task_main(void);

static inline void *packet_alloc(unsigned int size)
{
    unsigned int p = (DAT_004ecd3c + 15) & ~15;
    unsigned int end = p + size;
    if (DAT_004ecd40 < end) {
        return 0;
    }
    DAT_004ecd3c = end;
    return (void *)p;
}

void classSYSTEM::main_loop(void)
{
    int sys_timer_add;
    QWORD tag;

    DAT_00568840.init();
    FUN_00101848((void *)vsync_callback);
    for (;;) {
        if (DAT_004bd720.status(1) != 0 && DAT_004bd774 == Game_main) {
            m2bf0 |= 1;
        } else {
            m2bf0 &= ~1;
        }
        if (DAT_004bd720.status(2) && DAT_004bd7b4 == Sub_task_main) {
            m2bf0 |= 2;
        } else {
            m2bf0 &= ~2;
        }
        DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5;
        m0 = 0;
        m9 = 1;
        mC++;
        while (m0 == 0) {
        }
        sys_timer_add = (unsigned char)!(DAT_004ea198 & 0x80000000);
        DAT_00552658++;
        DAT_004be314++;
        if (DAT_00551402 == 2 && m2bf4 % 5 == 0) {
            DAT_00552658++;
            DAT_004be314++;
        }
        m2bf8++;
        m2bf4 += sys_timer_add;
        draw_to_disp();
        mDisplay_list.trans(mA);
        mA ^= 1;
        mDisplay_list.reset(mA);
        m2bfc = mA ? 0x7a0000 : 0x918000;
        m2c00 = mA ? 0x918000 : 0xa90000;
        tag.I64[0] = 0x80000;
        tag.I64[1] = 76;
        display_list_tag_set(&tag, 13);
        tag.I64[0] |= 0xff00000000000000;
        display_list_tag_set(&tag, 12);
        wbuf_swap();
        DAT_00504cc0.system();
        DAT_004c3520.packet_init();
        DAT_004e6980.before();
        *(volatile int *)0x10003010 = 4;
        DAT_004d3610.reset(mA);
        DAT_004f07f0.clear();
        DAT_004f0800.clear();
        DAT_004f0810.clear();
        DAT_004f0820.clear();
        m2128 = (REG *)packet_alloc(128);
        m212c = (REG *)packet_alloc(32);
        DAT_004bc400.main();
        if (!(DAT_004bc400.virturl_connect_check() & 1)) {
            DAT_004ea16c |= 0x2000;
        } else {
            DAT_004ea16c &= ~0x2000;
        }
        DAT_004bd720.manager();
        if (!(DAT_004ea168 & 0x8000000)) {
            REG *pReg;

            DAT_004d3610.gm_update();
            DAT_004f0830.move();
            DAT_004b1c20.move();
            DAT_004c3520.trans();
            DAT_00568840.trans();
            set_prim_main_reg();
            DAT_004f07f0.draw(12);
            DAT_004f0810.draw(5);
            DAT_004f0820.draw(9);
            pReg = m212c;
            if (pReg) {
                pReg[0].mTag = 0x80000000;
                pReg[0].mAttr = 0x4100047;
                pReg[0].mData = 0x517fd;
                DAT_004f0800.entry(&pReg[0], 0);
                pReg[1].mTag = 0x80000000;
                pReg[1].mAttr = 0x4100048;
                pReg[1].mData = 0x5020b;
                DAT_004f0800.entry(&pReg[1], 0);
            }
            DAT_004f0800.draw(16);
            m30[0] = m44[0];
            m30[1] = m44[1];
            m30[2] = m44[2];
            m30[3] = m44[3];
            m30[4] = m44[4];
        }
        sceGsSyncPath(0, 0);
    }
}

#endif
