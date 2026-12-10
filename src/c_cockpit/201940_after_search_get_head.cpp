// Recovered from c_cockpit.cpp: after_search_get_head at 0x201940, 188 bytes.

#ifndef RECOVERED_AFTER_SEARCH_GET_HEAD_CPP
#define RECOVERED_AFTER_SEARCH_GET_HEAD_CPP

extern char head_slot[];
extern char flags_slot[];
extern unsigned char g_addr_4e69e0[];
extern signed char g_addr_4ff879[];
extern "C" int retail_Pl_equip_exchange_param_set__FP11classPLAYERP11classWEAPON(void*, void*);
extern "C" void* retail_get_pl_work_adr__13classWORK_MANFiPA4_f(void*, int, void*);
extern "C" void retail_helmet_steal_req__15classEMNPC_COREFv(void*);

void after_search_get_head()
{
    void* player = retail_get_pl_work_adr__13classWORK_MANFiPA4_f(g_addr_4e69e0, 0, 0);
    if (player != 0) {
        int offset = g_addr_4ff879[0] * 0x10;
        char* head = *(char**)(head_slot + offset);
        if (head != 0 && (*(unsigned int*)(flags_slot + offset) & 0x80000000) == 0) {
            retail_Pl_equip_exchange_param_set__FP11classPLAYERP11classWEAPON(player, *(void**)(head + 0x544));
            retail_helmet_steal_req__15classEMNPC_COREFv(*(void**)(head_slot + g_addr_4ff879[0] * 0x10));
            char* current = *(char**)(head_slot + g_addr_4ff879[0] * 0x10);
            *(void**)(current + 0x544) = 0;
        }
    }
}

#endif
