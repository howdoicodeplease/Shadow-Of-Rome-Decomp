struct CMS_EE_SEND_DATA {
    unsigned char m0;
    unsigned char m1;
    unsigned short m2;
    char pad[12];
};

class CMS_MOVIE_STREAM {
public:
    char pad0[8];
    unsigned char m8;
    char pad1[0x144 - 9];
    int m144;
};

CMS_EE_SEND_DATA *Cms_PulSendData();
void Cms_CallRpcIOPServer(unsigned int, void *, int, void *, int);
void Cms_PushSendData(CMS_EE_SEND_DATA *);

void Cms_MovieSetVolume(CMS_MOVIE_STREAM *p, unsigned short vol)
{
    CMS_EE_SEND_DATA *buf = Cms_PulSendData();
    p->m144 = vol & 0xffff;
    buf->m0 = p->m8;
    buf->m1 = 17;
    buf->m2 = vol;
    Cms_CallRpcIOPServer(0x00030000, buf, 16, 0, 0);
    Cms_PushSendData(buf);
}
