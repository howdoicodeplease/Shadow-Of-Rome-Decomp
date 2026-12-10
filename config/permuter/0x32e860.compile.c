typedef float FVEC[4] __attribute__((aligned(16)));
typedef float FMAT[4][4] __attribute__((aligned(16)));

struct classRIGIDBODY {
    float mass;
    float pad[3];
    float inertia[4];
};

void set_posture__14classRIGIDBODYFPfPA4_f(struct classRIGIDBODY* self, float* pos, float (*rot)[4]);

void init__14classRIGIDBODYFv(struct classRIGIDBODY* self)
{
    float inertia_value;
    self->mass = 294.52432250976562f;
    inertia_value = 0.4f * (0.5f * (self->mass * 0.5f));
    self->inertia[0] = inertia_value;
    self->inertia[1] = inertia_value;
    self->inertia[2] = inertia_value;
    self->inertia[3] = 0.0f;
    {
        FVEC pos = { 0.0f, 0.0f, 0.0f, 1.0f };
        FMAT rot = {
            { 1.0f, 0.0f, 0.0f, 0.0f },
            { 0.0f, 1.0f, 0.0f, 0.0f },
            { 0.0f, 0.0f, 1.0f, 0.0f },
            { 0.0f, 0.0f, 0.0f, 1.0f },
        };
        set_posture__14classRIGIDBODYFPfPA4_f(self, pos, rot);
    }
}
