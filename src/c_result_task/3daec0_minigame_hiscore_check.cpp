// Recovered from c_result_task.cpp: minigame_hiscore_check at 0x3daec0, 440 bytes.
// Fable clean C, #pragma opt_propagation off (group2 draft)

// classRESULT_TASK::minigame_hiscore_check at 0x3daec0, 440 bytes.

#ifndef RECOVERED_MINIGAME_HISCORE_CHECK_CPP
#define RECOVERED_MINIGAME_HISCORE_CHECK_CPP

class classRESULT_TASK {
public:
    unsigned int minigame_hiscore_check(void);
};

extern unsigned char DAT_004be318;
extern unsigned int DAT_004be31c;
extern int DAT_004be324;
extern int DAT_004be328;
extern int DAT_004be32c;
extern int DAT_004be330;
extern int DAT_004be334;
extern unsigned int DAT_00551a2c;
extern int DAT_00551a30;
extern int DAT_00551a34;
extern int DAT_00551a38;
extern int DAT_00551a3c;
extern int DAT_00551a40;

#pragma opt_propagation off
unsigned int classRESULT_TASK::minigame_hiscore_check(void)
{
    unsigned int ret;

    ret = 0;
    switch (DAT_004be318) {
    case 1:
        if ((DAT_00551a2c == 0 && DAT_004be31c != 0) || DAT_00551a2c < DAT_004be31c) {
            DAT_00551a2c = DAT_004be31c;
            ret = 1;
        }
        break;
    case 3:
        if ((DAT_00551a34 == 0 && DAT_004be32c != 0) || DAT_00551a34 < DAT_004be32c) {
            DAT_00551a34 = DAT_004be32c;
            ret = 1;
        }
        break;
    case 2:
        if (DAT_00551a30 == 0 || DAT_004be328 < DAT_00551a30) {
            ret = 1;
            DAT_00551a30 = DAT_004be328;
        }
        break;
    case 4:
        if (DAT_00551a38 == 0 || DAT_004be324 < DAT_00551a38) {
            ret = 1;
            DAT_00551a38 = DAT_004be324;
        }
        break;
    case 5:
        if (DAT_00551a40 == 0 || DAT_00551a3c < DAT_004be330 ||
            (DAT_00551a3c == DAT_004be330 && DAT_004be334 < DAT_00551a40)) {
            ret = 1;
            DAT_00551a3c = DAT_004be330;
            DAT_00551a40 = DAT_004be334;
        }
        break;
    }
    return ret;
}

#pragma opt_propagation reset

#endif
