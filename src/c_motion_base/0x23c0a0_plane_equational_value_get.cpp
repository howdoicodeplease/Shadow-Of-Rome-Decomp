class classMOTION_BASE {
public:
    void plane_equational_value_get(float x, float y, float z);
};

void classMOTION_BASE::plane_equational_value_get(float x, float y, float z)
{
    float* self = (float*)this;
    self[0xb] = -(self[8] * x + self[9] * y + self[10] * z);
    if (self[9] != 0.0f) {
        self[9] = 1.0f / self[9];
    }
    return;
}
