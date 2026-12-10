#ifndef RECOVERED_C_CHARACTER_COM_ATTACK_MOVE_CPP
#define RECOVERED_C_CHARACTER_COM_ATTACK_MOVE_CPP

#include "include/recovered_types.h"

// Recovered from c_character.cpp: classCHARACTER::com_attack_move at
// 0x1b9f00, 52 bytes. Calls the installed attack move handler when present.

int classCHARACTER::com_attack_move()
{
    int (*handler)() = *(int (**)())((char*)this + 0x628);
    if (handler != 0)
        return handler();
    return 1;
}

#endif
