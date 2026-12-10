extern "C" void retail_efc1601_move__10classEFC16Fv(void*);
extern "C" void retail_efc1600_move__10classEFC16Fv(void*);

class classEFFECT;
void Efc16(classEFFECT* pEfc)
{
    unsigned char state = *(unsigned char *)(((char*)pEfc + 3));
    if (state != 1) {
        switch (state) {
        case 0:
            retail_efc1600_move__10classEFC16Fv((void*)(pEfc));
            break;
        }
        goto Lend;
    }
    retail_efc1601_move__10classEFC16Fv((void*)(pEfc));
Lend:
    return;
}
