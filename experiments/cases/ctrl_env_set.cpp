struct WORK_CORE;
struct EM_CONTROLLER {
    unsigned char pad[1596];
    signed char type;
    signed char chg;
    signed char pad1;
    signed char move;
    WORK_CORE *cls;
};
void probe(EM_CONTROLLER *self, int p0, WORK_CORE *p1)
{
    self->type = p0;
    self->cls = p1;
    self->chg = 1;
    if (self->type == 1)
        self->move = 0;
    else
        self->move = 1;
}
