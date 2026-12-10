class classOM;
void omfe_move(classOM* pOm)
{
    unsigned char* p = (unsigned char *)pOm;
    switch (p[0x15]) {
    case 0:
        break;
    case 1:
        break;
    case 2:
        p[0x14] = 2;
        p[0x15] = 1;
        p[0x16] = 0;
        p[0x17] = 0;
        break;
    }
    return;
}
