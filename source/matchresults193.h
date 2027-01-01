/* Presentation-only results; independent per-difficulty personal best file. */
static int resultready193, resultchoice193, resultbest193, resultaward193;
static Uint32 resultat193;
static int resultdetail200;
static void resultreset193(void){resultready193=resultchoice193=resultbest193=resultaward193=resultdetail200=0;}
static void resultbegin193(void){
 if(resultready193)return;
 resultready193=1;resultat193=SDL_GetTicks();musicpanel=0;
 if(m.done<=0)return;
 if(custommatch94){return;} /* Custom results retain their existing record service. */
 char name[64],path[1024],tmp[1040]; unsigned best=0,ms=m.until-matchbegun;
 snprintf(name,sizeof name,"MATCH_BEST193_%d_%d.DAT",m.difficulty,m.scoring199?2:(puzzle191!=0));path65(path,name);
 FILE*f=fopen(path,"r");if(f){if(fscanf(f,"%u",&best)!=1){fclose(f);return;}fclose(f);}
 if(best&&ms>=best)return;
 snprintf(tmp,sizeof tmp,"%s.tmp",path);f=fopen(tmp,"w");if(!f)return;
 int ok=fprintf(f,"%u\n",ms)>0; if(fclose(f))ok=0;
 if(ok&&MoveFileExA(tmp,path,MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH))resultbest193=best?2:1;else remove(tmp);
}
static void resultdraw193(void){
 resultbegin193(); const int*p=hpal[hp49];char q[80];float t=ha49?clampf((SDL_GetTicks()-resultat193)/1500.f,0,1):1;
 rect(0,0,1280,720,p[0]);
 if(!resultdetail200){for(int i=0;i<3;i++){float u=ha49?(SDL_GetTicks()-resultat193)*.00035f:0;int id=m.ids[m.target[i]];SDL_Texture*tex=pack&&*windows_name(id)?art:arcade;if(tex){Uint8 old;SDL_GetTextureAlphaMod(tex,&old);SDL_SetTextureAlphaMod(tex,24);icon_angle(65+i*430+35*sinf(u+i),105+35*cosf(u+i),220,(Cell){id,0,0,0},12*sinf(u+i));SDL_SetTextureAlphaMod(tex,old);}}}
 snprintf(q,sizeof q,"MATCH-3 THINGS / %s",custommatch94?"CUSTOM":names[m.difficulty]);hcenter49(18,2,q,p[4]);hcenter49(48,5,resultdetail200?"PUZZLE STATISTICS":m.done>0?"PUZZLE COMPLETE!":(m.done==-2?"NO VALID MOVES":"OUT OF MOVES"),m.done>0?0x79d8ad:0xf2d36a);
 int complete=0;for(int i=0;i<3;i++)complete+=!m.goal[i];
 unsigned largest=m.stats.runs[3]?6:m.stats.runs[2]?5:m.stats.runs[1]?4:m.stats.runs[0]?3:0;
 unsigned vals[]={ (m.until-matchbegun)/1000,(unsigned)(m.budget>m.moves?m.budget-m.moves:0),(unsigned)complete,m.stats.cleared,m.stats.longest_chain,largest,m.stats.runs[1],m.stats.runs[2]+m.stats.runs[3],m.stats.multi_run_turns};
 const char*labels[]={"TIME TAKEN","MOVES LEFT","OBJECTIVES","THINGS COLLECTED","LONGEST CASCADE","LARGEST MATCH","MATCHES OF FOUR","MATCHES OF FIVE+","MULTI MATCH TURNS"};
 const int ids[]={83,84,56,50,64,0,2,55,54};int n=0;
 if(resultdetail200){
 for(int i=0;i<9;i++){if(i>=4&&!vals[i])continue;int x=42+n%3*400,y=135+n/3*103;n++;rect(x,y,388,94,p[1]);int z=54+(ha49?(int)(5*sinf(t*3.14159f)):0);icon(x+18,y+20,z,(Cell){ids[i],0,0,0});unsigned v=(unsigned)(vals[i]*t);if(i==0)snprintf(q,sizeof q,"%u:%02u",v/60,v%60);else if(i==2)snprintf(q,sizeof q,"%u / 3",v);else snprintf(q,sizeof q,i==5&&v==6&&largest==6?"%u+":"%u",v);fittext131(x+88,y+8,290,40,4,q,p[3],0);fittext131(x+88,y+53,290,29,2,labels[i],p[4],0);}
 fittext131(300,570,680,60,3,"BACK TO RESULTS",p[4],1);return;}
 int highlight=m.stats.longest_chain>1?4:largest>3?5:3;
 if(ha49&&t>=1){int choices[4],count=0;choices[count++]=highlight;if(highlight!=3)choices[count++]=3;if(highlight!=5&&largest>3)choices[count++]=5;if(m.stats.multi_run_turns)choices[count++]=8;highlight=choices[((SDL_GetTicks()-resultat193)/4500)%count];}
 int shown[]={0,1,highlight};for(int j=0;j<3;j++){int i=shown[j],x=230+j*410;int z=94+(ha49?(int)(5*sinf(t*3.14159f)):0);icon(x-z/2,145,z,(Cell){ids[i],0,0,0});unsigned v=(unsigned)(vals[i]*t);if(i==0)snprintf(q,sizeof q,"%u:%02u",v/60,v%60);else if(i==4)snprintf(q,sizeof q,"%uX",v);else snprintf(q,sizeof q,"%u",v);fittext131(x-180,255,360,65,5,q,p[3],1);fittext131(x-190,325,380,34,3,labels[i],p[4],1);}
 if(resultbest193){awardart108(310,365,42,2,AWARD_TROPHY108,0,0);fittext131(360,365,560,42,3,resultbest193==2?"NEW PERSONAL BEST TIME":"FIRST PERSONAL BEST TIME",0xffd35b,1);}
 if(resultaward193){awardart108(310,365,42,awardtier108(12),awardclass108(12),0,0);fittext131(360,365,560,42,3,"THE EXPERIMENTER - EARNED",0xffd35b,1);}
 rect(80,430,1120,2,p[2]);const char*buttons[]={"PLAY THE PUZZLE AGAIN","VIEW STATISTICS","BACK TO MAIN MENU"};for(int i=0;i<3;i++){int y=450+i*78;rect(300,y,680,65,resultchoice193==i?p[2]:p[1]);if(resultchoice193==i)rect(300,y+61,680,4,p[4]);fittext131(310,y+5,660,52,3,buttons[i],p[4],1);}
 if(custommatch94&&checkpoint_error142)fittext131(42,600,1196,25,2,"CHECKPOINT SAVE FAILED - RETRYING",0xff5555,1);
}
static void resultaction193(int a){if(resultdetail200){if(a==0||a==7)resultdetail200=0;return;}if(a>=1&&a<=4){resultchoice193=(resultchoice193+((a==1||a==4)?2:1))%3;return;}if(a==7)resultchoice193=2;else if(a!=0)return;if(custommatch94&&checkpoint_error142)return;int choice=resultchoice193;if(choice==0){mseed=m.seed;mdiff=m.difficulty;puzzle191=m.scoring199?2:puzzle191;if(custommatch94){customrule200=m.scoring199;force136=1;}launchmatch();force136=0;}else if(choice==1){resultdetail200=1;}else{screen=7;menu=2;}}
static void resultclick193(int x,int y){if(resultdetail200){if(y>=550)resultdetail200=0;return;}if(x<300||x>=980||y<450||y>=684)return;int i=(y-450)/78;if((y-450)%78<65){resultchoice193=i;resultaction193(0);}}
