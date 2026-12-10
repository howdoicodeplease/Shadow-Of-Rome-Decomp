struct SALVO_TAIL {
    char pad[0x722];
    signed char lift_off;
    signed char lift_off_count;
    signed char into_flame;
    signed char into_flame_count;
    signed char pressed;
    signed char pressed_count;
    char pad2[2];
    signed char domino;
    signed char domino_count;
};

class classSALVO_CHECK {
public:
    int lift_off_count_check();
};

int classSALVO_CHECK::lift_off_count_check()
{
    SALVO_TAIL* s = (SALVO_TAIL*)this;
    if (s->lift_off < 1) {
        s->lift_off_count = 0;
        s->lift_off = 10;
    }
    else if (s->lift_off_count < 0x7f) {
        s->lift_off_count = s->lift_off_count + 1;
    }
    return (int)s->lift_off_count;
}
