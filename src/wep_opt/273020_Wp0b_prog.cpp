extern "C" void retail_wp0b_prog_hold__FP11classWEAPON(void*);
extern "C" void retail_wp0b_prog_fall__FP11classWEAPON(void*);

class classWEAPON;
void Wp0b_prog(classWEAPON* pWep)
{
    signed char state = *(unsigned char *)(((char*)pWep + 0x399));
    if (state != 8) {
        switch (state) {
        case 6:
            retail_wp0b_prog_fall__FP11classWEAPON((void*)(pWep));
            break;
        }
        goto Lend;
    }
    retail_wp0b_prog_hold__FP11classWEAPON((void*)(pWep));
Lend:
    return;
}
