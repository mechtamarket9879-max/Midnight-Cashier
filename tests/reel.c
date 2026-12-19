
// Capture highlights via normal game input. Cuts omit lines and walking, no gameplay state changes.
#define MC_TEST 1
#include "../src/game.c"
#include <assert.h>
#include <fcntl.h>
#include <io.h>
static FILE *audio;
static bool record=true, dry=false;
static int ticks,nFrames;
static void update(Input k){
    step(k,1.f/30);
    if(++ticks>14500||z.mode==BROKEN){
        fprintf(stderr,"Interrupted at tick %d, game state %d\n",ticks,z.mode);exit(3);
    }
    if(!record)return;
    if(!dry){
        render();
        int16_t pcm[735];mix_audio(pcm,735);
        if(fwrite(pixels,sizeof(Col),W*H,stdout)!=W*H)exit(4);
        fwrite(pcm,2,735,audio);
    }
    nFrames++;
}
static void rest(int n){while(n-->0)update((Input){0});}
static void push(int a,int b){
    Input k={0};
    if(a>=0)k.key[0][a]=true;
    if(b>=0)k.key[1][b]=true;
    update(k);
}
static void go(void){
    for(int j=0;j<230&&z.mode==WALK;j++){
        Input k={0};
        for(int i=0;i<2;i++)if(!z.engaged[i]){
            Landmark goal=sets[z.scene].spot[i];
            Player p=g.p[i];int x=2*goal.x-p.x,y=2*goal.y-p.y;
            if(abs(x)>10)k.key[i][x<0?NAV_L:NAV_R]=true;
            if(abs(y)>10)k.key[i][y<0?NAV_U:NAV_D]=true;
            if(abs(x)<=10&&abs(y)<=10)k.key[i][ACT]=true;
        }
        update(k);
    }
    if(z.mode==WALK)exit(1);
}
static int showCue(void){
    switch(z.beat){
        case INTRO:return z.line>=3&&z.line<=9;
        case BANK:return z.line==0||z.line==2;
        case FIRSTKEY:return z.line<=3;
        case STREET:return z.line==0||z.line==1||z.line==2;
        case INSIDE:return z.line==0||z.line==1;
        case MOUSE:return z.line==1||z.line==2||z.line==5;
        case CALL:return z.line==1;
        case RUN:return z.line>=2;
        default:return 0;
    }
}
int main(int argc,char **argv){
    dry=argc>1;
    if(!dry){_setmode(_fileno(stdout),_O_BINARY);audio=fopen("build/scene.pcm","wb");if(!audio)return 2;}
    init(117);
    rest(96);push(-1,ACT);
    int last=-1;
    while(z.mode!=CREDITS){
        if((int)z.mode!=last){last=z.mode;fprintf(stderr,"%d.%02d  ch=%d mode=%d\n",nFrames/30,nFrames%30*100/30,z.chapter,last);}
        switch(z.mode){
            case TITLE:
                record=z.chapter<=2;rest(70);break;
            case TALK:{
                record=showCue();
                int len=letters(cue()->line);
                if(record)rest(35+len*1.55f);
                else{rest(3);push(-1,ACT);rest(3);}
                if(z.mode==TALK&&z.letters>=letters(cue()->line))push(-1,ACT);
                break;
            }
            case WALK:
                record=true;rest(z.chapter==1?41:9);go();break;
            case FIND:{
                record=true;
                rest(93);
                int a=z.original,b=0;
                while(!match(frames+a,receipts+b))b++;
                for(int i=0;i<a;i++){push(NAV_R,-1);rest(29);}
                rest(20);push(ACT,-1);rest(37);
                for(int i=0;i<b;i++){push(-1,NAV_R);rest(29);}
                rest(62);push(-1,ACT);break;
            }
            case CLEAN:
                record=true;fprintf(stderr,"qr=%d\n",nFrames);rest(167);push(ACT,-1);rest(173);push(-1,ACT);break;
            case DOORWAY:record=true;rest(120);break;
            case PUZZLE:
                record=true;rest(36);
                while(z.mode==PUZZLE){
                    if(pz.moving)rest(1);
                    else{update(puzzleBot());if(z.mode==PUZZLE)rest(10);}
                }break;
            case LIGHT:
                record=true;rest(27);
                while(z.mode==LIGHT){Input k=opticsBot();update(k);}
                break;
            case PERMIT:record=false;rest(5);push(ACT,ACT);break;
            case DUEL:
                record=true;rest(96);record=false;push(NAV_L,NAV_R);break;
            case RESULT:record=false;rest(55);break;
            case GUIDE:record=false;rest(8);push(-1,ACT);break;
            case SPRINT:
                while(z.mode==SPRINT){record=pursuit.leg==0;update(chaseBot());}
                break;
            case VAULT:
                record=false;rest(4);push(NAV_R,-1);rest(2);
                while(z.page!=z.matchId){push(-1,NAV_R);rest(3);}
                record=true;rest(95);push(ACT,ACT);break;
            case SYNC:
                record=true;rest(71);while(z.mode==SYNC)push(ACT,ACT);break;
            default:exit(5);
        }
    }
    record=true;rest(128);
    if(!dry)fclose(audio);
    fprintf(stderr,"frames=%d\n",nFrames);return nFrames>5370?6:0;
}
