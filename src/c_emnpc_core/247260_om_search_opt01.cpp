extern "C" unsigned long Emc_condition_convert__FUli(unsigned long, int);

class classEMNPC_CORE;
class classOM {
public:
    unsigned char pad[0x20];
    unsigned long m20;
    unsigned long m28;
};

int om_search_opt01(classEMNPC_CORE* self, classOM* om, unsigned long opt)
{
    unsigned long cond = Emc_condition_convert__FUli(om->m20 | om->m28, 0);
    return (cond & opt) != 0;
}
