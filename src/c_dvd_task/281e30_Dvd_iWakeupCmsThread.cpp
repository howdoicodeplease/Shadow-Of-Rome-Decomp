extern "C" int ext_0010fba8(int);

void Dvd_iWakeupCmsThread()
{
    int value = *(int*)0x524650;
    if (value != 0) {
        ext_0010fba8(value);
    }
    return;
}
