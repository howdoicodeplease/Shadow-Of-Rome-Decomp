// Recovered from c_salvo_check.cpp: send_salvo at 0x3afe40, 364 bytes.
// Fable clean C

// classSALVO_CHECK::send_salvo at 0x3afe40, 364 bytes.

#ifndef RECOVERED_SEND_SALVO_CPP
#define RECOVERED_SEND_SALVO_CPP

class SALVO_POINT_QUE {
public:
    unsigned char id;
    unsigned char chain;
    signed char action_type;
    signed char first_atck;
    int point;
};

class classAUDIENCE {
public:
    int cheer_meter_mul(int id, float mul, unsigned char flags);
    int cheer_cnt_add(int id, int cnt, int combo, unsigned char flag);
};

class classSALVO_CHECK {
public:
    unsigned char _pad_0[0xa5c];
    SALVO_POINT_QUE mSalvo_point_que[1][64];
    short mSalvo_point_stack_num[1];
    short mSalvo_point_next_timer;
    int que_get(int prio, SALVO_POINT_QUE *pQue);
    int send_salvo(int prio);
};

extern classAUDIENCE DAT_004fe920;

inline int classSALVO_CHECK::que_get(int prio, SALVO_POINT_QUE *pQue)
{
    short *pNum;
    int i;
    short num;

    pNum = (short *)((char *)mSalvo_point_stack_num + prio * 2);
    if ((num = *pNum) == 0)
        return -1;
    *pQue = mSalvo_point_que[prio][0];
    for (i = 0; i < num - 1; i++) {
        mSalvo_point_que[prio][i] = mSalvo_point_que[prio][i + 1];
        num = *pNum;
    }
    return --*pNum;
}

int classSALVO_CHECK::send_salvo(int prio)
{
    SALVO_POINT_QUE que;
    unsigned char flag;

    flag = 0;
    if (que_get(prio, &que) < 0)
        return 0;
    if (que.action_type == 0) {
        if (que.first_atck)
            flag = 0x80;
        DAT_004fe920.cheer_cnt_add(que.id, que.point, que.chain, flag | 3);
    } else {
        DAT_004fe920.cheer_meter_mul(que.id, *(float *)&que.point, 3);
    }
    return 1;
}

#endif
