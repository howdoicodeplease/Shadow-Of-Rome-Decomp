class classWORK_MAN {
public:
    char* get_pl_work_adr(int idx, float (*mtx)[4]);
};

class classACT_ATR {
public:
    int hit_check(float* pos, signed short id, unsigned int flags);
};

extern classWORK_MAN DAT_004e69e0;
extern classACT_ATR DAT_004e8080;
extern int DAT_004e8090;

void hit_trg_set_call()
{
    char* p = DAT_004e69e0.get_pl_work_adr(0, 0);
    int r = DAT_004e8080.hit_check((float*)(p + 0x90),
                                   *(signed short*)(p + 0xb2), 0);
    if (r != 0) {
        DAT_004e8090 = r;
    }
}
