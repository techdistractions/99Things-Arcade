/* Private radio prototype: Windows Media Foundation source reader, worker thread. */
#include <windows.h>
#include <mfapi.h>
#include <mfidl.h>
#include <mfreadwrite.h>
static SDL_Thread *radio_thread;
static SDL_atomic_t radio_stop,radio_state,radio_gain,radio_pause;
static int radio_enabled,radio_failed,radio_stopping; static Uint32 radio_started;
static int radio_worker(void *unused){
 HRESULT hr; IMFSourceReader *reader=NULL; IMFMediaType *type=NULL; IMFSample *sample=NULL; IMFMediaBuffer *buf=NULL;
 int com=SUCCEEDED(CoInitializeEx(NULL,COINIT_MULTITHREADED)); int mfok=0;
 if(!com)goto done;
 if(FAILED(MFStartup(MF_VERSION,MFSTARTUP_FULL)))goto done; mfok=1;
 hr=MFCreateSourceReaderFromURL(L"https://stream.ltbr.fm/ambient-nodj",NULL,&reader);if(FAILED(hr))goto done;
 if(FAILED(MFCreateMediaType(&type)))goto done;
 IMFMediaType_SetGUID(type,&MF_MT_MAJOR_TYPE,&MFMediaType_Audio);
 IMFMediaType_SetGUID(type,&MF_MT_SUBTYPE,&MFAudioFormat_PCM);
 IMFMediaType_SetUINT32(type,&MF_MT_AUDIO_NUM_CHANNELS,2);
 IMFMediaType_SetUINT32(type,&MF_MT_AUDIO_SAMPLES_PER_SECOND,22050);
 IMFMediaType_SetUINT32(type,&MF_MT_AUDIO_BITS_PER_SAMPLE,16);
 IMFMediaType_SetUINT32(type,&MF_MT_AUDIO_BLOCK_ALIGNMENT,4);
 IMFMediaType_SetUINT32(type,&MF_MT_AUDIO_AVG_BYTES_PER_SECOND,88200);
 if(FAILED(IMFSourceReader_SetCurrentMediaType(reader,MF_SOURCE_READER_FIRST_AUDIO_STREAM,NULL,type)))goto done;
 IMFMediaType_Release(type);type=NULL;
 if(FAILED(IMFSourceReader_GetCurrentMediaType(reader,MF_SOURCE_READER_FIRST_AUDIO_STREAM,&type)))goto done;
 UINT32 rate=0,channels=0,bits=0; IMFMediaType_GetUINT32(type,&MF_MT_AUDIO_SAMPLES_PER_SECOND,&rate);IMFMediaType_GetUINT32(type,&MF_MT_AUDIO_NUM_CHANNELS,&channels);IMFMediaType_GetUINT32(type,&MF_MT_AUDIO_BITS_PER_SAMPLE,&bits);if(rate!=22050||channels!=2||bits!=16)goto done;
 while(!SDL_AtomicGet(&radio_stop)){
 DWORD flags=0,len=0; BYTE *data=NULL;
 if(SDL_AtomicGet(&radio_pause)||SDL_GetQueuedAudioSize(musdev)>88200){SDL_Delay(20);continue;}
 hr=IMFSourceReader_ReadSample(reader,MF_SOURCE_READER_FIRST_AUDIO_STREAM,0,NULL,&flags,NULL,&sample);
 if(FAILED(hr)||(flags&MF_SOURCE_READERF_ENDOFSTREAM))break;
 if(!sample)continue;
 if(SUCCEEDED(IMFSample_ConvertToContiguousBuffer(sample,&buf))){if(SUCCEEDED(IMFMediaBuffer_Lock(buf,&data,NULL,&len))){int gain=SDL_AtomicGet(&radio_gain);for(DWORD i=0;i+1<len;i+=2){int16_t v;memcpy(&v,data+i,2);v=v*gain/100;memcpy(data+i,&v,2);}if(!SDL_AtomicGet(&radio_stop)){SDL_QueueAudio(musdev,data,len);SDL_AtomicSet(&radio_state,2);}IMFMediaBuffer_Unlock(buf);}IMFMediaBuffer_Release(buf);buf=NULL;}IMFSample_Release(sample);sample=NULL;
 }
 done: if(sample)IMFSample_Release(sample);if(type)IMFMediaType_Release(type);if(reader)IMFSourceReader_Release(reader);if(mfok)MFShutdown();if(com)CoUninitialize();SDL_AtomicSet(&radio_state,3);return 0;
}
static void radio_toggle(void){radio_enabled^=1;radio_failed=0;}
static const char *radio_label(void){return radio_failed?"LTBR OFFLINE - LOCAL":!radio_enabled?"LOCAL SOUNDTRACK":SDL_AtomicGet(&radio_state)==2?"LTBR AMBIENT - LIVE":"LTBR AMBIENT - CONNECTING";}
