extern "C" int retail_area_jump_req_set__9classAREAFUcUsUcUc(void*, int, int, int, int);
extern "C" void retail_se_call__FUiUiPfUiScUc(int, int, void*, int, int, int);
extern "C" void retail_pl_change__13classSAVEDATAFUcUc(void*, int, int);
extern unsigned char DAT_00551c00;

class classAREA;
void area014_prog(classAREA* pArea, int rno)
{
    if (rno == 0) {
        retail_se_call__FUiUiPfUiScUc((int)(0x200c00), (int)(0x140), (void*)0, (int)(0), (int)(0), (int)(0));
        *(unsigned int*)0x4ea16c = *(unsigned int*)0x4ea16c | 8;
    }
    else {
        switch (*(short*)0x4be2e0) {
        case 1:
            if (*(unsigned char*)0x552527 != '\0') {
                *(signed char*)0x552527 = '\0';
                retail_pl_change__13classSAVEDATAFUcUc((void*)(&DAT_00551c00), (int)(0), (int)(0));
                retail_area_jump_req_set__9classAREAFUcUsUcUc((void*)(pArea), (int)(1), (int)(0x81), (int)(0), (int)(0xff));
            }
            break;
        }
    }
    return;
}
