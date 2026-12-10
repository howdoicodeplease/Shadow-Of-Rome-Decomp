/* cms_movie.cpp: end a movie stream and hand the send record back. */

#include "include/recovered_types.h"

struct CMS_EE_SEND_DATA {
    unsigned char field0;
    unsigned char field1;
};

extern "C" CMS_EE_SEND_DATA* Cms_PulSendData(void);
extern "C" void Cms_CallRpcIOPServer(int, CMS_EE_SEND_DATA*, int,
                                     unsigned int*, int);
extern "C" void Cms_PushSendData(CMS_EE_SEND_DATA*);

extern unsigned int SifRet __attribute__((section(".sdata")));

extern "C" int Cms_MovieEnd(CMS_MOVIE_STREAM* mstr)
{
    CMS_EE_SEND_DATA* pData = Cms_PulSendData();
    mstr->CmsStrStatus |= 0x10;
    pData->field0 = 0;
    pData->field1 = 16;
    Cms_CallRpcIOPServer(0x30000, pData, 16, &SifRet, 4);
    Cms_PushSendData(pData);
    return SifRet;
}
