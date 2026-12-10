class classEMNPC_EX;
void em09_move(classEMNPC_EX* pEm)
{
    if ((*(unsigned long *)(((char*)pEm + 0x30)) & 0x80) == 0) {
        if (*(int *)(((char*)pEm + 0x51c)) != 0) {
            *(unsigned char *)(((char*)pEm + 0x48e)) = 1;
        }
        else {
            *(unsigned char *)(((char*)pEm + 0x48e)) = 0;
        }
    }
    return;
}
