// Em01_lever_check_pos_get  0x1adde0  (108 B)  from em01.cpp
// Builds the lever check position: vsub(v, p+0x90, m+0x90), normalise,
// scale by 10.0f, then vadd(v, v, m+0x90); returns 0.  The m+0x90
// arguments must be spelled as a member at offset 0x90 (m->m90): the
// cast form lets MWCC hoist the sum into s0 and is three words off.
// Verified byte-exact.

class classEMNPC_EX {
public:
    char pad[0x90];
    float m90[4];
    char rest[0x1000];
};

class classOBJ_MODEL {
public:
    char pad[0x90];
    float m90[4];
    char rest[0x1000];
};

extern "C" void vsub(float *, float *, float *);
extern "C" void vnorm(float *, float *);
extern "C" void vscale(float *, float *, float);
extern "C" void vadd(float *, float *, float *);

int Em01_lever_check_pos_get(float *v, classEMNPC_EX *p,
                               classOBJ_MODEL *m)
{
    vsub(v, p->m90, m->m90);
    vnorm(v, v);
    vscale(v, v, 10.0f);
    vadd(v, v, m->m90);
    return 0;
}
