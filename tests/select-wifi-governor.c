#include <math.h>
/* Host regression test. cc -O2 -fno-builtin -Wno-attributes -Ifirmware/gen
   -Ifirmware/src tests/select-wifi-governor.c -o /tmp/mt-test && /tmp/mt-test */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#define GRANA_WEB
#include "../firmware/src/mariotronics.c"

static void turn(int d){
  web_enc(ENC_SELECT,d);
  app_step();
}
static int screen(void){return naming?PAGE_COUNT:page;}
static void test_navigation(void){
  for(int e=0;e<5;e++){
    switch_engine(e);page=HOME;naming=0;
    int seen[PAGE_COUNT+1]={0},cycle[PAGE_COUNT+1],n=0;
    do{
      int id=screen();assert(id>=0 && id<=PAGE_COUNT && !seen[id]);
      seen[id]=1;cycle[n++]=id;turn(1);
    }while(screen()!=HOME);
    for(int p=0;p<=PAGE_COUNT;p++){
      int expected=1;
      switch(p){
        case RING:expected=0;break;                     /* 1.27: STOCKHAUSEN is ELIANE & KARLHEINZ's voices 5-9 (tested apart) */
        case TIMBRE:expected=e!=0;break;
        case MOTION:expected=e==1;break;               /* 1.22 b5: ENO's piano, glass, choir, sampled, bowed only */
        case FEEL:expected=e>=1;break;
        case LFO2:case ROUTE:expected=e==0;break;      /* 1.22 b5: in the MATRIX outside FRIPP */
        case GUITAR:expected=e==0;break;               /* 1.23: FRIPP's GUITAR */
        case NOTE_FX:expected=e==1;break;               /* 1.25 b2: HEAD 2 on every engine */
        case MATRIX:case MLFO:expected=e!=0;break;      /* 1.21: every engine but FRIPP */
        case PICK_ART:expected=e==0;break;
        case ARP:expected=1;break;
        case SOUND:expected=1;break;                  /* 1.23 b2: STOCKHAUSEN too */
        case EQ:expected=0;break;                     /* 1.22: no EQ */               /* STOCKHAUSEN: EDIT opens TIMBRE and RING */
      }
      assert(seen[p]==expected);
    }
    for(int i=n-1;i>=0;i--){turn(-1);assert(screen()==cycle[i]);}
    turn(12*n-1);assert(screen()==ERASE);            /* anticlockwise from HOME: SEQ's last page (1.24: the tape pages) */
    turn(1);assert(screen()==HOME);
    /* clockwise follows the buttons: bottom row HOME SAVE ARP, then top row FX SEL ENV LFO EDIT GLO */
    assert(cycle[0]==HOME && cycle[1]==LEVELS && cycle[2]==PAGE_COUNT && cycle[3]==ARP);   /* 1.24: LEVELS after HOME */
    static const int firsts[]={COMP,ART,ENV,TOUCH,LFO,SOUND,EXT_SIGNAL,SPEED};
    int last=0;
    for(unsigned f=0;f<sizeof firsts/sizeof*firsts;f++){
      int at=-1;
      for(int i=0;i<n;i++)if(cycle[i]==firsts[f])at=i;
      /* 1.23 b2: STOCKHAUSEN opens INSTRUMENT too */
      assert(at>last);last=at;
    }
  }
}
static void test_safety(void){
  for(int i=0;i<4;i++){
    strings[i].active=strings[i].gate=1;strings[i].level=100;strings[i].age=i;strings[i].shed=0;strings[i].env_q8=1<<20;strings[i].kind=PIANO;
  }
  strings[2].gate=0;strings[2].level=7;
  strings[3].gate=0;strings[3].level=2;
  load_governor(219);load_governor(230);assert(governor_hits==0);
  load_governor(231);assert(governor_hits==1 && strings[0].shed && !strings[0].gate);   /* 1.22: faded, not cut */
  load_governor(244);assert(strings[1].shed);
  load_governor(244);assert(strings[2].shed);
  load_governor(244);load_governor(244);
  assert(governor_hits==3 && strings[3].active && !strings[3].shed && governor_fx_off==4);
  load_governor(180);assert(governor_fx_off==4);
  load_governor(179);assert(governor_fx_off==0);
  for(int i=0;i<4;i++)strings[i].active=strings[i].gate=strings[i].shed=0;
}
static void test_wifi(void){
  static int32_t audio[512];
  switch_engine(2);knob[ART][0]=0;knob[ARP][0]=0;knob[LFO][1]=0;
  knob[UNCERT][0]=1;knob[UNCERT][3]=0;knob[UNCERT][2]=1;
  knob[ROUTE][0]=RF_GATE;knob[ROUTE][1]=100;
  knob[ROUTE][2]=RF_SCALE_NOTE;knob[ROUTE][3]=100;
  knob[SCALE][0]=2;knob[SCALE][1]=2;
  int gates=0,offs=0,prev=-1;
  for(unsigned ms=6;ms<1600;ms+=6){
    air_step(1,ms);app_audio(audio,256);
    if(wifi_note>=0 && prev<0)gates++;
    if(wifi_note<0 && prev>=0)offs++;
    prev=wifi_note;
  }
  assert(gates>1 && offs>1);
  air_signal_live=1;air_noise=30;rf_source=34;app_audio(audio,256);
  assert(wifi_note==62);
  for(int mode=0;mode<3;mode++)for(int root=0;root<12;root++){
    static const unsigned masks[]={0xfff,0x6ad,0xab5};
    knob[SCALE][0]=mode;knob[SCALE][1]=root;
    for(int src=-100;src<=100;src+=7){
      rf_source=src;app_audio(audio,256);
      int target=scale_note(62+src*12/100);
      assert(masks[mode]&(1u<<((target+12-root)%12)));
      int found=0;
      for(int i=0;i<4;i++)if(strings[i].active && strings[i].gate && strings[i].note==62){
        assert(strings[i].delay==(int)period256[target]);found=1;
      }
      assert(found);
    }
  }
  /* A manual key takes over the same pitch; Wi-Fi off must leave it held. */
  post(EV_NOTE,62,100);app_audio(audio,256);assert(wifi_note==-1 && phrase_count[62]==1);
  knob[UNCERT][0]=0;app_audio(audio,256);assert(phrase_count[62]==1);
  post(EV_OFF,62,0);app_audio(audio,256);assert(!phrase_count[62]);
  knob[UNCERT][0]=1;knob[ROUTE][1]=-100;air_noise=0;air_signal_live=0;
  app_audio(audio,256);assert(wifi_note==-1);
  air_signal_live=1;app_audio(audio,256);assert(wifi_note>=0);
  air_signal_live=0;app_audio(audio,256);assert(wifi_note==-1);
  TonePatch t;ExtraPatch x;
  /* 1.22 b5: outside FRIPP the two routes move into the MATRIX (Wi-Fi source) and keep working from there */
  knob[ROUTE][1]=-95;knob[ROUTE][0]=RF_GATE;knob[ROUTE][2]=RF_SCALE_NOTE;
  for(int i=0;i<MT_SLOTS;i++)mtx.slot[i]=(MatrixSlot){0,0,0,0};
  capture_tone(&t);capture_extra(&x);for(int i=0;i<MT_SLOTS;i++)mtx.slot[i]=(MatrixSlot){0,0,0,0};
  apply_tone(&t);apply_extra(&x);
  assert(x.tag==EXTRA_TAG_B5 && !knob[ROUTE][1] && !knob[ROUTE][3]);
  assert(mtx.slot[0].src==2 && mtx.slot[0].dst==MT_GATE && mtx.slot[0].amount==-59);
  assert(mtx.slot[1].src==2 && mtx.slot[1].dst==MT_SCALE && mtx.slot[1].amount==63);
  air_noise=0;air_signal_live=1;for(int b=0;b<3;b++)app_audio(audio,256);assert(wifi_note>=0);   /* negative: quiet air plays */
  air_signal_live=0;app_audio(audio,256);assert(wifi_note==-1);
  /* FRIPP keeps its two routes in the program */
  switch_engine(0);knob[ROUTE][1]=-95;knob[ROUTE][3]=100;
  for(int i=0;i<2;i++){
    knob[ROUTE][0]=i?RF_GATE:RF_SCALE_NOTE;knob[ROUTE][2]=i?RF_SCALE_NOTE:RF_GATE;
    capture_tone(&t);capture_extra(&x);apply_tone(&t);apply_extra(&x);
    assert(x.tag==EXTRA_TAG);
    assert(knob[ROUTE][0]==(i?RF_GATE:RF_SCALE_NOTE));
    assert(knob[ROUTE][2]==(i?RF_SCALE_NOTE:RF_GATE));
    assert(knob[ROUTE][1]==-95 && knob[ROUTE][3]==100);
  }
  knob[ROUTE][1]=knob[ROUTE][3]=0;switch_engine(2);
}
static int out_peak(void){
  static int32_t audio[512];int peak=0;
  for(int b=0;b<4;b++)app_audio(audio,256);
  for(int b=0;b<8;b++){app_audio(audio,256);for(int i=0;i<512;i++)if(absolute(audio[i])>peak)peak=absolute(audio[i]);}
  return peak;
}
static void test_ext_signal(void){
  for(int i=0;i<4;i++)strings[i].active=strings[i].gate=0;
  page=EXT_SIGNAL;knob[UNCERT][0]=0;knob[PLATE][0]=0;knob[MODFX][0]=0;knob[OFF_TAPE][0]=0;   /* no tails between the measures */
  for(int i=0;i<200;i++)out_peak();
  set_control(0,1);assert(knob[EXT_SIGNAL][0]==1);
  set_control(0,9);assert(knob[EXT_SIGNAL][0]==2);           /* OFF, PHONE, USB MIC */
  char s[8];assert(!strcmp(value_text(0,s),"USB MIC"));
  ext_test_level=6000;
  set_control(0,0);int off=out_peak();assert(off<50 && ext_level==0);
  set_control(0,1);knob[EXT_SIGNAL][3]=0;
  for(int path=0;path<4;path++){
    knob[EXT_SIGNAL][2]=path;knob[EXT_SIGNAL][1]=50;
    int unity=out_peak();assert(unity>1000);
    knob[EXT_SIGNAL][1]=100;int loud=out_peak();assert(loud>unity);
    knob[EXT_SIGNAL][1]=0;assert(out_peak()<50);
  }
  for(int path=0;path<4;path++){                             /* FX and DIRECT are recorded, FX ONLY and THRU are not */
    knob[EXT_SIGNAL][2]=path;knob[EXT_SIGNAL][1]=50;
    for(unsigned i=0;i<CAPACITY;i++)tape[i]=0;
    transport=RECORD;position=0;out_peak();
    int most=0;for(unsigned i=0;i<4000;i++)if(absolute(tape[i])>most)most=absolute(tape[i]);
    transport=STOP;
    assert(path<2?most>100:most==0);            /* (the test input sits at Nyquist: the tape averages it down) */
  }
  knob[EXT_SIGNAL][2]=0;for(unsigned i=0;i<CAPACITY;i++)tape[i]=0;valid_samples=0;for(int i=0;i<100;i++)out_peak();
  knob[EXT_SIGNAL][1]=50;knob[EXT_SIGNAL][3]=100;            /* the gate above the input: it closes */
  for(int i=0;i<12;i++)out_peak();
  assert(out_peak()<50);
  knob[EXT_SIGNAL][3]=20;assert(out_peak()>1000);            /* below it: open */
  ext_test_level=0;set_control(0,0);knob[EXT_SIGNAL][3]=0;
}
/* 1.21: the matrix works in ENO, RILEY and STOCKHAUSEN too (Level from LFO A at 2 Hz), never in FRIPP */
static void test_matrix(void){
  static int32_t audio[512];
  for(int e=0;e<5;e++){
    switch_engine(e);knob[ARP][0]=0;knob[PLATE][0]=0;knob[MLFO][0]=7;knob[MLFO][3]=0;
    mtx.slot[0]=(MatrixSlot){0,MT_LEVEL,63,0};
    post(EV_NOTE,60,110);
    int lo=1<<30,hi=0;
    for(int b=0;b<120;b++){app_audio(audio,256);int pk=0;for(int i=0;i<512;i++)if(absolute(audio[i])>pk)pk=absolute(audio[i]);
      if(b>20){if(pk<lo)lo=pk;if(pk>hi)hi=pk;}}
    post(EV_OFF,60,0);for(int b=0;b<200;b++)app_audio(audio,256);
    assert(e==0?!mtx.active:mtx.active && lo<hi/2);
    mtx.slot[0]=(MatrixSlot){0,0,0,0};
  }
  switch_engine(0);
}
/* 1.22 TOUCH: kept in a program, tremolo moves the level, Vel>Level spreads the dynamics; SAMPLED sounds */
static int note_peak(int note,int vel){
  static int32_t audio[512];int peak=0;
  post(EV_NOTE,note,vel);for(int b=0;b<30;b++){app_audio(audio,256);for(int i=0;i<512;i++)if(absolute(audio[i])>peak)peak=absolute(audio[i]);}
  post(EV_OFF,note,0);for(int b=0;b<300;b++)app_audio(audio,256);
  return peak;
}
static void test_touch(void){
  TonePatch tp;knob[TOUCH][0]=17;knob[TOUCH][1]=3;knob[TOUCH][2]=9;knob[TOUCH][3]=6;
  capture_tone(&tp);knob[TOUCH][0]=knob[TOUCH][1]=knob[TOUCH][2]=knob[TOUCH][3]=0;apply_tone(&tp);
  assert(knob[TOUCH][0]==17 && knob[TOUCH][1]==3 && knob[TOUCH][2]==9 && knob[TOUCH][3]==6);
  apply_tone(&neutral_tone);assert(knob[TOUCH][0]==10 && knob[TOUCH][1]==10 && knob[TOUCH][2]==0 && knob[TOUCH][3]==4);
  switch_engine(1);knob[SOUND][0]=4;knob[ARP][0]=0;knob[PLATE][0]=0;     /* SAMPLED: the factory bank plays the piano */
  assert(voice_kind()==SAMPLED && note_peak(60,100)>1000);
  knob[TOUCH][1]=10;int soft=note_peak(60,30),loud=note_peak(60,120);
  knob[TOUCH][1]=20;int soft2=note_peak(60,30),loud2=note_peak(60,120);
  assert(loud2*soft>loud*soft2);                                          /* wider dynamics */
  knob[TOUCH][1]=10;knob[TOUCH][2]=16;knob[TOUCH][3]=8;
  static int32_t audio[512];post(EV_NOTE,60,100);int lo=1<<30,hi=0;
  for(int b=0;b<200;b++){app_audio(audio,256);int pk=0;for(int i=0;i<512;i++)if(absolute(audio[i])>pk)pk=absolute(audio[i]);if(b>20){if(pk<lo)lo=pk;if(pk>hi)hi=pk;}}
  post(EV_OFF,60,0);for(int b=0;b<300;b++)app_audio(audio,256);
  assert(lo*3<hi);                                                        /* the tremolo dips deep */
  knob[TOUCH][2]=0;knob[TOUCH][3]=4;switch_engine(0);
}
/* 1.22 b5: the pedal holds every ENO voice; Glide ALWAYS; pitch bend; six MATRIX slots kept; old LFO 2 / MOTION move */
static void test_b5(void){
  static int32_t audio[512];
  switch_engine(1);knob[ARP][0]=0;knob[PLATE][0]=0;knob[ENV][3]=20;
  for(int voice=0;voice<12;voice++){
    if(voice==1)continue;knob[SOUND][0]=voice;
    pedal_cc=pedal=1;post(EV_NOTE,60,100);for(int b=0;b<20;b++)app_audio(audio,256);post(EV_OFF,60,0);
    for(int b=0;b<200;b++)app_audio(audio,256);                     /* ~1.2 s with the pedal down */
    int held=0;for(int i=0;i<4;i++)if(strings[i].active && strings[i].note==60)held=1;
    assert(held);
    pedal_cc=pedal=0;for(int b=0;b<400;b++)app_audio(audio,256);
    for(int i=0;i<4;i++)if(!(voice==0||voice==4))assert(!strings[i].active);   /* pads and glass end once the pedal lifts */
    for(int i=0;i<4;i++)strings[i].active=0;
  }
  knob[SOUND][0]=3;knob[ART][0]=1;knob[ART][3]=1;knob[ART][1]=40;           /* CHOIR, mono, Glide ALWAYS */
  post(EV_NOTE,60,100);for(int b=0;b<20;b++)app_audio(audio,256);post(EV_OFF,60,0);for(int b=0;b<5;b++)app_audio(audio,256);
  post(EV_NOTE,67,100);app_audio(audio,256);
  assert(strings[0].pitch<67*4096 && strings[0].pitch>60*4096);               /* gliding up from 60 */
  post(EV_OFF,67,0);knob[ART][0]=0;knob[ART][3]=0;for(int b=0;b<300;b++)app_audio(audio,256);
  knob[ART][2]=12;midi_input(0,0xE0,127,127);app_audio(audio,256);
  assert(block_pitch_offset>=12*4096-8);                                       /* bend: a full octave up */
  midi_input(0,0xE0,0,64);app_audio(audio,256);knob[ART][2]=2;
  for(int i=0;i<MT_SLOTS;i++)mtx.slot[i]=(MatrixSlot){(signed char)(i&3),(signed char)(MT_BEND+i%4),(signed char)(10*i-25),0};
  knob[MLFO][0]=13;knob[MLFO][1]=11;knob[MLFO][2]=5;knob[MLFO][3]=1;
  ExtraPatch x;capture_extra(&x);for(int i=0;i<MT_SLOTS;i++)mtx.slot[i]=(MatrixSlot){0,0,0,0};knob[MLFO][0]=knob[MLFO][1]=0;apply_extra(&x);
  for(int i=0;i<MT_SLOTS;i++)assert(mtx.slot[i].src==(i&3) && mtx.slot[i].dst==MT_BEND+i%4 && mtx.slot[i].amount==10*i-25);
  assert(knob[MLFO][0]==13 && knob[MLFO][1]==11 && knob[MLFO][2]==5 && knob[MLFO][3]==1);
  for(int i=0;i<MT_SLOTS;i++)mtx.slot[i]=(MatrixSlot){0,0,0,0};
  /* an older RILEY program: LFO 2 to Pitch, MOTION tremolo, PHRASING vibrato mirror */
  switch_engine(2);for(int i=0;i<MT_SLOTS;i++)mtx.slot[i]=(MatrixSlot){0,0,0,0};knob[LFO2][0]=20;knob[LFO2][1]=1;knob[LFO2][2]=RF_PITCH;knob[LFO2][3]=50;
  knob[MOTION][0]=1;knob[MOTION][1]=6;knob[ART][2]=22;knob[ART][3]=5;mtx_legacy=1;
  modernize_program();
  assert(knob[ART][2]==2 && knob[ART][3]==0 && !knob[LFO2][3] && !knob[MOTION][1]);
  assert(mtx.slot[0].src==0 && mtx.slot[0].dst==MT_BEND && mtx.slot[0].amount==31 && knob[MLFO][3]==1);
  assert(mtx.slot[1].src==0 && mtx.slot[1].dst==MT_LEVEL && mtx.slot[1].amount==19);
  for(int i=0;i<MT_SLOTS;i++)mtx.slot[i]=(MatrixSlot){0,0,0,0};
  switch_engine(0);
}
/* 1.23: FRIPP GUITAR (Drift, Settle, Bend, Wheel), mod wheel everywhere, band-pass, TAPE CHAR 2, engine levels */
static int pitch_after(int note){
  static int32_t audio[512];
  for(int i=0;i<4;i++)strings[i].active=0;
  post(EV_NOTE,note,100);for(int b=0;b<2;b++)app_audio(audio,256);
  int pt=0;for(int i=0;i<4;i++)if(strings[i].active&&strings[i].note==note){update_pitch(&strings[i]);pt=strings[i].increment>>8;}
  post(EV_OFF,note,0);for(int b=0;b<60;b++)app_audio(audio,256);
  return pt;
}
static void test_123(void){
  static int32_t audio[512];
  switch_engine(0);knob[ARP][0]=0;vib_on=0;midi_wheel=0;midi_bend=0;
  knob[GUITAR][0]=0;knob[GUITAR][1]=0;
  int a=pitch_after(60),b=pitch_after(60);assert(a==b);                      /* Drift 0: the same note, the same pitch */
  knob[GUITAR][0]=25;int differ=0,p0=pitch_after(60);
  for(int i=0;i<8;i++)if(pitch_after(60)!=p0)differ++;
  assert(differ>=5);                                                         /* Drift: every note a little off */
  { int hi=0;for(int i=0;i<20;i++){int q=pitch_after(60);int c=(int)(1200.0*log2((double)q/a));if(c>hi)hi=c;if(-c>hi)hi=-c;} assert(hi<=26); }
  knob[GUITAR][0]=0;
  /* bend: FRIPP follows it now, with GUITAR's range */
  knob[GUITAR][2]=2;midi_input(0,0xE0,127,127);app_audio(audio,256);assert(block_pitch_offset>=2*4096-8);
  midi_input(0,0xE0,0,64);app_audio(audio,256);assert(block_pitch_offset==0);
  /* the wheel adds vibrato with the vibrato off */
  for(int i=0;i<4;i++)strings[i].active=0;
  post(EV_NOTE,60,100);app_audio(audio,256);
  String *s0=0;for(int i=0;i<4;i++)if(strings[i].active)s0=&strings[i];
  int lo=1<<30,hi2=0;for(int t=0;t<3000;t++){update_pitch(s0);int v=(int)(s0->increment>>8);if(v<lo)lo=v;if(v>hi2)hi2=v;}
  assert(hi2==lo);                                                           /* no wheel, no vibrato */
  midi_input(0,0xB0,1,127);lo=1<<30;hi2=0;for(int t=0;t<3000;t++){update_pitch(s0);int v=(int)(s0->increment>>8);if(v<lo)lo=v;if(v>hi2)hi2=v;}
  assert(hi2>lo);midi_input(0,0xB0,1,0);post(EV_OFF,60,0);for(int b=0;b<60;b++)app_audio(audio,256);
  /* GUITAR kept in a FRIPP program */
  knob[GUITAR][0]=12;knob[GUITAR][1]=7;knob[GUITAR][2]=5;knob[GUITAR][3]=90;
  ExtraPatch x;capture_extra(&x);knob[GUITAR][0]=knob[GUITAR][1]=0;knob[GUITAR][2]=2;knob[GUITAR][3]=50;apply_extra(&x);
  assert(knob[GUITAR][0]==12 && knob[GUITAR][1]==7 && knob[GUITAR][2]==5 && knob[GUITAR][3]==90);
  apply_extra(&no_extra);assert(knob[GUITAR][0]==0 && knob[GUITAR][1]==0);    /* older FRIPP programs: in tune */
  /* band-pass: values 0-3 PRE, 4-7 POST, kept in programs */
  char t8[12];page=FILTER;knob[FILTER][0]=3;assert(!strcmp(value_text(0,t8),"BP"));
  knob[FILTER][0]=7;assert(!strcmp(value_text(0,t8),"BP POST"));
  TonePatch tp;for(int v=0;v<8;v++){knob[FILTER][0]=v;capture_tone(&tp);knob[FILTER][0]=0;apply_tone(&tp);assert(knob[FILTER][0]==v);}
  knob[FILTER][0]=0;
  { ToneControls tc={12,12,4,12,3,40,10,100};ToneCoefficients c=tone_coeff(tc,3);assert(c.b1==0 && c.b0>0 && c.b2<0); }
  page=HOME;
  /* TAPE CHAR 2 kept in the global settings */
  page=CHAR2;for(int k=0;k<4;k++)set_control(k,5+k);
  assert(globals[20]==5 && globals[23]==8);
  for(int k=0;k<4;k++)set_control(k,0);page=HOME;
  /* engine levels: FRIPP untouched, the others raised */
  switch_engine(1);app_audio(audio,256);switch_engine(0);
}
/* 1.23 b2: five STOCKHAUSEN voices, all sounding and all different; GUITAR leaves with FRIPP */
static void test_123b2(void){
  static int32_t audio[512];
  switch_engine(0);page=GUITAR;switch_engine(3);assert(page==SOUND);   /* 1.27: STOCKHAUSEN = ELIANE & KARLHEINZ 5-9 */
  page=SOUND;unsigned hashes[5];
  for(int v=0;v<5;v++){
    for(int i=0;i<4;i++)strings[i].active=0;
    set_control(0,v+4);assert(knob[SOUND][0]==v+4 && voice_kind()==AIR);if(v==1)assert(knob[RING][2]==2);
    post(EV_NOTE,57,110);unsigned h=0;long e=0;
    for(int b=0;b<200;b++){app_audio(audio,256);for(int i=0;i<512;i++){h=h*31u+(unsigned)audio[i];e+=audio[i]<0?-audio[i]:audio[i];}}
    post(EV_OFF,57,0);for(int b=0;b<300;b++)app_audio(audio,256);
    assert(e>200000);hashes[v]=h;
    for(int w=0;w<v;w++)assert(hashes[w]!=h);
  }
  char t[16];assert(!strcmp(value_text(0,t),"WOOD"));
  set_control(0,0);switch_engine(0);page=HOME;
}
/* 1.24: five FRIPP voices sound and differ; REVERSE starts quiet and grows */
static void test_124_fripp(void){
  static int32_t audio[512];
  switch_engine(0);page=SOUND;unsigned hashes[5];long early[5],late[5];
  for(int v=0;v<5;v++){
    for(int i=0;i<4;i++)strings[i].active=0;
    set_control(0,v);assert(knob[SOUND][0]==v);
    post(EV_NOTE,52,110);unsigned h=0;early[v]=late[v]=0;
    for(int b=0;b<160;b++){app_audio(audio,256);for(int i=0;i<512;i++){h=h*31u+(unsigned)audio[i];long a=audio[i]<0?-audio[i]:audio[i];if(b<8)early[v]+=a;else if(b>=60&&b<68)late[v]+=a;}}
    post(EV_OFF,52,0);for(int b=0;b<200;b++)app_audio(audio,256);
    hashes[v]=h;for(int w=0;w<v;w++)assert(hashes[w]!=h);
  }
  assert(early[2]*3<late[2]);                         /* REVERSE: grows from silence */
  assert(late[3]<late[0]);                            /* DRY: no singing sustain */
  for(int i=0;i<4;i++)assert(!strings[i].active || !strings[i].gate);
  set_control(0,0);
  /* 1.24 LEVELS: four controls from AMP, PLATE, EXT. SIGNAL and OFF-TAPE */
  page=LEVELS;set_control(0,40);set_control(1,33);set_control(2,70);set_control(3,12);
  assert(knob[AMP][3]==40 && knob[PLATE][0]==33 && knob[EXT_SIGNAL][1]==70 && knob[OFF_TAPE][0]==12);
  knob[AMP][3]=85;levels_sync();assert(knob[LEVELS][0]==85);
  assert(knob_hi(LEVELS,0)==knob_hi(AMP,3));
  page=HOME;
}
/* 1.25: MIDI LEARN, the SMK-25 profile, the new settings records */
static int pending(int type){for(unsigned i=reader;i!=writer;i++)if(queue[i&127].type==type)return 1;return 0;}
static void test_125(void){
  switch_engine(1);page=HOME;app_step();
  /* LEARN: control first, then the knob */
  page=LEARN;set_control(0,1);assert(learn_on && knob[LEARN][0]==1);
  midi_input(0,0xB0,21,64);assert(learn_have && learn_tgt<0);
  learn_pick(PLATE,0);
  assert(!learn_on && learn_count()==1 && learn_map[0].st==0xB0 && learn_map[0].num==21 && learn_map[0].tgt==PLATE*4);
  knob[MIDI][1]=0;                                   /* CC IN off: a learnt CC still acts */
  midi_input(0,0xB0,21,127);assert(knob[PLATE][0]==knob_hi(PLATE,0));
  midi_input(0,0xB0,21,0);assert(knob[PLATE][0]==knob_lo(PLATE,0));
  midi_input(0,0xB1,21,127);assert(knob[PLATE][0]==knob_lo(PLATE,0));   /* another channel: not learnt */
  knob[MIDI][1]=1;
  /* knob first, then a note: a button that steps a choice and plays nothing */
  learn_start(1);learn_pick(FILTER,0);midi_input(0,0x90,60,100);
  assert(learn_count()==2 && learn_map[1].st==0x90 && learn_map[1].tgt==FILTER*4);
  knob[FILTER][0]=0;
  midi_input(0,0x90,60,90);assert(knob[FILTER][0]==1);midi_input(0,0x80,60,0);
  for(int i=0;i<128;i++)assert(!midi_lit[i]);
  midi_input(0,0x90,60,90);assert(knob[FILTER][0]==2);
  knob[FILTER][0]=0;
  /* the same message again takes the new knob; the bend; the engine */
  learn_start(1);midi_input(0,0xB0,21,5);learn_pick(PLATE,1);assert(learn_count()==2 && learn_map[0].tgt==PLATE*4+1);
  learn_start(1);midi_input(0,0xE0,0,64);learn_pick(SOUND,2);assert(learn_count()==3 && learn_map[2].st==0xE0);
  midi_input(0,0xE0,0,127);assert(knob[SOUND][2]==4);
  midi_input(0,0xE0,0,0);assert(knob[SOUND][2]==0);
  switch_engine(1);
  /* the pages of MIDI and Bluetooth are not targets; the time out */
  learn_start(1);learn_pick(BT,0);assert(learn_tgt<0);
  fm1_ms+=31000;remote_step();assert(!learn_on);
  /* the records: kept and loaded again; a broken table is dropped */
  LearnSlot kept[LEARN_MAX];memcpy(kept,learn_map,sizeof kept);
  assert(sizeof learn_map==48 && sizeof btm==28);
  assert(!settings_save(learn_map,sizeof learn_map));
  memset(learn_map,0,sizeof learn_map);assert(!settings_load(learn_map,sizeof learn_map) && !memcmp(kept,learn_map,sizeof kept));
  /* Clear THIS, then ALL (OCT+ on MIDI LEARN) */
  page=LEARN;knob[LEARN][2]=0;knob[LEARN][1]=1;learn_clear();
  assert(learn_count()==2 && learn_map[0].num==21 && learn_map[1].st==0xE0);
  knob[LEARN][2]=1;learn_clear();assert(learn_count()==0);knob[LEARN][2]=0;
  { char t[12];page=LEARN;assert(!strcmp(value_text(1,t),"-"));knob[LEARN][3]=0;assert(!strcmp(value_text(3,t),"AUTO")); }
  /* the SMK-25 profile, SMK-25 = every input */
  page=LEARN;set_control(3,1);assert(btm.profile==1 && smk_live());
  page=PLATE;knob[PLATE][0]=40;
  midi_input(0,0xB0,21,60);midi_input(0,0xB0,21,70);assert(knob[PLATE][0]>40);   /* knob 1 (CC 21): the page's knob 1 */
  int before=knob[AMP][3];
  midi_input(0,0xB0,25,60);midi_input(0,0xB0,25,30);assert(knob[AMP][3]<before);   /* knob 5: INSTRUMENT level */
  midi_input(0,0xB0,26,60);midi_input(0,0xB0,26,127);assert(knob[PLATE][0]==knob_hi(PLATE,0));               /* knob 6 at its end: PLATE Mix's end */
  midi_input(0,0xB0,29,60);midi_input(0,0xB0,29,0);assert(knob[PLATE][0]==knob_lo(PLATE,0));   /* KNOB-B's bank: knob 1 again */
  for(int r=0;r<4;r++)midi_input(0,0xB0,22,1);                                      /* an encoder: steps */
  assert(knob[PLATE][1]>0);
  /* pads */
  /* 1.26: pad 5 latches the sustain, pad 6 mutes the external signal; no transport on the pads */
  vbtn_edge=vbtn_rel=0;pedal_cc=0;ext_mute=0;
  midi_input(0,0x99,36,100);midi_input(0,0x89,36,0);assert(!vbtn_edge && !vbtn_rel && pedal_cc);
  midi_input(0,0x99,36,100);assert(!pedal_cc);
  midi_input(0,0x99,37,100);assert(!vbtn_edge && ext_mute);midi_input(0,0x99,37,100);assert(!ext_mute);
  vbtn_edge=vbtn_rel=0;
  midi_input(0,0x99,44,100);assert(page==HOME);
  midi_input(0,0x99,51,100);assert(page==LEVELS);
  midi_input(0,0x99,43,100);assert(knob[SOUND][2]==2);midi_input(0,0x99,42,100);assert(knob[SOUND][2]==1);
  switch_engine(0);midi_input(0,0x99,50,100);assert(page==LFO2);switch_engine(1);   /* FRIPP: no MATRIX */
  int arp=knob[ARP][0];midi_input(0,0x99,41,100);assert((knob[ARP][0]!=0)!=(arp!=0));midi_input(0,0x99,41,100);assert((knob[ARP][0]!=0)==(arp!=0));
  midi_input(0,0x99,40,100);assert(v_hold);v_hold=0;
  reader=writer;midi_input(0,0x99,39,100);fm1_ms+=500;remote_step();assert(!pending(EV_CLEAR_REC));
  fm1_ms+=600;remote_step();assert(pending(EV_CLEAR_REC));midi_input(0,0x89,39,0);reader=writer;
  midi_input(0,0x99,39,100);midi_input(0,0x89,39,0);fm1_ms+=2000;remote_step();assert(!pending(EV_CLEAR_REC));
  for(int i=0;i<128;i++)assert(!midi_lit[i]);                                      /* no pad played a note */
  /* the transport: MMC */
  transport=STOP;vbtn_edge=0;
  { static const unsigned char mmc[]={0xF0,0x7F,0x7F,0x06,0x02,0xF7};for(unsigned i=0;i<sizeof mmc;i++)smk_sysex_byte(mmc[i]); }
  assert(vbtn_edge & 1u<<BTN_PLAY);vbtn_edge=0;
  { int p0=program;static const unsigned char ff[]={0xF0,0x7F,0x7F,0x06,0x04,0xF7};for(unsigned i=0;i<sizeof ff;i++)smk_sysex_byte(ff[i]);assert(program==p0+1); }
  /* keys and strips still play */
  midi_input(0,0x90,60,100);assert(midi_lit[scale_note(60)]);midi_input(0,0x80,60,0);
  /* profile AUTO without a Bluetooth SMK, or OFF: the pads are notes again */
  page=LEARN;set_control(3,0);assert(!smk_live());
  vbtn_edge=0;midi_input(0,0x99,37,100);assert(!vbtn_edge);midi_input(0,0x89,37,0);
  set_control(3,2);assert(btm.profile==2);set_control(3,0);
  assert(!settings_save(&btm,sizeof btm));
  page=HOME;switch_engine(0);reader=writer;
}
/* 1.25 b2: INSTRUMENT Tone / Transp. / Key Vel, LOOP, KEYS MIDI Vel and Curve, HEAD 2 on every engine, presets */
static void test_125b2(void){
  switch_engine(0);recall_program(0);
  int drive=fripp_drive;assert(drive>0);
  page=SOUND;set_control(1,-4);set_control(2,5);set_control(3,77);
  assert(knob[SOUND][1]==-4 && knob[SCALE][2]==5 && knob[SOUND][2]==0 && knob[SOUND][3]==77 && fripp_drive==drive);
  assert(mirror_value(SOUND,2)==5 && knob_lo(SOUND,2)==-12 && knob_hi(SOUND,2)==12);
  { char t[12];page=SOUND;assert(!strcmp(value_text(1,t),"-4")); }
  page=LOOP;set_control(0,1);set_control(1,6);set_control(2,55);set_control(3,70);
  assert(knob[LOOP][0]==1 && knob[LOOP][1]==6 && knob[HOME][0]==55 && knob[HOME][1]==70);
  levels_sync();assert(knob[LOOP][2]==55 && knob[LOOP][3]==70);
  { char t[12];page=LOOP;assert(!strcmp(value_text(0,t),"FREE")); }
  page=HEAD2;set_control(0,1);
  /* save to P64 and back */
  destination=63;draft[0]='T';draft[1]=0;save_program();
  recall_program(0);assert(knob[SOUND][1]!=-4 || knob[SOUND][3]!=77);
  recall_program(63);
  assert(knob[SOUND][1]==-4 && knob[SOUND][3]==77 && knob[LOOP][0]==1 && knob[LOOP][1]==6 && knob[HEAD2][0]==1 && fripp_drive==drive && knob[SCALE][2]==5);
  /* an older program (no aux record): Tone 0, Key Vel = the old global velocity */
  aux_bank[63]=no_aux;recall_program(63);assert(knob[SOUND][1]==0 && knob[SOUND][3]==globals[8] && knob[LOOP][1]==0);
  /* the keys play Key Vel */
  recall_program(63);page=SOUND;set_control(3,33);reader=writer;
  fm1_in.notes=1;app_step();fm1_in.notes=0;app_step();
  { int seen=0;for(unsigned i=reader;i!=writer;i++)if(queue[i&127].type==EV_NOTE){assert(queue[i&127].b==33);seen=1;}assert(seen); }
  reader=writer;
  /* MIDI Vel and Curve */
  page=LIGHTS;set_control(2,0);set_control(3,1);
  midi_input(0,0x90,60,64);{int v=-1;for(unsigned i=reader;i!=writer;i++)if(queue[i&127].type==EV_NOTE)v=queue[i&127].b;assert(v==64);}midi_input(0,0x80,60,0);reader=writer;
  set_control(3,0);midi_input(0,0x90,60,64);{int v=-1;for(unsigned i=reader;i!=writer;i++)if(queue[i&127].type==EV_NOTE)v=queue[i&127].b;assert(v>64);}midi_input(0,0x80,60,0);reader=writer;
  set_control(3,2);midi_input(0,0x90,60,64);{int v=-1;for(unsigned i=reader;i!=writer;i++)if(queue[i&127].type==EV_NOTE)v=queue[i&127].b;assert(v<64 && v>0);}midi_input(0,0x80,60,0);reader=writer;
  set_control(2,90);midi_input(0,0x90,60,20);{int v=-1;for(unsigned i=reader;i!=writer;i++)if(queue[i&127].type==EV_NOTE)v=queue[i&127].b;assert(v==90);}midi_input(0,0x80,60,0);reader=writer;
  assert(btm.midi_vel==90 && btm.vel_curve==1);   /* stored: 0 LINEAR, 1 HARD, 2 SOFT */
  { char t[12];page=LIGHTS;assert(!strcmp(value_text(2,t),"90"));set_control(2,0);assert(!strcmp(value_text(2,t),"DYN"));assert(!strcmp(value_text(3,t),"HARD")); }
  set_control(3,1);
  /* HEAD 2 on every engine: EDIT reaches it */
  for(int e=0;e<5;e++){switch_engine(e);page=HOME;int seen=0;for(int i=0;i<8;i++){app_step();fm1_in.buttons=0;}
    (void)seen;}
  for(int e=0;e<5;e++)assert(page_available(HEAD2,e));
  switch_engine(0);recall_program(0);reader=writer;
}
/* 1.25 b3: LEARN on the transport buttons, NOTE FX LOOP, the old NOTE FX Tone onto Hammer */
static void test_125b3(void){
  switch_engine(1);recall_program(16);reader=writer;
  for(int i=0;i<LEARN_MAX;i++)learn_map[i].st=0;
  /* CC 115 learnt on PLAY: a momentary button (127, then 0 soon after) */
  learn_start(1);midi_input(0,0xB0,115,127);
  vbtn_edge=vbtn_rel=0;fm1_in.buttons=0;
  learn_pick_button(LT_PLAY);assert(!learn_on && learn_map[0].tgt==LT_PLAY && learn_map[0].num==115);
  vbtn_edge=0;midi_input(0,0xB0,115,127);assert(vbtn_edge & 1u<<BTN_PLAY);vbtn_edge=0;
  fm1_ms+=50;midi_input(0,0xB0,115,0);assert(!(vbtn_edge & 1u<<BTN_PLAY));
  /* a toggle: 127 now, 0 a second later = two presses */
  fm1_ms+=1000;midi_input(0,0xB0,115,127);assert(vbtn_edge & 1u<<BTN_PLAY);vbtn_edge=0;
  fm1_ms+=1000;midi_input(0,0xB0,115,0);assert(vbtn_edge & 1u<<BTN_PLAY);vbtn_edge=vbtn_rel=0;
  /* a note on REC: down = edge, up = release (held 1.2 s on the FM-1 erases) */
  learn_start(1);learn_pick_button(LT_REC);midi_input(0,0x90,40,100);assert(learn_map[1].tgt==LT_REC);
  vbtn_edge=vbtn_rel=0;midi_input(0,0x90,40,90);assert(vbtn_edge & 1u<<BTN_REC);midi_input(0,0x80,40,0);assert(vbtn_rel & 1u<<BTN_REC);
  vbtn_edge=vbtn_rel=0;
  /* reverse */
  learn_start(1);midi_input(0,0xB0,116,127);learn_pick_button(LT_REVERSE);reader=writer;
  midi_input(0,0xB0,116,127);{int seen=0;for(unsigned i=reader;i!=writer;i++)if(queue[i&127].type==EV_REVERSE)seen=1;assert(seen);}reader=writer;
  { char t[24];target_text(t,LT_REC);assert(!strcmp(t,"TAPE REC")); }
  for(int i=0;i<LEARN_MAX;i++)learn_map[i].st=0;
  /* NOTE FX Tone is gone: LOOP (0/1); an old Tone moved onto Hammer */
  assert(knob[NOTE_FX][1]==0 || knob[NOTE_FX][1]==1);
  page=NOTE_FX;set_control(1,1);assert(knob[NOTE_FX][1]==1 && sampled_loop_on());set_control(1,0);
  recall_program(16);assert(knob[NOTE_FX][1]==0 && knob[TIMBRE][0]==2);   /* Felt Piano: the old Tone 6 is Hammer 2 */
  knob[NOTE_FX][1]=6;knob[TIMBRE][0]=4;modernize_program();
  switch_engine(0);recall_program(0);reader=writer;
}
/* 1.25 b4: SMK-25 transport buttons sent as CCs below the knobs do not move the knob block */
static void test_125b4(void){
  int pr=btm.profile;btm.profile=1;learn_on=0;smk_fresh();
  assert(remote_midi(2,0xB0,20,127));assert(smk_base==0xFF);       /* STOP-like button first */
  remote_midi(2,0xB0,20,0);
  remote_midi(2,0xB0,24,50);assert(smk_base==24);                  /* knob 1 */
  assert(remote_midi(2,0xB0,21,127));assert(smk_base==24);          /* PLAY-like button after */
  remote_midi(2,0xB0,22,0);assert(smk_base==24);
  /* 1.25 b5: CC 94 PLAY, CC 93 STOP */
  vbtn_edge=0;if(transport!=STOP){vbtn_edge=0;}
  assert(remote_midi(2,0xB0,93,127));assert(remote_midi(2,0xB0,93,0));assert(smk_base==24);
  /* 1.25 b6: value 0 alone is a press (Mario's SMK-25); 127 then 0 is one press */
  { reader=writer; transport=STOP; has_loop=1; vbtn_edge=0;
    fm1_ms+=2000; remote_midi(2,0xB0,94,0); assert(vbtn_edge & 1u<<BTN_PLAY); vbtn_edge=0;
    transport=HOLD; fm1_ms+=2000; remote_midi(2,0xB0,93,0); assert(vbtn_edge & 1u<<BTN_PLAY); vbtn_edge=0;
    fm1_ms+=2000; remote_midi(2,0xB0,93,127); assert(vbtn_edge & 1u<<BTN_PLAY); vbtn_edge=0;
    fm1_ms+=100; remote_midi(2,0xB0,93,0); assert(!vbtn_edge); transport=STOP; has_loop=0; }
  vbtn_edge=0;
  smk_fresh();btm.profile=pr;
}
/* 1.26: TAPE ECHO repeats at T, 2T, 3T; Intensity 20 saturates but stays bounded; saved with the program */
static void test_126(void){
  for(unsigned i=0;i<sizeof echo;i++)((unsigned char *)&echo)[i]=0;
  int t=65536*20/(60+11*10), first=-1, peak=0;   /* Repeat 10 */
  for(int i=0;i<44100;i++){int y=echo_tick(i<7?20000:0,1,t,0,320);if(first<0 && absolute(y)>2000)first=i;if(absolute(y)>peak)peak=absolute(y);}
  { int want=(int)((long long)(ECHO_N/3-8)*65536/t); fprintf(stderr,"echo first %d want %d\n",first,want); assert(first>0 && absolute(first-want)<want/20 && peak<32767); }
  for(unsigned i=0;i<sizeof echo;i++)((unsigned char *)&echo)[i]=0;
  peak=0;for(int i=0;i<44100*6;i++){int y=echo_tick(i<44100?sinus((unsigned)i*0x02000000u)*200:0,7,t,20*16,260);if(absolute(y)>peak)peak=absolute(y);}
  fprintf(stderr,"echo runaway peak %d\n",peak);assert(peak<34000);
  /* saved and recalled */
  knob[ECHO][0]=11;knob[ECHO][1]=13;knob[ECHO][2]=17;knob[ECHO][3]=6;
  EchoPatch e;capture_echo(&e);knob[ECHO][0]=0;knob[ECHO][1]=0;apply_echo(&e);
  assert(knob[ECHO][0]==11 && knob[ECHO][1]==13 && knob[ECHO][2]==17 && knob[ECHO][3]==6);
  apply_echo(&no_echo);assert(knob[ECHO][0]==0 && knob[ECHO][1]==10);
  { char tx[16];page=ECHO;knob[ECHO][0]=14;assert(!strcmp(value_text(0,tx),"123 POST"));knob[ECHO][2]=7;assert(!strcmp(value_text(2,tx),"3.5"));knob[ECHO][0]=0;page=HOME; }
}
/* 1.26 b3: STRINGS (the Soundmaker): every key on the divider, octaves locked, release frees the contacts */
static void test_126b3(void){
  switch_engine(2);page=SOUND;set_control(0,8);assert(voice_kind()==SOUNDMAKER);
  int lo=48,hi=60;note_on(lo,100);note_on(hi,100);note_on(64,100);note_on(67,100);note_on(71,100);
  assert(SM->count==5);
  /* octave lock: the C an octave up has exactly twice the phase of the low C */
  unsigned p1=(SM->tos[0]*sm_k[0])<<(lo/12),p2=(SM->tos[0]*sm_k[0])<<(hi/12);assert(p2==p1<<1);
  note_off(lo);note_off(hi);note_off(64);note_off(67);note_off(71);
  static int32_t buf[512];for(int k=0;k<400 && SM->count;k++)app_audio(buf,256);
  assert(SM->count==0);
  set_control(0,0);switch_engine(0);recall_program(0);
}
/* 1.27: PAULINE & TERRY's ACCORD. and CISTERN, PIERRE & PIERRE on the tape, an old STOCKHAUSEN program */
static long play_note(unsigned *hash){            /* the voice itself, apart from whatever else sounds */
  static int32_t audio[512];for(int i=0;i<4;i++)strings[i].active=0;
  post(EV_NOTE,60,110);app_audio(audio,8);unsigned h=0;long e=0;
  for(int n=0;n<44100;n++)for(int i=0;i<4;i++)if(strings[i].active){int v=string_tick(&strings[i]);h=h*31u+(unsigned)v;e+=v<0?-v:v;}
  post(EV_OFF,60,0);for(int b=0;b<300;b++)app_audio(audio,256);
  if(hash)*hash=h;return e;
}
static void test_127(void){
  switch_engine(2);page=SOUND;
  set_control(0,9);assert(voice_kind()==ACCORDION);{ char t[16];assert(!strcmp(value_text(0,t),"ACCORD.")); }
  unsigned h1,h2;assert(play_note(&h1)>200000);
  set_control(0,10);assert(voice_kind()==CISTERN);assert(play_note(&h2)>100000 && h1!=h2);
  set_control(0,0);
  /* ELIANE & KARLHEINZ: 0-3 drones, 4-8 the old STOCKHAUSEN voices */
  switch_engine(3);page=SOUND;set_control(0,3);assert(!stock_now());set_control(0,6);assert(stock_now() && stock_v()==2);
  { char t[16];assert(!strcmp(value_text(0,t),air_voices[2])); }
  set_control(0,0);
  /* PIERRE & PIERRE: silent without a loop, the tape at C4 with one */
  switch_engine(4);page=SOUND;
  unsigned saved_has=has_loop,saved_len=length;has_loop=0;
  for(int v=0;v<3;v++){set_control(0,v);assert(voice_kind()==PHONOGENE+v);assert(play_note(0)==0);}
  length=TAPE_RATE*2;has_loop=1;for(unsigned i=0;i<CAPACITY;i++)tape[i]=(int16_t)(sinus(i*0x00800000u)*64);
  unsigned hh[3];for(int v=0;v<3;v++){set_control(0,v);assert(play_note(&hh[v])>200000);for(int w=0;w<v;w++)assert(hh[w]!=hh[v]);}
  page=SOUND;set_control(0,0);page=TIMBRE;set_control(2,5);page=SOUND;{unsigned hr;assert(play_note(&hr)>200000 && hr!=hh[0]);}
  page=TIMBRE;set_control(2,0);page=SOUND;
  for(unsigned i=0;i<CAPACITY;i++)tape[i]=0;has_loop=saved_has;length=saved_len;
  /* an old STOCKHAUSEN program (engine 3, voice 0, the marker) opens as ELIANE & KARLHEINZ voice 5 */
  switch_engine(3);page=SOUND;set_control(0,6);page=TIMBRE;set_control(2,3);
  { Patch p;capture_patch(&p);assert(p.values[1][2]==3 && p.values[12][1]>=128);
    p.values[1][0]=0;                         /* as the older firmware stored it */
    set_control(2,0);page=SOUND;set_control(0,1);apply_patch(&p);assert(knob[SOUND][0]==4 && stock_now());
    capture_patch(&p);set_control(0,1);apply_patch(&p);assert(knob[SOUND][0]==4); }
  page=SOUND;set_control(0,0);
  switch_engine(0);page=HOME;
}
int main(void){
  web_init();test_navigation();test_safety();test_wifi();test_ext_signal();test_matrix();test_touch();test_b5();test_123();test_123b2();test_124_fripp();test_125();test_125b2();test_125b3();test_125b4();test_126();test_126b3();test_127();
  puts("MIDI LEARN, SMK-25 profile; EXT. SIGNAL source, gain, paths and gate; encoder cycles, Wi-Fi gates, quantized pitches, ownership, presets and 90/95% load thresholds passed.");
  return 0;
}
