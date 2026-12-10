extern "C" void retail_Set_hit_particle__FPf(float*);

class classOM;
void om34_move(classOM* pOm)
{
    unsigned char* p = (unsigned char *)pOm;
    switch (p[0x16]) {
    case 0:
        if (p[0x1b] != 0) {
            p[0x14] = 2;
            p[0x15] = 1;
            p[0x16] = 0;
            p[0x17] = 0;
        }
        retail_Set_hit_particle__FPf((float *)(*(int *)(((char*)pOm + 0xd0)) + 0x30));
        break;
    default:
        break;
    }
    return;
}
