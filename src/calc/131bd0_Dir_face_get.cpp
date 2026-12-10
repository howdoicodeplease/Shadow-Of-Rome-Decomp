int Dir_face_get(int ang1, int ang2)
{
    int uVar1;
    int iVar2;

    uVar1 = (((int)(short)ang2 - (int)(short)ang1) + 0x400) & 0xfff;
    if (uVar1 < 0x800) {
        iVar2 = 0;
    }
    else if (((uVar1 - 0x400) & 0xfff) >= 0x800) {
        iVar2 = 0x400;
    }
    else {
        iVar2 = -0x400;
    }
    return (int)(iVar2 != 0);
}
