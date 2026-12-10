// com_damage_move  0x1b9580  (84 bytes)  from c_character.cpp
// classCHARACTER::com_damage_move.  Runs the damage callback stored at
// m678(this), then Com_damage_down_start_check(this), and returns the
// callback result; a null callback returns 1 without running the start check.
//
// The early-return shape is required: putting the body in `if (m678 != 0) {
// int ret = ...; ...; return ret; } return 1;` keeps MWCC's `beqz` to the
// `li v0,1` block and the callback result in s0 across the second call.
// Writing the null test first with a shared trailing return swaps the branch
// and is ten words off.

class classCHARACTER;

typedef int (*DAMAGE_FUNC)(classCHARACTER *);

extern "C" void Com_damage_down_start_check(classCHARACTER *);

class classCHARACTER {
public:
    char pad678[0x678];
    DAMAGE_FUNC m678;
    int com_damage_move();
};

int classCHARACTER::com_damage_move()
{
    if (m678 != 0) {
        int ret = m678(this);
        Com_damage_down_start_check(this);
        return ret;
    }
    return 1;
}
