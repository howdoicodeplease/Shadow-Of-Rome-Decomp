extern "C" void retail_aux_trans_apply(float*, float*, float*);

class classCHARACTER {
public:
    unsigned char pad0[0x5f6];
    signed char field5f6;
    int aux_trans_check();
};

int classCHARACTER::aux_trans_check()
{
    if (field5f6 != 0) {
        retail_aux_trans_apply((float *)(((char*)this + 0x90)),
                               (float *)(((char*)this + 0x90)),
                               (float *)(((char*)this + 0x600)));
        field5f6 = 0;
        return 1;
    }
    return 0;
}
