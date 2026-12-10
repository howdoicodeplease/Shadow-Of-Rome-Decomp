class classOM;
void om0f_move(classOM* pOm)
{
    switch (*(unsigned char *)(((char*)pOm + 0x16))) {
    case 0:
        if ((*(unsigned short *)(((char*)pOm + 6)) & 2) != 0) {
            *(unsigned char *)(((char*)pOm + 0x1b)) =
                *(unsigned char *)(((char*)pOm + 0x1b)) & 0xfd;
        }
        else {
            *(unsigned char *)(((char*)pOm + 0x1b)) = 2;
        }
        break;
    default:
        break;
    }
    *(short *)(((char*)pOm + 0x270)) = *(short *)(((char*)pOm + 0x270)) + 1;
    return;
}
