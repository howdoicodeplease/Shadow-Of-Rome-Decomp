extern "C" void retail_efc1301_rain_hit__10classEFC13Fv(void*);
extern "C" void retail_efc1300_rain__10classEFC13Fv(void*);

class classEFFECT;
void Efc13(classEFFECT* pEfc)
{
    unsigned char state = *(unsigned char *)(((char*)pEfc + 3));
    if (state != 1) {
        switch (state) {
        case 0:
            retail_efc1300_rain__10classEFC13Fv((void*)(pEfc));
            break;
        }
        goto Lend;
    }
    retail_efc1301_rain_hit__10classEFC13Fv((void*)(pEfc));
Lend:
    return;
}
