void Suspicion_Gauge_On(unsigned int timer)
{
    *(short*)0x5039be = (short)((timer * 0x74) / 600);
    if (0x74 < *(short*)0x5039be) {
        *(short*)0x5039be = 0x74;
    }
    if (*(short*)0x5039be < 1) {
        *(short*)0x5039be = 0x80;
    }
    return;
}
