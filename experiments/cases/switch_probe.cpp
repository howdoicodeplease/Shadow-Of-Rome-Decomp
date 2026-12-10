typedef struct { unsigned char pad[20]; unsigned char idx; } S;
int probe(S *self, int *out)
{
    switch (self->idx) {
    case 0: out[0] = 1; break;
    case 1: out[1] = 2; break;
    case 2: out[2] = 3; break;
    case 3: out[3] = 4; break;
    case 4: out[4] = 5; break;
    case 5: out[5] = 6; break;
    case 6: out[6] = 7; break;
    case 7: out[7] = 8; break;
    }
    return 0;
}
