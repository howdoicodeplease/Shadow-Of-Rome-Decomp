// Recovered from c_sndsys.cpp: enemy_id_exchange_for_SE at 0x22a510, 264 bytes.
// group3 clean C

#ifndef RECOVERED_ENEMY_ID_EXCHANGE_FOR_SE_CPP
#define RECOVERED_ENEMY_ID_EXCHANGE_FOR_SE_CPP

unsigned char enemy_id_exchange_for_SE(unsigned char em_id)
{
    switch (em_id) {
    case 11:
    case 17:
    case 20:
    case 6:
        em_id = 1;
        break;
    case 16:
        em_id = 0;
        break;
    case 18:
        em_id = 2;
        break;
    case 19:
        em_id = 3;
        break;
    case 58:
        em_id = 4;
        break;
    case 77:
        em_id = 66;
        break;
    case 243:
    case 246:
        em_id = 53;
        break;
    case 75:
        em_id = 64;
        break;
    case 52:
        em_id = 4;
        break;
    case 253:
        em_id = 76;
        break;
    case 254:
        em_id = 13;
        break;
    }
    return em_id;
}

#endif
