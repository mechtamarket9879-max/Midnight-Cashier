
#include "base.inc"
#include "resources.inc"
#include "stage.inc"
#include "zip321.inc"
#include "puzzles.inc"
#include "chase.inc"
#include "dialogue.inc"

enum Mode { MENU, TITLE, TALK, WALK, FIND, CLEAN, DOORWAY, PUZZLE, LIGHT, PERMIT,
            DUEL, RESULT, BROKEN, GUIDE, SPRINT, VAULT, SYNC, CREDITS };
typedef struct {
    enum Mode mode,retry;
    int scene,chapter,beat,line,option,keys,decisions[2],failures,matchId,original;
    float letters,lineAge,arrival,reach[2],hold;
    bool extra[2],trust,engaged[2];
    unsigned seed;
    Ticket archive[3];
    int page,paper;
} Story;
static Story z;

static bool hit(Input k,Input prev,int who,int index){
    return k.key[who][index]&&!prev.key[who][index];
}
static int horiz(Input k,Input prev,int who){
    return hit(k,prev,who,NAV_R)-hit(k,prev,who,NAV_L);
}
static void mode(enum Mode state){
    z.mode=state;
    g.age=g.error=0;
    g.locked[0]=g.locked[1]=false;
    z.hold=0;
    scoreMode=(state==SPRINT||state==DUEL||state==SYNC||state==RESULT)?1:
              (state==CREDITS||z.scene==10)?2:0;
}
static void enter(int id){
    z.scene=id;z.arrival=0;
    const int *s=sets[id].spawn;
    for(int i=0;i<2;i++){
        g.p[i]=(Player){.x=s[i*2]*2,.y=s[i*2+1]*2,.dir=i?3:1};
        z.engaged[i]=false;z.reach[i]=0;
    }
    if(id==1||id==7)g.p[1].dir=1;
}
static const Cue *cue(void){return script[z.beat]+z.line;}
static int letters(const char *p){int n=0;while(*p){rune(&p);n++;}return n;}
static void newLine(void){
    z.lineAge=z.letters=0;
    if(cue()->who>=4)tone(525,.038,.26,162);
    if((z.beat==CALL&&z.line==7)|| (z.beat==PINK&&z.line==9)){
        tone(86,.125,.67,-60);tone(126,.067,.32,-154);
    }
}
static void say(int scene){
    z.beat=scene;z.line=0;mode(TALK);newLine();
}
static void title(int chapter){
    static const int locations[]={0,0,1,4,5,7};
    z.chapter=chapter;
    z.keys=(int[]){0,0,1,2,3,4}[chapter];
    enter(locations[chapter]);mode(TITLE);
    tone(110,.11,2,0);tone(330,.04,1.6,2);
}
static void start(int chapter,unsigned seed){
    Input prev=g.prev;
    z=(Story){.seed=seed?seed:139};
    prepare(z.seed);g.prev=prev;
    for(int i=0;i<3;i++)for(int j=0;j<3;j++)
        if(match(frames+i,receipts+j))z.original=i;
    title(chapter);
}
void init(unsigned seed){
    readStage();
    prepare(seed);
    z=(Story){.seed=seed,.option=1};
    enter(1);mode(MENU);
}
static void fail(enum Mode retry){
    mode(BROKEN);z.retry=retry;z.failures++;
    tone(147,.15,.6,-100);tone(71,.11,.88,-15);
}
static void countdown(bool final){
    enter(final?9:6);
    z.decisions[0]=z.decisions[1]=0;
    mode(final?SYNC:DUEL);tone(200,.085,.38,0);
}
static void chaseStart(void){mode(SPRINT);chaseInit(z.seed,z.trust);}
static void restore(void){
    if(z.retry==SPRINT)chaseStart();
    else countdown(z.retry==SYNC);
}
static void victory(void){
    tone(392,.10,.55,0);tone(587,.062,.74,0);tone(784,.037,.95,0);
}
// Final archive. These are additional local test fixtures, not signed orders.
// The clue compares known physical evidence, not authentication by memo.
static void openArchive(void){
    z.matchId=choice(3); z.page=(z.matchId+1+choice(2))%3; z.paper=0;
    Ticket *base=frames+z.original;
    const char *instructions[]={"ISOLATE NODE 117. SAVE THE CORE. HE IS AFRAID.",
         "PURGE NODE 117. ERASE THE CORE.","MIRROR NODE 117. OPEN THE UPLINK."};
    for(int i=0;i<3;i++){
        Ticket *r=&z.archive[(i+z.matchId)%3];
        int code=i==1?1000+(base->code-1000+1300)%9000:base->code;
        make_request(r,i==2?(base->ratio==80?60:base->ratio+10):base->ratio,code,base->id);
        char plain[80],encoded[120];
        snprintf(plain,sizeof plain,"CODE %04d %s",code,instructions[i]);
        encode64(plain,encoded);
        strcpy(strstr(r->uri,"&memo.1=")+8,encoded);
        r->code=readMemo(r->uri);buildQR(r);
    }
    mode(VAULT);
}
static void continueStory(void){
    switch(z.beat){
        case INTRO: case TV: case STREET: case INSIDE: case SNACK: case WIRES:
        case STATION: case TUNNEL: case CORE: mode(WALK);break;
        case BANK:mode(FIND);break;
        case FIRSTKEY:title(2);break;
        case PASSAGE:enter(3);say(WIRES);break;
        case MOUSE:title(3);break;
        case TRAIN:title(4);break;
        case AUTHORIZE:mode(PERMIT);break;
        case CALL:countdown(false);break;
        case KICK:case AGREE:case EVADE:say(LOGS);break;
        case LOGS:say(PINK);break;
        case PINK:title(5);break;
        case RUN:mode(GUIDE);break;
        case ORDERS:countdown(true);break;
        case LOCKDOWN:say(LOCAL);break;
        case LOCAL:enter(10);say(DAWN);break;
        case DAWN:say(ENDAD);break;
        case ENDAD:mode(CREDITS);victory();break;
    }
}
static void advanceTalk(bool press,float dt){
    int n=letters(cue()->line),s=cue()->who;
    z.lineAge+=dt;
    int count=(int)z.letters;
    z.letters=fminf(n,z.letters+dt*(s==7?4:s==3?34:40));
    if(count/3!=(int)z.letters/3){
        float f=(int[]){268,174,132,590,386,214,354,190}[s];
        tone(f+count%7*7,.021,.067,-485);
    }
    if(press&&z.lineAge>.07f){
        if(z.letters<n){z.letters=n;return;}
        if(!cue()[1].line)continueStory();
        else{ z.line++;newLine(); }
    }
}
static float distanceTo(int i,int x,int y){return dist(g.p[i].x-x*2,(g.p[i].y-y*2)*1.3f);}
static const Landmark bonusPoint[2]={{470,187,"TV"},{79,208,"Croissant"}};
static int bonusId(void){return z.scene==0?0:z.scene==2?1:-1;}
static bool nearby(int i){
    Landmark t=sets[z.scene].spot[i];return distanceTo(i,t.x,t.y)<90;
}
static void wander(Input k,Input old,float dt){
    const int *s=sets[z.scene].floor;
    for(int i=0;i<2;i++){
        Player *p=g.p+i;
        if(z.engaged[i])continue;
        bool *b=k.key[i];
        int dx=b[NAV_R]-b[NAV_L],dy=b[NAV_D]-b[NAV_U];
        float speed=dt*(dx&&dy?206:291);
        p->moving=(dx||dy);
        p->faceTime=p->moving?p->faceTime+dt:0;
        if(p->faceTime>.62f)speed*=1.37f;
        if(dx)p->dir=dx<0?3:1;
        else if(dy)p->dir=dy<0?2:0;
        p->x=clamp(p->x+dx*speed,2*s[0],2*s[2]);
        p->y=clamp(p->y+dy*speed*.77f,2*s[1],2*s[3]);
        if(p->moving){
            int before=(int)(p->cycle*2);
            p->cycle+=dt*(p->faceTime>.62f?2.2f:1.52f);
            if((int)(p->cycle*2)!=before)tone(86+9*i,.027,.11,-410);
        }
        if(hit(k,old,i,ACT)){
            int id=bonusId();
            if(i==1&&id>=0&&!z.extra[id]&&distanceTo(1,bonusPoint[id].x,bonusPoint[id].y)<89){
                z.extra[id]=true;p->moving=false;p->dir=2;say(id?SNACK:TV);return;
            }
            z.reach[i]=.68f;
            if(nearby(i)){
                z.engaged[i]=true;p->moving=false;p->dir=2;note(i);
            }else tone(185,.03,.13,-300);
        }
    }
    if(z.engaged[0]&&z.engaged[1]&&z.reach[0]<=0&&z.reach[1]<=0){
        switch(z.scene){
            case 0:say(BANK);break;
            case 1:mode(DOORWAY);tone(115,.09,.48,-41);break;
            case 2:case 4:mode(PUZZLE);puzzleInit(z.chapter,z.seed);break;
            case 3:z.keys=2;victory();say(MOUSE);break;
            case 5:mode(LIGHT);opticsInit(z.seed);break;
            case 8:openArchive();break;
        }
    }
}
static void updateBank(Input k,Input old){
    if(g.age<.2f)return;
    if(z.mode==CLEAN){
        if(hit(k,old,0,ACT)){g.redact=!g.redact;g.error=0;note(0);}
        if(hit(k,old,1,ACT)){
            if(g.redact&&revisedOK(frames+g.index[0],&revised)){z.keys=1;victory();say(FIRSTKEY);}
            else {g.error=2.6f;tone(175,.10,.4,-172);}
        }
        return;
    }
    for(int i=0;i<2;i++){
        int d=horiz(k,old,i);
        if(d){
            g.index[i]=(g.index[i]+d+3)%3; g.locked[i]=false;
            g.error=0;tone(390+i*120,.045,.13,-500);
        }
        if(hit(k,old,i,ACT)){g.locked[i]=!g.locked[i];g.error=0;note(i);}
    }
    if(g.locked[0]&&g.locked[1]){
        Ticket *t=frames+g.index[0];
        if(match(t,receipts+g.index[1])){
            redactRequest(t,&revised);mode(CLEAN);victory();
        }else{
            g.error=3;g.tries++;g.locked[0]=g.locked[1]=false;tone(173,.13,.44,-143);
        }
    }
}
static void archiveStep(Input k,Input old){
    int d=horiz(k,old,1);
    if(d){z.page=(z.page+d+3)%3;g.locked[1]=false;g.error=0;note(1);}
    d=horiz(k,old,0);
    if(d){z.paper=(z.paper+d+3)%3;g.locked[0]=false;g.error=0;note(0);}
    for(int i=0;i<2;i++)if(hit(k,old,i,ACT)){g.locked[i]=!g.locked[i];note(i);}
    if(g.locked[0]&&g.locked[1]){
        Ticket *base=frames+z.original,*r=z.archive+z.page;
        if(z.paper==1&&base->code==r->code&&base->ratio==r->ratio){
            victory();say(ORDERS);
        }else{
            g.locked[0]=g.locked[1]=false;g.error=3;tone(144,.1,.36,-143);
        }
    }
}
#define ARM_TIME 1.45f
static void decision(Input k,Input old,float dt){
    if(g.age<ARM_TIME)return;
    float elapsed=g.age-ARM_TIME;
    if((int)(elapsed*2)!=(int)((elapsed-dt)*2)||elapsed<dt)tone(310+elapsed*66,.047,.09,12);
    if(z.mode==SYNC){
        for(int i=0;i<2;i++)g.locked[i]=k.key[i][ACT];
        if(g.locked[0]&&g.locked[1]){
            z.hold+=dt;
            if(z.hold>=.19f){victory();say(LOCKDOWN);return;}
        }else z.hold=0;
        if(elapsed>=3)fail(SYNC);
        return;
    }
    for(int i=0;i<2;i++)if(!z.decisions[i]){
        if(k.key[i][i?NAV_R:NAV_L])z.decisions[i]=2;
        else if(hit(k,old,i,ACT))z.decisions[i]=1;
        if(z.decisions[i])note(i);
    }
    int a=z.decisions[0],b=z.decisions[1];
    if((a&&b)||elapsed>=3){
        if(a!=2&&b!=2){fail(DUEL);return;}
        z.trust=a==2&&b==2;
        mode(RESULT);tone(a==1?139:84,.17,.42,-198);
    }
}
void step(Input k,float dt){
    dt=clamp(dt,0,.075f);
    Input old=g.prev; g.prev=k;
    bool press=hit(k,old,0,ACT)||hit(k,old,1,ACT);
    if(k.mute&&!old.mute){g.muted=!g.muted;if(!g.muted)note(1);}
    if((k.esc&&!old.esc)||(k.help&&!old.help)){g.paused=!g.paused;return;}
    if(g.paused){
        if(k.reset&&!old.reset){
            g.paused=false;z.option=z.chapter?z.chapter:1;enter(1);mode(MENU);
        }else if(press)g.paused=false;
        return;
    }
    g.time+=dt;g.age+=dt;z.arrival+=dt;
    g.error=fmaxf(0,g.error-dt);
    for(int i=0;i<2;i++)z.reach[i]=fmaxf(0,z.reach[i]-dt);
    switch(z.mode){
        case MENU:{
            int d=0;
            for(int i=0;i<2;i++)d+=horiz(k,old,i)+hit(k,old,i,NAV_D)-hit(k,old,i,NAV_U);
            if(d){z.option=(z.option+4+(d>0?1:-1))%5+1;note(1);}
            if(press)start(z.option,randx(&g.seed));
        }break;
        case TITLE:
            if(g.age>2.3f||(press&&g.age>.22f))say((int[]){0,INTRO,STREET,STATION,TUNNEL,RUN}[z.chapter]);break;
        case TALK:advanceTalk(press,dt);break;
        case WALK:wander(k,old,dt);break;
        case FIND:case CLEAN:updateBank(k,old);break;
        case DOORWAY:
            if(g.age>=1.1f&&g.age-dt<1.1f){tone(253,.069,.53,-225);tone(104,.17,.29,-100);}
            if(g.age>=1.95f&&g.age-dt<1.95f)tone(760,.06,.42,480);
            if(g.age>=3.95f||(press&&g.age>2.4f)){enter(2);say(INSIDE);}break;
        case PUZZLE:
            if(puzzleStep(k,old,dt)){
                victory();if(z.chapter==3)z.keys=3;say(z.chapter==2?PASSAGE:TRAIN);
            }break;
        case LIGHT:if(opticsStep(k,old,dt)){victory();z.keys=4;say(AUTHORIZE);}break;
        case PERMIT:
            for(int i=0;i<2;i++)if(hit(k,old,i,ACT)){g.locked[i]=!g.locked[i];note(i);}
            if(g.locked[0]&&g.locked[1])say(CALL);break;
        case DUEL:case SYNC:decision(k,old,dt);break;
        case RESULT:if(g.age>1.77f)say(z.trust?AGREE:z.decisions[0]==2?EVADE:KICK);break;
        case BROKEN:if(press&&g.age>.45f)restore();break;
        case GUIDE:if(press&&g.age>.2f)chaseStart();break;
        case SPRINT:{
            int result=chaseStep(k,old,dt);
            if(result<0)fail(SPRINT);
            if(result>0){enter(8);say(CORE);}
        }break;
        case VAULT:archiveStep(k,old);break;
        case CREDITS:if(g.age>.6f&&press){z.option=1;enter(1);mode(MENU);}break;
    }
}
#include "screen.inc"
