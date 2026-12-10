// level_disp_move  0x208ac0  (180 B)  from cockpit.cpp
// If the display state halfword +0x4434 has no 0xf000 bits and arg2 is
// non-zero, store the move target +0x444c; type 7 (low byte) also sets
// +0x4440 and the +0x4471 digit bucket (20/10/0 for <100/<1000/else),
// then +0x443c/+0x4444 become 300.  Copies the mode byte from 0x4ff574
// into +0x4496 and arg4 into +0x4450.  Always stores arg1/arg3/arg5 into
// +0x4458/+0x4454/+0x4448 and returns 0.  Verified byte-exact.

extern unsigned char DAT_004ff574;

class classCOCKPIT {
public:
    char pad0[0x4434];
    unsigned short m4434;
    char pad1[6];
    int m443c;
    int m4440;
    int m4444;
    int m4448;
    int m444c;
    int m4450;
    int m4454;
    int m4458;
    char pad2[0x4471 - 0x445c];
    signed char m4471;
    char pad3[0x4496 - 0x4472];
    unsigned char m4496;
    int level_disp_move(int, int, int, int, int);
};

int classCOCKPIT::level_disp_move(int a1, int a2, int a3, int a4, int a5)
{
    if ((m4434 & 0xf000) == 0 && a2 != 0) {
        m444c = a2;
        if (*(unsigned char *)((char *)this + 0x4434) == 7) {
            m4440 = 300;
            if (m444c != 0) {
                if (m444c < 100)
                    m4471 = 20;
                else if (m444c < 1000)
                    m4471 = 10;
                else
                    m4471 = 0;
            }
            m443c = 300;
            m4444 = 300;
        } else {
            m443c = 300;
            m4444 = 300;
        }
        m4496 = DAT_004ff574;
        m4450 = a4;
    }
    m4458 = a1;
    m4454 = a3;
    m4448 = a5;
    return 0;
}
