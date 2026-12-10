// Recovered from c_sndsys.cpp: se_call at 0x22ba60, 1548 bytes.
// se_call: ushort noise_dist, reverse-order table loads, req_no -= 30 remap

// se_call at 0x22ba60, 1548 bytes.
// Requests a sound effect. The request word packs the number, type, group
// and a priority byte; the group picks the tables that give the voice
// priority and the noise (how far enemies hear it). Some requests are
// remapped or dropped by game state. After queuing the sound it also sets a
// noise spot at the position when the sound makes noise.

#ifndef RECOVERED_SE_CALL_CPP
#define RECOVERED_SE_CALL_CPP

class classSNDDRV;
class classNOISE_SPOT_MAN;
struct NOISE_SPOT_WORK;

struct NOISE_SPOT_DATA {
    unsigned short mDist;          // +0x0
    unsigned char mType;           // +0x2
    unsigned char _pad_3;
};

// The object that asked for the sound, for the groups that look at it.
struct SE_OBJ {
    unsigned char _pad_0[0x20];
    unsigned long mFlag;           // +0x20
    unsigned char _pad_28[0x540 - 0x28];
    unsigned char m540;            // +0x540
};

extern "C" {
unsigned char em23_angry_check(void);
void se_req(classSNDDRV *, unsigned int, unsigned int, float *, unsigned int, signed char,
            signed char, unsigned int);
NOISE_SPOT_WORK *noise_spot_set(classNOISE_SPOT_MAN *, int, float, short, float *, int);
}

extern classSNDDRV DAT_00504cc0;
extern classNOISE_SPOT_MAN DAT_00503af0;
extern NOISE_SPOT_DATA *DAT_00457b68[];
extern unsigned char *DAT_00455120[];
extern NOISE_SPOT_DATA *DAT_00458200[];
extern unsigned char *DAT_00455490[];
extern NOISE_SPOT_DATA *DAT_004586c0[];
extern unsigned char *DAT_004558c0[];
extern NOISE_SPOT_DATA *DAT_00457530[];
extern unsigned int DAT_004ea16c;
extern unsigned short DAT_004be2e8;

void se_call(unsigned int G_I_T_R, unsigned int dis_id, float *Fv, unsigned int flg,
             signed char Par0, unsigned char Par1)
{
    NOISE_SPOT_DATA *noise_ptr;
    unsigned short noise_dist;
    unsigned char noise_type;
    unsigned char *voice_prio_ptr;
    unsigned char voice_prio;
    unsigned char req_type;
    unsigned char req_no;

    req_no = G_I_T_R >> 24;
    req_type = G_I_T_R >> 16;
    switch ((G_I_T_R >> 8) & 0xff) {
    case 5:
        noise_ptr = DAT_00457b68[((G_I_T_R >> 16) & 0xf0) >> 4];
        voice_prio_ptr = DAT_00455120[((G_I_T_R >> 16) & 0xf0) >> 4];
        if (voice_prio_ptr == 0) {
            voice_prio = 0;
        } else {
            voice_prio = voice_prio_ptr[req_no];
        }
        noise_dist = noise_ptr[req_no].mDist;
        noise_type = noise_ptr[req_no].mType;
        break;
    case 9:
        switch (req_type) {
        case 7:
        case 8:
        case 15:
        case 71:
        case 34:
        case 47:
        case 48:
        case 250:
        case 32:
        case 242:
        case 245:
            noise_dist = 0;
            noise_type = 0;
            voice_prio = 0;
            break;
        case 37:
            noise_dist = 0;
            noise_type = 0;
            if (req_no == 58) {
                voice_prio = 15;
            } else {
                voice_prio = 10;
            }
            break;
        case 39:
            if (req_no < 50) {
                noise_dist = 0;
                noise_type = 0;
                voice_prio = 13;
            } else {
                noise_dist = 0;
                noise_type = 0;
                if (req_no == 58) {
                    voice_prio = 15;
                } else {
                    voice_prio = 10;
                }
            }
            break;
        case 35:
            if (em23_angry_check()) {
                if ((req_no >= 5 && req_no <= 10) || (req_no >= 16 && req_no <= 24)
                    || req_no == 33 || req_no == 30) {
                    G_I_T_R = (G_I_T_R & 0xff00ffff) | 0x210000;
                }
            }
            noise_dist = 0;
            noise_type = 0;
            voice_prio = 0;
            break;
        case 9:
            if ((DAT_004ea16c & 0x40000000) && DAT_004be2e8 == 189 && req_no == 18) {
                return;
            }
            if ((DAT_004ea16c & 0x40000000) && DAT_004be2e8 == 178
                && (req_no == 19 || req_no == 20)) {
                return;
            }
            noise_ptr = DAT_00458200[req_type];
            voice_prio_ptr = DAT_00455490[req_type];
            noise_dist = noise_ptr[req_no].mDist;
            voice_prio = voice_prio_ptr[req_no];
            noise_type = noise_ptr[req_no].mType;
            break;
        case 50:
            if (req_no >= 40 && req_no <= 42) {
                req_type = 49;
                G_I_T_R = (G_I_T_R & 0xff00ffff) | 0x310000;
            }
            noise_ptr = DAT_00458200[req_type];
            voice_prio_ptr = DAT_00455490[req_type];
            noise_dist = noise_ptr[req_no].mDist;
            voice_prio = voice_prio_ptr[req_no];
            noise_type = noise_ptr[req_no].mType;
            break;
        default:
            noise_ptr = DAT_00458200[req_type];
            voice_prio_ptr = DAT_00455490[req_type];
            noise_dist = noise_ptr[req_no].mDist;
            voice_prio = voice_prio_ptr[req_no];
            noise_type = noise_ptr[req_no].mType;
            break;
        }
        break;
    case 10:
        noise_ptr = DAT_004586c0[req_type];
        voice_prio_ptr = DAT_004558c0[req_type];
        noise_dist = noise_ptr[req_no].mDist;
        voice_prio = voice_prio_ptr[req_no];
        noise_type = noise_ptr[req_no].mType;
        break;
    case 6:
        noise_ptr = DAT_00457530[req_type];
        noise_dist = noise_ptr[req_no].mDist;
        noise_type = noise_ptr[req_no].mType;
        voice_prio = 0;
        if (req_type == 188 && req_no >= 30 && ((SE_OBJ *)dis_id)->m540 == 0) {
            req_no -= 30;
            G_I_T_R = (G_I_T_R & 0xffffff) | (req_no << 24);
        }
        break;
    case 8:
        if ((((SE_OBJ *)dis_id)->mFlag & 0x10) || (((SE_OBJ *)dis_id)->mFlag & 8)) {
            noise_dist = 200;
        } else {
            noise_dist = 0;
        }
        noise_type = 0;
        voice_prio = 0;
        break;
    case 13:
        noise_dist = 0;
        noise_type = 0;
        voice_prio = 0;
        break;
    case 11:
        noise_dist = 0;
        noise_type = 0;
        voice_prio = 0;
        break;
    case 4:
    case 15:
    default:
        noise_dist = 0;
        noise_type = 0;
        voice_prio = 0;
        break;
    }
    se_req(&DAT_00504cc0, (G_I_T_R & ~0xff) | voice_prio, dis_id, Fv, flg, Par0, Par1, 0);
    if (Fv != 0 && (unsigned short)noise_dist != 0 && !(DAT_004ea16c & 0x40000000)) {
        if (DAT_004be2e8 == 186) {
            noise_dist *= 2;
        }
        noise_spot_set(&DAT_00503af0, dis_id, noise_dist, 1, Fv, noise_type);
    }
}

#endif
