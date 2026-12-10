class classEMNPC_CORE {
public:
    int notice_adj_damage_get(int dmg);
};

int classEMNPC_CORE::notice_adj_damage_get(int dmg)
{
    unsigned int* self = (unsigned int*)this;

  if (((*(unsigned int *)(((char*)self + 0x710)) & 0x80000) != 0) && (*(int *)(((char*)self + 0x514)) == 0)) {
    dmg = dmg * 10;
  }
  return dmg;

}
