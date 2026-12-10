class classEM_CTRLCODE {
public:
    unsigned int read_adr_jump(int emc_adr);
};

unsigned int classEM_CTRLCODE::read_adr_jump(int emc_adr)
{
    int iVar1;
    {
        int idx = *(char *)(*(int *)(((char*)this + 0x5c4)) + 5) * 4;
        iVar1 = idx + *(int *)(((char*)this + 0x5c4));
    }
    *(int *)(iVar1 + 0x28) = *(int *)(iVar1 + 8) + emc_adr;
    {
        int idx2 = *(char *)(*(int *)(((char*)this + 0x5c4)) + 5) * 4;
        return *(unsigned int *)(idx2 + *(int *)(((char*)this + 0x5c4)) + 0x28);
    }
}
