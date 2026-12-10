// Recovered from c_sub_task.cpp: exec at 0x2ee2a0, 864 bytes.
// c_sub_task; DAT_004ea16c tests through an int flag local read after ret = 0 (puts the shared load in v0 so the return-0 moves stay in the b delay slots), ret = 1 after the mfbd/mfbc/mfbe stores

// classSUB_TASK::exec at 0x2ee2a0 (c_sub_task.cpp)
// Asks to open a sub screen of the given type. Refuses (returns 0) while
// the game state, pad, scenario, player or message queue forbids it;
// otherwise marks the sub screen active and starts its task.

#ifndef RECOVERED_EXEC_CPP
#define RECOVERED_EXEC_CPP

class classCHARACTER {
public:
    int pause_able_check();
    int map_able_check();
};

class classPLAYER : public classCHARACTER {
};

class classWORK_MAN {
public:
    classPLAYER *get_pl_work_adr(int, float (*)[4]);
};

class classTASK {
public:
    int status(unsigned int);
    void execute(unsigned char, void *);
};

class classMESSAGE {
public:
    void queue_update(short, unsigned char);
};

class classSUB_TASK {
public:
    unsigned char m0;
    unsigned char m1;
    unsigned char m2;
    unsigned char m3;
    unsigned char _pad_4[4024];
    unsigned char mfbc;         // +0xfbc
    unsigned char mfbd;         // +0xfbd
    unsigned char mfbe;         // +0xfbe
    int exec(unsigned char type);
};

extern classWORK_MAN DAT_004e69e0;
extern classTASK DAT_004bd720;
extern classMESSAGE DAT_004f0830;
extern unsigned int DAT_004ea16c;
extern unsigned int DAT_004ea170;
extern unsigned int DAT_004ca170;
extern unsigned int DAT_004bd2ec;
extern unsigned int DAT_004ecd30;
extern unsigned char DAT_004ea134;
extern int DAT_0055583c;
extern void *DAT_005510f4;
extern unsigned char DAT_00503a15;
extern short DAT_004f5742;
extern unsigned char DAT_004f5732;

void Sub_task_main();

int classSUB_TASK::exec(unsigned char type)
{
    classPLAYER *pPl;
    int ret;
    int flag;

    pPl = DAT_004e69e0.get_pl_work_adr(0, 0);
    ret = 0;
    flag = DAT_004ea16c;
    if (flag & 0x2000000) return 0;
    if (flag & 0x40000000) return 0;
    if (DAT_004ea170 & 0x800000) return 0;
    if ((flag & 0x800) && type != 6 && type != 1) return 0;
    if (flag & 0x20000000) return 0;
    if ((DAT_004bd2ec & 0xf09) == 0xf09) return 0;
    if (DAT_004ca170 & 0xffe98000) return 0;
    if (flag & 4) return 0;
    if (type == 3 && !DAT_0055583c) return 0;
    if (type == 0 && !DAT_005510f4) return 0;
    if ((DAT_004ecd30 & 1) && (DAT_004ea134 & 6)) return 0;
    if ((type == 7 || type == 3) && DAT_00503a15) return 0;
    if (pPl) {
        if (type == 7 && pPl->pause_able_check()) return 0;
        if (type == 3 && pPl->map_able_check()) return 0;
    }
    if (DAT_004f5742 > 0) {
        if (DAT_004f5732 & 0x80) return 0;
        if (type != 3) {
            if (DAT_004f5732 & 0x48) return 0;
            DAT_004f0830.queue_update(-1, 255);
        } else {
            if (DAT_004f5732 & 0x48) return 0;
        }
    }
    if (!(DAT_004ea170 & 0xffff8000) && !DAT_004bd720.status(2)) {
        DAT_004ea16c |= 0x8000000;
        DAT_004ea16c &= ~0x40000;
        mfbd = 255;
        mfbc = type;
        mfbe = 0;
        ret = 1;
        DAT_004bd720.execute(2, (void *)Sub_task_main);
    }
    return ret;
}

#endif
