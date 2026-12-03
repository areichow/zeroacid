// SPDX-License-Identifier: MIT
// Render the pre-master kit bus for regression comparisons.
#include "mini_drumvoices.h"
#include "cr78.h"
#include <cstdio>
#include <cstdlib>
#include <string>
#include <memory>
using Trigger = void (DrumSynthVoice::*)(bool);
using Process = float (DrumSynthVoice::*)();
static const Trigger triggers[] = {&DrumSynthVoice::triggerKick,&DrumSynthVoice::triggerSnare,&DrumSynthVoice::triggerHat,&DrumSynthVoice::triggerOpenHat,&DrumSynthVoice::triggerMidTom,&DrumSynthVoice::triggerHighTom,&DrumSynthVoice::triggerRim,&DrumSynthVoice::triggerClap};
static const Process processes[] = {&DrumSynthVoice::processKick,&DrumSynthVoice::processSnare,&DrumSynthVoice::processHat,&DrumSynthVoice::processOpenHat,&DrumSynthVoice::processMidTom,&DrumSynthVoice::processHighTom,&DrumSynthVoice::processRim,&DrumSynthVoice::processClap};
int main(int argc,char** argv) {
 if(argc!=2) return 2;
 for(int kit=0;kit<3;++kit) for(int hit=-1;hit<16;++hit) {
  std::srand(78);
  std::unique_ptr<DrumSynthVoice> v;
  const char* name;
  if(kit==0){name="909";v.reset(new TR909DrumSynthVoice(44100));}
  else if(kit==1){name="CR-78";v.reset(new CR78DrumSynthVoice(44100));}
  else {name="808 Early";v.reset(new TR808DrumSynthVoice(44100,TR808DrumSynthVoice::Clap::Early));}
  const std::string path=std::string(argv[1])+"/"+name+"-"+(hit<0?"groove":std::to_string(hit/2)+(hit%2?"-a":"-n"))+".f32";
  FILE* f=fopen(path.c_str(),"wb"); if(!f) return 3;
  int frames=hit<0?198450:88200;
  int step=0;
  for(int frame=0;frame<frames;++frame) {
   if(hit>=0 && frame==0) (v.get()->*triggers[hit/2])(hit%2);
   if(hit<0 && step<32 && frame==step*44100/8) {
    const int pos=(step++)%16; bool a=pos%4==0;
    if(pos==0||pos==7||pos==10) (v.get()->*triggers[0])(a);
    if(pos==4||pos==12) (v.get()->*triggers[1])(a);
    if(pos%2==0) (v.get()->*triggers[pos==6||pos==14?3:2])(a);
    if(pos==12) (v.get()->*triggers[7])(true);
    if(pos==13||pos==15) (v.get()->*triggers[pos==13?4:5])(false);
    if(pos==3) (v.get()->*triggers[6])(false);
   }
   float sample=0; for(auto p:processes) sample+=(v.get()->*p)();
   if(fwrite(&sample,sizeof sample,1,f)!=1) return 4;
  }
  if(fclose(f)) return 4;
 }
}
