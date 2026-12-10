/* cms_text.cpp: queue a CMS send record inside the critical section. */

struct CMS_EE_SEND_DATA;

extern int Cms_SendDataCnt __attribute__((section(".sdata")));
extern CMS_EE_SEND_DATA *Cms_SendData[];
extern "C" void Cms_EnterCriticalSection(void);
extern "C" void Cms_LeaveCriticalSection(void);

extern "C" void Cms_PushSendData(CMS_EE_SEND_DATA *pData)
{
    Cms_EnterCriticalSection();
    Cms_SendData[Cms_SendDataCnt] = pData;
    Cms_SendDataCnt++;
    Cms_LeaveCriticalSection();
}
