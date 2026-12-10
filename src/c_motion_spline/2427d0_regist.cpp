struct MOTION_SPLINE_DATA {
    char pad0[0x2dc];
    int flags;
    int value;
    char pad1[0x2f8 - 0x2e4];
    int check;
    char pad2[0x330 - 0x2fc];
};

class classMOTION_SPLINE {
public:
    char pad0[0x1d0];
    MOTION_SPLINE_DATA* m1d0;
    char pad1[0x1f8 - 0x1d4];
    signed char m1f8[4];
    int regist(unsigned int idx);
};

int classMOTION_SPLINE::regist(unsigned int idx)
{
    int i = m1f8[idx & 3];
    MOTION_SPLINE_DATA* p;
    if (i < 0) {
        p = 0;
    }
    else {
        p = &((MOTION_SPLINE_DATA *)m1d0)[i];
    }
    if (p == 0) {
        return 16;
    }
    p->flags |= 8;
    if ((p->flags & 0x10) != 0 && p->check == 0x100) {
        return p->value & 3;
    }
    return p->value;
}
