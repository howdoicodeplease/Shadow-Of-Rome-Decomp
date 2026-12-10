// Recovered from c_sndsys.cpp: weapon_id_exchange_for_SE at 0x22a620, 1336 bytes.
// fable2 clean C

// Recovered from weapon_id_exchange_for_SE at 0x22a620, 1336 bytes.
// Maps a weapon id to the id of the weapon whose sound set it shares.

#ifndef RECOVERED_WEAPON_ID_EXCHANGE_FOR_SE_CPP
#define RECOVERED_WEAPON_ID_EXCHANGE_FOR_SE_CPP

unsigned char weapon_id_exchange_for_SE(unsigned char wep_id)
{
    switch (wep_id) {
    case 13:
    case 252:
    case 253:
    case 218:
        wep_id = 36;
        break;
    case 11:
        wep_id = 12;
        break;
    case 17:
        wep_id = 21;
        break;
    case 35:
        wep_id = 9;
        break;
    case 48:
    case 49:
    case 146:
    case 149:
    case 161:
        wep_id = 48;
        break;
    case 50:
    case 51:
    case 52:
    case 53:
    case 54:
    case 55:
    case 64:
    case 65:
    case 66:
    case 67:
    case 68:
    case 69:
    case 73:
    case 74:
    case 75:
    case 76:
    case 78:
    case 79:
    case 81:
    case 82:
    case 84:
    case 85:
    case 112:
    case 113:
    case 114:
    case 115:
    case 116:
    case 117:
    case 144:
    case 145:
    case 147:
    case 148:
    case 162:
    case 163:
    case 177:
    case 235:
    case 236:
    case 240:
    case 241:
    case 242:
    case 243:
        wep_id = 54;
        break;
    case 220:
    case 224:
    case 211:
        wep_id = 210;
        break;
    case 57:
    case 58:
    case 59:
    case 61:
    case 62:
    case 63:
    case 70:
    case 71:
    case 72:
    case 83:
    case 86:
    case 97:
    case 98:
    case 99:
    case 102:
    case 103:
    case 104:
    case 152:
    case 153:
    case 154:
    case 155:
    case 156:
    case 157:
    case 165:
    case 166:
    case 167:
    case 168:
    case 169:
    case 170:
    case 171:
    case 172:
    case 173:
    case 237:
    case 238:
    case 239:
    case 244:
    case 245:
    case 246:
    case 247:
    case 248:
    case 249:
        wep_id = 57;
        break;
    case 209:
        wep_id = 208;
        break;
    case 40:
        wep_id = 14;
        break;
    case 190:
        wep_id = 188;
        break;
    case 192:
        wep_id = 191;
        break;
    case 159:
        wep_id = 0;
        break;
    case 150:
        wep_id = 45;
        break;
    case 175:
        wep_id = 1;
        break;
    case 182:
        wep_id = 181;
        break;
    case 231:
    case 232:
    case 233:
        wep_id = 230;
        break;
    case 250:
    case 254:
        wep_id = 16;
        break;
    case 34:
        wep_id = 21;
        break;
    case 251:
        wep_id = 3;
        break;
    case 225:
        wep_id = 18;
        break;
    case 189:
        wep_id = 6;
        break;
    }
    return wep_id;
}

#endif
