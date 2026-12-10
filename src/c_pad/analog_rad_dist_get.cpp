extern "C" int FUN_0012cad0(void *, int, char *);

extern "C" int analog_rad_dist_get(char *self, int a1, int index)
{
    int value = *(int *)(self + index * 60 + 3876);
    return FUN_0012cad0(self, a1, self + value * 508 + 1280);
}
