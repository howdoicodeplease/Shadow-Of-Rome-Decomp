class classEMNPC_EX;

void em03_play_mot(classEMNPC_EX* em, int mot_id)
{
    switch (mot_id) {
    case 167:
        break;
    case 222:
        if (*(unsigned char *)((char*)em + 2) == 53) {
            *(unsigned char *)((char*)em + 0x4c9) = 49;
        }
        break;
    }
}
