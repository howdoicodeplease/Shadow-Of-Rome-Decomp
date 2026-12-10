extern "C" void retail_efc0000_particle__19classEFC00_PARTICLEFv(void*);

class classEFFECT;
void Efc00(classEFFECT* pEfc)
{
    unsigned char c = *(unsigned char *)(((char*)pEfc + 3));
    if (c == 3) return;
    if (c == 2) return;
    if (c == 1) return;
    switch (c) {
    case 0:
        retail_efc0000_particle__19classEFC00_PARTICLEFv((void*)(pEfc));
        break;
    default:
        break;
    }
    return;
}
