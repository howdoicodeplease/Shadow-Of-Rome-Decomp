extern "C" void retail_efc0d01_cloud_piece__10classEFC0DFv(void*);
extern "C" void retail_efc0d00_cloud_generator00__10classEFC0DFv(void*);

class classEFFECT;
void Efc0d(classEFFECT* pEfc)
{
    unsigned char state = *(unsigned char *)(((char*)pEfc + 3));
    if (state != 1) {
        switch (state) {
        case 0:
            retail_efc0d00_cloud_generator00__10classEFC0DFv((void*)(pEfc));
            break;
        }
        goto Lend;
    }
    retail_efc0d01_cloud_piece__10classEFC0DFv((void*)(pEfc));
Lend:
    return;
}
