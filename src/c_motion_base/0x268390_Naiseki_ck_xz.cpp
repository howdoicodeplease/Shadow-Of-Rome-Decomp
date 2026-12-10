int Naiseki_ck_xz(float* p, float* q)
{
    return *(float *)p * *(float *)(((char*)q + 8)) -
           *(float *)q * *(float *)(((char*)p + 8)) > 0.0f;
}
