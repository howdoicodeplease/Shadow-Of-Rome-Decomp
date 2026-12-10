class classCTRL;

extern unsigned char DAT_0053e30f;
extern unsigned short DAT_0053e326;
extern unsigned char DAT_004e74a5;

void Set_hit_particle(float *);

extern float DAT_00484e90;
extern float DAT_00484ea0;
extern float DAT_00484eb0;
extern float DAT_00484ec0;
extern float DAT_00484ed0;
extern float DAT_00484ee0;
extern float DAT_00484ef0;

void ctrl2b00_move_main(classCTRL *p)
{
    DAT_004e74a5 = 1;
    switch (DAT_0053e30f) {
    case 6:
        if (DAT_0053e326 == 29) {
            Set_hit_particle(&DAT_00484e90);
        }
        if (DAT_0053e326 == 59) {
            Set_hit_particle(&DAT_00484ea0);
        }
        break;
    case 10:
        if (DAT_0053e326 == 19) {
            Set_hit_particle(&DAT_00484eb0);
        }
        if (DAT_0053e326 == 47) {
            Set_hit_particle(&DAT_00484ec0);
        }
        break;
    case 11:
        if (DAT_0053e326 == 29) {
            Set_hit_particle(&DAT_00484ed0);
        }
        break;
    case 12:
        if (DAT_0053e326 == 23) {
            Set_hit_particle(&DAT_00484ef0);
        }
        break;
    case 15:
        if (DAT_0053e326 == 40) {
            Set_hit_particle(&DAT_00484ee0);
        }
        break;
    }
}
