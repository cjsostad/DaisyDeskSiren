#include <cassert>
#include <cstdio>
#define main firmware_main
#include "../src/main_dubsauce.cpp"
#undef main

static void controls()
{
    MergedShell m;
    m.Init();
    float pots[8] = {0.90f};
    DubSirenParams p;
    m.ProcessPots(pots);
    m.BuildSiren(p);
    float initial = p.tune_hz;
    pots[0] = 0.94f;
    m.ProcessPots(pots);
    m.BuildSiren(p);
    assert(p.tune_hz == initial);
    pots[0] = 0.32f;
    m.ProcessPots(pots);
    m.BuildSiren(p);
    assert(p.tune_hz < initial);
    m.NextPage(pots);
    m.NextPage(pots);
    m.BuildSiren(p);
    SynareParams drum;
    m.BuildSynare(drum);
    assert(p.level == 0.8f && drum.level == 0.85f);
}

static float tail(float drive, float feedback)
{
    FxInit(32000);
    FxParams f;
    f.feedback = feedback;
    f.drive = drive;
    f.flutter = 0;
    float peak = 0;
    for(int i=0; i<320000; ++i)
    {
        float l,r;
        FxProcessMix(0, i<320 ? .05f : 0.f, 0, 0, 0, f, l,r);
        assert(std::isfinite(l) && std::isfinite(r));
        if(i>=288000) peak = fmaxf(peak,fabsf(l));
    }
    return peak;
}

int main()
{
    controls();
    for(float drive : {0.f,0.5f,1.f})
    {
        float peak = tail(drive,0.6f);
        printf("Drive %.1f, 9-10 second peak %.8g\n",drive,peak);
        assert(peak < 0.00001f);
    }
    assert(tail(.5f,1.1f) > .01f);
    shell.Init();
    siren.Init(32000);
    for(auto& v : synPool) v.Init(32000);
    float left[32]={},right[32]={},l[32],r[32];
    float *in[]={left,right}, *out[]={l,r};
    auto block = [&](){ AudioCallback(in,out,32); };
    hw.midi.queue.push({NoteOn,0,{60,100}});
    hw.midi.queue.push({NoteOn,0,{67,100}});
    hw.midi.queue.push({NoteOff,0,{60,0}});
    block();
    assert(sirenSounding_ && midiKey_==67);
    hw.midi.queue.push({NoteOn,0,{67,0}});
    block();
    assert(!sirenSounding_);
    hw.button[0].pressed = true;
    block();
    assert(sirenSounding_);
    hw.tog_sw17.pressed = true;
    hw.button[0].pressed = false;
    hw.midi.queue.push({NoteOn,0,{60,100}});
    hw.midi.queue.push({NoteOn,0,{62,100}});
    block();
    assert(!sirenSounding_ && synPool[0].Sounding() && synPool[1].Sounding());
    left[0] = right[0] = .5f;
    block();
    hw.tog_sw18.pos = Switch3::POS_CENTER;
    block();
    assert(!synPool[0].Sounding() && !synPool[1].Sounding());
    assert(l[31] == 0 && r[31] == 0);
    block();
    assert(l[0] == 0 && r[0] == 0);
    left[0] = right[0] = 0;
    hw.tog_sw18.pos = Switch3::POS_UP;
    for(int n=0;n<3100;++n)
    {
        block();
        for(int i=0;i<32;++i) assert(l[i]==0 && r[i]==0);
    }
    puts("Playback tests passed");
}
