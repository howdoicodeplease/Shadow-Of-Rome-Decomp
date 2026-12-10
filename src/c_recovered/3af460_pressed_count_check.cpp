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
    int pressed_count_check();
};

int classSALVO_CHECK::pressed_count_check()
{
    SALVO_TAIL* s = (SALVO_TAIL*)this;
    if (s->pressed < 1) {
        s->pressed_count = 0;
        s->pressed = 0x14;
    }
    else if (s->pressed_count < 0x7f) {
        s->pressed_count = s->pressed_count + 1;
    }
    return (int)s->pressed_count;
}
