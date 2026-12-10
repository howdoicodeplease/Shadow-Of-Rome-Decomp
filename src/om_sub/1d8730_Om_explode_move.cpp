// Recovered from om_sub.cpp: Om_explode_move at 0x1d8730, 1720 bytes.
// fable2 clean C

// Recovered from om_common.cpp: Om_explode_move at 0x1d8730, 1720 bytes.
// Moves the joints of an exploded object: each piece falls with its own
// speed and gravity, bounces on the floor found under it, spins while in
// the air and settles its rotation once it rests. When nothing moves any
// more the whole model fades out. Returns the number of pieces still busy.

#ifndef RECOVERED_OM_EXPLODE_MOVE_CPP
#define RECOVERED_OM_EXPLODE_MOVE_CPP

class classADJ_SCR_LINE;

struct _JNT_WK {
    unsigned char _pad_0[0x30];
    float pos[4];                  // +0x30
    unsigned char _pad_40[0xc0 - 0x40];
    short rot[4];                  // +0xc0
    unsigned char _pad_c8[0xe0 - 0xc8];
};

class classMODEL {
public:
    unsigned char _pad_0[0x40];
    float mPos[4];                 // +0x40
    unsigned char _pad_50[0x6a - 0x50];
    unsigned short mJnt_num;       // +0x6a
    unsigned char _pad_6c[0x80 - 0x6c];
    _JNT_WK *mpJnt;                // +0x80
};

// pfWork holds 8 floats per joint: speed xyz, gravity, flag bits, floor height.

extern classADJ_SCR_LINE DAT_004bd960;
extern unsigned int DAT_004ecd34;

extern "C" int floor_check_pos(classADJ_SCR_LINE *, float *, float *);
extern "C" int Dir_move_diff(short *, short, short, int);
extern "C" void set_parts_all_semi(classMODEL *, unsigned long, unsigned int);

#define WK_FLAG (*(unsigned int *)&pfWork[4])
#define ROT_TYPE(f) (((f) & 0x30000) >> 16)
#define BOUND_GET(f) ((((f) & 0xc0000) >> 18) & 3)
#define BOUND_SET(f, n) ((f) &= 0xfff3ffff, (f) |= ((((n) & 3) << 18) | 1))
#define ROTSPD_GET(f) ((((f) & 0xf00000) >> 20) & 0xf)
#define ROTSPD_SET(f, n) ((f) &= 0xff0fffff, (f) |= ((((n) & 0xf) << 20) | 2))
#define TIME_GET(f) (((f) & 0xff000000) >> 24)
#define TIME_SET(f, n) ((f) &= 0x00ffffff, (f) |= ((((n) & 0xff) << 24) | 0xc0))

int Om_explode_move(classMODEL *pMod, float *pfWork, unsigned int jnt_stt, unsigned int jnt_num)
{
    _JNT_WK *pJnt;
    float gravity;
    int i;
    int cnt;
    unsigned int flag;
    unsigned int time;
    short rot_x;
    short rot_y;
    float height;
    int sys_timer_trg;
    short dir;
    short div;
    unsigned int n;
    unsigned int spd;

    cnt = 0;
    if (pMod == 0) {
        return 0;
    }
    if (pfWork == 0) {
        return 0;
    }
    if (jnt_stt >= pMod->mJnt_num) {
        jnt_stt = pMod->mJnt_num;
    }
    if (jnt_stt + jnt_num > pMod->mJnt_num) {
        jnt_num = pMod->mJnt_num - jnt_stt;
    }
    pJnt = &pMod->mpJnt[jnt_stt];
    for (i = 0; i < jnt_num; i++, pJnt++, pfWork += 8) {
        flag = WK_FLAG;
        gravity = pfWork[3];
        if ((flag & 1) && i == DAT_004ecd34 % jnt_num) {
            if (flag & 0x300) {
                pJnt->pos[0] += pMod->mPos[0];
                pJnt->pos[1] += pMod->mPos[1];
                pJnt->pos[2] += pMod->mPos[2];
                pJnt->pos[1] += 30.0f;
                floor_check_pos(&DAT_004bd960, pJnt->pos, &height);
                pfWork[5] = height - pMod->mPos[1];
                if (flag & 0x400) {
                    if (pfWork[5] > 0.0f) {
                        pfWork[5] = 0.0f;
                    }
                }
                pJnt->pos[1] -= 30.0f;
                pJnt->pos[0] -= pMod->mPos[0];
                pJnt->pos[1] -= pMod->mPos[1];
                pJnt->pos[2] -= pMod->mPos[2];
            } else {
                pJnt->pos[1] += 30.0f;
                floor_check_pos(&DAT_004bd960, pJnt->pos, &height);
                pJnt->pos[1] -= 30.0f;
                pfWork[5] = height;
                if (flag & 0x400) {
                    if (pfWork[5] > pMod->mPos[1]) {
                        pfWork[5] = pMod->mPos[1];
                    }
                }
            }
        }
        if (pJnt->pos[1] > pfWork[5]) {
            pfWork[1] += gravity;
            pJnt->pos[0] += pfWork[0];
            pJnt->pos[1] += pfWork[1];
            pJnt->pos[2] += pfWork[2];
            pJnt->pos[3] = 1.0f;
            if (flag & 2) {
                rot_x = 64.0f * pfWork[0];
                div = 16 - ((flag >> 20) & 0xf);
                rot_x /= div;
                rot_y = 64.0f * pfWork[1];
                rot_y /= div;
                switch (ROT_TYPE(flag)) {
                case 0:
                case 1:
                    pJnt->rot[0] += rot_x;
                    pJnt->rot[1] += rot_y;
                    pJnt->rot[0] &= 0xfff;
                    pJnt->rot[1] &= 0xfff;
                    break;
                case 2:
                    pJnt->rot[2] += rot_x;
                    pJnt->rot[1] += rot_y;
                    pJnt->rot[2] &= 0xfff;
                    pJnt->rot[1] &= 0xfff;
                    break;
                }
            }
            cnt++;
        } else {
            if (flag & 1) {
                n = BOUND_GET(flag);
                if (n != 0) {
                    pJnt->pos[1] = pfWork[5] - pfWork[1];
                    pfWork[1] = pfWork[1] * -0.5f;
                    n--;
                    BOUND_SET(flag, n);
                    if (flag & 2) {
                        spd = ROTSPD_GET(flag);
                        if (spd > 2) {
                            spd >>= 1;
                            ROTSPD_SET(flag, spd);
                        }
                    }
                } else {
                    flag &= 0xfff3fffe;
                }
                WK_FLAG = flag;
                cnt++;
            }
            if (flag & 8) {
                switch (ROT_TYPE(flag)) {
                case 0:
                    if (pJnt->rot[0] < 2048) {
                        dir = 1024;
                    } else {
                        dir = 3072;
                    }
                    if (!Dir_move_diff(&pJnt->rot[0], dir, 48, 8)) {
                        WK_FLAG = flag & ~8;
                    }
                    break;
                case 1:
                    if (pJnt->rot[0] > 1024 && pJnt->rot[0] < 3072) {
                        dir = 2048;
                    } else {
                        dir = 0;
                    }
                    if (!Dir_move_diff(&pJnt->rot[0], dir, 48, 8)) {
                        WK_FLAG = flag & ~8;
                    }
                    break;
                case 2:
                    if (pJnt->rot[2] < 2048) {
                        dir = 1024;
                    } else {
                        dir = 3072;
                    }
                    if (!Dir_move_diff(&pJnt->rot[2], dir, 48, 8)) {
                        WK_FLAG = flag & ~8;
                    }
                    break;
                }
                cnt++;
            }
        }
    }
    if (cnt == 0) {
        sys_timer_trg = DAT_004ecd34 & 0x1f;
        pfWork -= jnt_num * 8;
        flag = WK_FLAG;
        if (flag & 0x40) {
            if (flag & 0x80) {
                time = TIME_GET(flag);
                if (time != 0) {
                    if (sys_timer_trg == 0) {
                        TIME_SET(flag, time - 1);
                    }
                } else {
                    TIME_SET(flag, 0x7f);
                    flag &= ~0x80;
                }
            } else {
                time = TIME_GET(flag) & 0xff;
                if (time != 0) {
                    set_parts_all_semi(pMod, ((unsigned long)(time - 1) << 32) | 100, 32);
                    TIME_SET(flag, time - 1);
                    flag &= ~0x80;
                } else {
                    flag &= ~0x40;
                }
            }
            WK_FLAG = flag;
            cnt++;
        }
    }
    return cnt;
}

#endif
