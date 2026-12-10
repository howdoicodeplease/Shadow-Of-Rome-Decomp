struct MODEL_DATA {
    float m0;
    float m1;
    float m2;
};

class classMODEL_BASE {
public:
    unsigned char pad[0x124];
    MODEL_DATA* mpLoad_model;
    void model_scale();
};

void classMODEL_BASE::model_scale()
{
    *(float *)((char*)this + 0x100) = mpLoad_model->m0;
    *(float *)((char*)this + 0x104) = mpLoad_model->m1;
    *(float *)((char*)this + 0x108) = mpLoad_model->m2;
    *(float *)((char*)this + 0x10c) = 1.0f;
    *(float *)((char*)this + 0x110) = 1.0f / mpLoad_model->m0;
    *(float *)((char*)this + 0x114) = 1.0f / mpLoad_model->m1;
    *(float *)((char*)this + 0x118) = 1.0f / mpLoad_model->m2;
    *(float *)((char*)this + 0x11c) = 1.0f;
}
