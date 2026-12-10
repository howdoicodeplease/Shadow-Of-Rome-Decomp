class classWEAPON;

void Wpc1_prog(classWEAPON* pWep)
{
    int* work = *(int **)(((char*)pWep + 0x384));
    if (work == 0) goto set3;
    if (*(unsigned char *)(((char*)work + 2)) == 0x17) goto clear;
    work = *(int **)(((char*)work + 0x544));
    if (work == 0) goto set2;
    if (*(signed char *)(((char*)work + 0x397)) != 2) goto set2;
clear:
    *(unsigned short *)(((char*)pWep + 6)) = *(unsigned short *)(((char*)pWep + 6)) & 0xfffd;
    return;
set2:
    *(unsigned short *)(((char*)pWep + 6)) = *(unsigned short *)(((char*)pWep + 6)) | 2;
    return;
set3:
    *(unsigned short *)(((char*)pWep + 6)) = *(unsigned short *)(((char*)pWep + 6)) | 2;
    return;
}
