// Recovered from c_sndsys.cpp: se_call_setid_com at 0x22ae70, 332 bytes.
// se_call_setid_com

#ifndef RECOVERED_SE_CALL_SETID_COM_CPP
#define RECOVERED_SE_CALL_SETID_COM_CPP

// se_call_setid_com  0x22ae70  (332 bytes)
// Builds the sound id from the group/id/type/request word: picks the sound
// bank for the id kind (converting enemy and weapon ids to their sound
// ids) and plays it with se_call.

unsigned char enemy_id_exchange_for_SE(unsigned char id);
unsigned char weapon_id_exchange_for_SE(unsigned char id);
void se_call(unsigned int id, unsigned int dis_id, float *Fv, unsigned int flg, signed char Par0, unsigned char Par1);

void se_call_setid_com(unsigned int G_I_T_R, unsigned int dis_id, unsigned char id, unsigned char type,
                       float *Fv, unsigned int flg, signed char Par0, unsigned char Par1)
{
    switch (id) {
    case 0:
        type = (unsigned char)(int)type & 0xf0;
        id = 5;
        break;
    case 2:
        id = 9;
        type = enemy_id_exchange_for_SE(type);
        break;
    case 1:
        id = 10;
        break;
    case 4:
        id = 6;
        type = weapon_id_exchange_for_SE(type);
        break;
    case 8:
        id = 11;
        if (type == 11)
            type = 10;
        break;
    }
    se_call((G_I_T_R & 0xff0000ff) | (id << 8) | (type << 16), dis_id, Fv, flg, Par0, Par1);
}

#endif
