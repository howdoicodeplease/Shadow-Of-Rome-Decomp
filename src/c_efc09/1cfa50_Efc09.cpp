extern "C" void retail_efc0901_halbert__10classEFC09Fv(void*);
extern "C" void retail_efc0900_sand_smoke__10classEFC09Fv(void*);

class classEFFECT;
void Efc09(classEFFECT* pEfc)
{
    unsigned char state = *(unsigned char *)(((char*)pEfc + 3));
    if (state != 1) {
        switch (state) {
        case 0:
            retail_efc0900_sand_smoke__10classEFC09Fv((void*)(pEfc));
            break;
        }
        goto Lend;
    }
    retail_efc0901_halbert__10classEFC09Fv((void*)(pEfc));
Lend:
    return;
}
