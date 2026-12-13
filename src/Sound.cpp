#include "Sound.h"
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <mmsystem.h>
#include <array>
#include <cstring>

namespace {
using Wave = std::array<unsigned char,1644>;
// A short 8-bit mono PCM sweep with a linear fade.
Wave synth(int start,int end) {
    Wave bytes{};
    std::memcpy(bytes.data(),"RIFF",4);
    std::memcpy(bytes.data()+8,"WAVEfmt ",8);
    std::memcpy(bytes.data()+36,"data",4);
    auto put=[&](int pos,int n) {
        bytes[pos]=n&255;
        bytes[pos+1]=n>>8;
    };
    put(4,1636); put(16,16); put(20,1); put(22,1);
    put(24,16000); put(28,16000); put(32,1); put(34,8); put(40,1600);
    int phase=0;
    for (int i=0;i<1600;++i) {
        phase=(phase+start+(end-start)*i/1600)%16000;
        bytes[44+i]=128+(phase<8000?1:-1)*(1600-i)/64;
    }
    return bytes;
}
}
void playCue(Cue cue) {
    static const Wave waves[]={synth(470,95),synth(260,880),synth(770,1240),synth(320,60)};
    auto data=waves[static_cast<int>(cue)].data();
    PlaySoundA(reinterpret_cast<LPCSTR>(data),nullptr,SND_ASYNC|SND_MEMORY|SND_NODEFAULT);
}
