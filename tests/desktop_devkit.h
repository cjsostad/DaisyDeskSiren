// Small desktop stand-in for the peripherals used by the production callback.
#pragma once
#include <cstdint>
#include <cstddef>
#include <queue>
#define DSY_SDRAM_BSS
namespace daisy {
struct Switch3 { enum { POS_UP, POS_CENTER, POS_DOWN }; int pos=POS_UP; int Read(){return pos;} };
struct System { static uint32_t GetNow(){return 1000;} static void Delay(int){} };
struct AudioHandle { using InputBuffer=float**; using OutputBuffer=float**; };
struct DacHandle { enum Channel { ONE }; };
struct SaiHandle { struct Config { enum SampleRate { SAI_32KHZ }; }; };
template<class T> struct PersistentStorage {
    T value;
    explicit PersistentStorage(int){}
    T& GetSettings(){return value;}
    void Init(T t,unsigned){value=t;}
    void RestoreDefaults(){}
    void Save(){}
};
enum Message { NoteOn, NoteOff };
struct Event { Message type; int channel; uint8_t data[2]; };
namespace desktop_devkit {
struct Control {
    bool pressed=false;
    bool Pressed(){return pressed;}
    bool RisingEdge(){return false;}
    bool Trig(){return false;}
    bool State(){return false;}
    float Value(){return 0.f;}
};
struct Hardware {
    Control button[16], gate_in[2], tog_sw17, pot[8];
    Switch3 tog_sw18;
    struct {
        int qspi=0;
        float AudioSampleRate(){return 32000.f;}
        void SetAudioSampleRate(int){}
        template<typename F> void StartAudio(F){}
    } seed;
    struct {
        std::queue<Event> queue;
        void StartReceive(){}
        void Listen(){}
        bool HasEvents(){return !queue.empty();}
        Event PopEvent(){auto e=queue.front();queue.pop();return e;}
    } midi;
    void Init(){}
    void UpdateAllControls(){}
    void SetDacOut(int,int){}
    void SetLed(int,float){}
    void UpdateLeds(){}
};
}
}
