struct form_work { unsigned char pad[16]; float rad; };
struct adj_scr { unsigned char pad[28]; form_work* mpForm_work; };
void probe(adj_scr* self, float p0, int p1)
{
    form_work* work = self->mpForm_work;
    if (work != 0)
        work[p1].rad = p0;
}
