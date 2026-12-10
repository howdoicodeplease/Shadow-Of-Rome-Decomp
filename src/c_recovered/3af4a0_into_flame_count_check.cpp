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
    int into_flame_count_check();
};

int classSALVO_CHECK::into_flame_count_check()
{
    SALVO_TAIL* s = (SALVO_TAIL*)this;
    if (s->into_flame < 1) {
        s->into_flame_count = 0;
        s->into_flame = 0x14;
    }
    else if (s->into_flame_count < 0x7f) {
        s->into_flame_count = s->into_flame_count + 1;
    }
    return (int)s->into_flame_count;
}
