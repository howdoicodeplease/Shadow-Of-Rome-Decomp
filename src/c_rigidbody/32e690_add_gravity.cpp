class classRIGIDBODY {
public:
    float m0;
    char pad0[0x20 - 4];
    float m20[4];
    char pad1[0xa0 - 0x30];
    float m0a0[4];
    float m0b0[4];

    void add_gravity();
};

extern "C" void func_103238(float *, float *, float *);
extern "C" void func_103078(float *, float *, float *);
extern "C" void func_103220(float *, float *, float *);

void classRIGIDBODY::add_gravity()
{
    float work[4] = {0, 0, 0, 0};
    work[1] = 0.8f * (-9.8f * m0);
    float tmp[4];
    func_103238(tmp, m20, m20);
    func_103078(tmp, tmp, work);
    func_103220(m0a0, m0a0, work);
    func_103220(m0b0, m0b0, tmp);
}
