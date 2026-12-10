#ifndef RECOVERED_C_ADJ_SCR_MAN_VERTUAL_FLOOR_SET_CPP
#define RECOVERED_C_ADJ_SCR_MAN_VERTUAL_FLOOR_SET_CPP

// Recovered from c_adj_scr_man.cpp: Adj_scr_man_vertual_floor_set at 0x144740.
// Writes the floor height and raises the "set" flag.

void Adj_scr_man_vertual_floor_set(float h)
{
    *(float*)0x4C8AB4 = h;
    *(unsigned int*)0x4C8AB0 = 1;
}

#endif
