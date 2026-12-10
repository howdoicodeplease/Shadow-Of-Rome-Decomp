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
    int domino_count_check();
};

int classSALVO_CHECK::domino_count_check()
{
    SALVO_TAIL* s = (SALVO_TAIL*)this;
    if (s->domino < 1) {
        s->domino_count = 0;
        s->domino = 10;
    }
    else if (s->domino_count < 0x7f) {
        s->domino_count = s->domino_count + 1;
    }
    return (int)s->domino_count;
}
