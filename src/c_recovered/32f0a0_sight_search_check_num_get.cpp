class classEM_SHARING {
public:
    int sight_search_check_num_get();
};

int classEM_SHARING::sight_search_check_num_get()
{
  int count = 0;
  int v = *(signed char *)(((char*)this + 0x72));
  while (v != 0) {
    count = count + (v & 1);
    v = v >> 1;
  }
  return count;
}
