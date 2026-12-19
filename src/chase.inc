/* Chapter IV. The same hand-held prism does the field work in chapter V. */
static void prismLens(int x, int y, int r, float fill) {
    int b = r * 2 / 3, h = b + r;
    for (int j = 0; j <= h; j++) {
        int d = j * r / h;
        box(x - d, y - r + j, d + 1, 1, CYAN, 28 + (j % 4 == 0) * 17);
        box(x + 1, y - r + j, d, 1, 0x89bdff, 35);
    }
    for (int k = -1; k <= 1; k++) {
        line(x + k, y - r, x + r + k, y + b, CYAN, 235);
        line(x + k, y - r, x - r + k, y + b, CYAN, 235);
    }
    box(x - r, y + b, 2 * r, 3, CYAN, 220);
    box(x - r, y + b, 2 * r * clamp(fill,0,1), 3, WHITE, 255);
    line(x, y - r, x, y, WHITE, 108);
    line(x, y, x + r, y + b, WHITE, 131);
    line(x, y, x - r, y + b, WHITE, 131);
    diamond(x, y, 4, WHITE, 245);
}
static void prismMove(Input k, float dt, float *x, float *y, float speed) {
    int dx = k.key[1][NAV_R] - k.key[1][NAV_L];
    int dy = k.key[1][NAV_D] - k.key[1][NAV_U];
    speed *= dt * (dx && dy ? .707107f : 1.f);
    *x += dx * speed;
    *y += dy * speed;
}
enum { OPT_X = 359, OPT_Y = 348, OPT_R = 224, OPT_D = OPT_R*2+1 };
static const int glassR[3] = {78,150,OPT_R};
static struct {
    int selected, mark[3], target[3];
    float x, y, hold, tween[3], repeat;
    bool found[3], confirm[2];
} optics;
static void opticsInit(unsigned seed) {
    memset(&optics,0,sizeof optics);
    optics.x = OPT_X;
    optics.y = OPT_Y;
    seed |= 1;
    for (int i=0; i<3; i++) {
        optics.target[i] = randx(&seed)%12;
        optics.mark[i] = (2+randx(&seed)%9+optics.target[i])%12;
    }
}
static int glassX(int i, float index) {
    return OPT_X + (int)roundf(sinf(index*.52359878f) * glassR[i]);
}
static int glassY(int i, float index) {
    return OPT_Y - (int)roundf(cosf(index*.52359878f) * glassR[i]);
}
static bool glassFits(int i) {
    return optics.found[i] && optics.target[i]==optics.mark[i];
}
static int glassCount(void) {
    return glassFits(0) + glassFits(1) + glassFits(2);
}
static bool opticsStep(Input k, Input old, float dt) {
    prismMove(k,dt,&optics.x,&optics.y,285);
    optics.x = clamp(optics.x,OPT_X-238,OPT_X+238);
    optics.y = clamp(optics.y,OPT_Y-238,OPT_Y+238);
    for (int i=0;i<3;i++) {
        float dx = glassX(i,optics.target[i])-optics.x;
        float dy = glassY(i,optics.target[i])-optics.y;
        if (!optics.found[i] && dist(dx,dy)<40) {
            optics.found[i] = true;
            tone(760+i*110,.11f,.63f,250);
        }
        optics.tween[i] *= fmaxf(0.f,1.f-dt*17);
    }
    if (glassCount()<3) {
        int move = (k.key[0][NAV_D]&&!old.key[0][NAV_D])-(k.key[0][NAV_U]&&!old.key[0][NAV_U]);
        if (move) {
            optics.selected = (optics.selected+move+3)%3;
            tone(338,.06f,.16f,300);
        }
        int turn = k.key[0][NAV_R]-k.key[0][NAV_L];
        optics.repeat -= dt;
        if (turn && (!old.key[0][turn>0?NAV_R:NAV_L] || optics.repeat<=0)) {
            int i = optics.selected;
            optics.mark[i] = (optics.mark[i]+12+turn)%12;
            optics.tween[i] -= turn;
            optics.repeat = .21f;
            if (glassFits(i)) {
                note(i&1);
                optics.repeat = .75f;
            } else tone(245,.06f,.2f,-420);
        }
    }
    optics.confirm[0]=k.key[0][ACT];
    optics.confirm[1]=k.key[1][ACT];
    if (glassCount()==3 && optics.confirm[0] && optics.confirm[1])
        optics.hold += dt;
    else optics.hold=0;
    if (optics.hold<.55f) return false;
    note(0); note(1);
    return true;
}

/* Bake the illustrated key into the glass, then sample each annulus at
   its own angle. Every fragment actually belongs to the final image. */
static void glassPlate(void) {
    static Col backing[OPT_D*OPT_D];
    static bool baked;
    const int x=OPT_X, y=OPT_Y;
    if (!baked) {
        box(x-OPT_R,y-OPT_R,OPT_D,OPT_D,0x10242c,255);
        glow(x,y,216,0x388da3,150);
        for (int i=0;i<24;i++) {
            float a=.26179939f*i;
            line(x,y,x+sin(a)*224,y-cos(a)*224,CYAN,40);
            diamond(x+sin(a)*204,y-cos(a)*204,i%3?2:4,SUN,145);
        }
        mascot(3,0,x,y,524);
        for (int j=0;j<OPT_D;j++)
            memcpy(backing+j*OPT_D,pixels+(y+j-OPT_R)*W+x-OPT_R,OPT_D*sizeof(Col));
        baked = true;
    }
    /* A square shadow hides the temporary backing even on the first frame. */
    box(56,76,606,548,INK,255);
    for (int j=-260;j<=260;j+=26) {
        line(x-288,y+j,x+288,y+j,CYAN,12);
        line(x+j,y-258,x+j,y+258,CYAN,12);
    }
    ellipse(x,y,262,262,0x1d343a,255);
    ellipse(x,y,256,256,INK,255);
    arc(x,y,262,262,1,DIM,102,1);
    arc(x,y,232,232,1,DIM,102,1);
    for (int j=0;j<12;j++) {
        float a=.52359878f*j;
        txt(x+245*sinf(a),y-245*cosf(a)+6,17,DIM,1,"%02d",j?j:12);
    }
    float c[3],s[3];
    for (int i=0;i<3;i++) {
        float a=.52359878f*(optics.mark[i]-optics.target[i]+optics.tween[i]);
        c[i]=cosf(a); s[i]=sinf(a);
    }
    for (int v=-OPT_R;v<=OPT_R;v++) {
        int half=(int)sqrtf(OPT_R*OPT_R-v*v);
        for (int u=-half;u<=half;u++) {
            int rr=u*u+v*v, i=(rr>78*78)+(rr>150*150);
            int sx=(int)(OPT_R+.5f+u*c[i]+v*s[i]);
            int sy=(int)(OPT_R+.5f+v*c[i]-u*s[i]);
            Col z=backing[sy*OPT_D+sx];
            pixels[(y+v)*W+x+u]=glassFits(i)?z:blend(z,INK,i==optics.selected?48:106);
        }
    }
}
static void opticsDraw(void) {
    int n=glassCount(), found=0;
    box(0,0,W,H,INK,132);
    panel(52,72,614,556,DIM);
    glassPlate();
    for (int i=0;i<3;i++) {
        bool done=glassFits(i), current=i==optics.selected;
        int r=glassR[i], a=glassX(i,optics.target[i]), b=glassY(i,optics.target[i]);
        int u=glassX(i,optics.mark[i]+optics.tween[i]), v=glassY(i,optics.mark[i]+optics.tween[i]);
        if (optics.found[i]) found++;
        if(n==3) continue;
        arc(OPT_X,OPT_Y,r,r,1,done?CYAN:current?SUN:DIM,current?230:130,current?3:1);
        for (int j=0;j<12;j++) {
            diamond(glassX(i,j),glassY(i,j),3,current?SUN:DIM,200);
        }
        if (!optics.found[i]) {
            float pulse=.5f+.5f*sinf(g.time*5+i);
            glow(a,b,39,CYAN,180);
            arc(a,b,15+5*pulse,15+5*pulse,1,CYAN,70+160*pulse,2);
            for (int j=-14;j<=14;j++) {
                int s=1+(14-abs(j))*(14-abs(j))/19;
                box(a-s,b+j,2*s+1,1,CYAN,215);
            }
            diamond(a,b,5,WHITE,255);
        } else if (!done) {
            diamond(a,b,19,INK,228);
            diamond(a,b,15,CYAN,255);
            diamond(a,b,11,INK,255);
        }
        ellipse(u,v,15,15,INK,245);
        if(done) tick(u,v,CYAN);
        else {
            diamond(u,v,current?12:9,SUN,255);
            diamond(u,v,4,WHITE,235);
        }
    }
    if(found<3) prismLens(optics.x,optics.y,64,0);
    panel(691,72,534,556,CYAN);
    txt(721,114,17,CYAN,0,"PROJECTOR   /   04");
    txt(1194,114,18,DIM,2,"RINGS     %d / 3",n);
    txt(721,169,-39,WHITE,0,n==3?"Key recovered":"Align the projection");
    txt(721,212,20,CYAN,0,"Luca   /   Arrow keys");
    txt(721,244,19,WHITE,0,found==3?"All three marks found.":"Move the prism over the flickering sparks.");
    txt(721,286,20,SUN,0,"Klara   /   W, S   select ring     A, D   rotate");
    txt(721,318,19,WHITE,0,"Match the gold gems to the marks on the dial.");
    txt(739,367,16,DIM,0,"RING");
    txt(1011,367,16,SUN,1,"GEM");
    txt(1137,367,16,CYAN,1,"MARK");
    static const char *names[]={"Inner","Middle","Outer"};
    for (int i=0;i<3;i++) {
        int y=402+48*i;
        bool sel=i==optics.selected && n!=3;
        box(721,y-25,473,42,sel?SUN:CYAN,sel?26:10);
        if (sel) box(721,y-25,4,42,SUN,255);
        txt(739,y+4,21,sel?SUN:WHITE,0,"%s",names[i]);
        txt(1011,y+4,23,SUN,1,"%02d",optics.mark[i]?optics.mark[i]:12);
        if (optics.found[i]) txt(1137,y+4,23,CYAN,1,"%02d",optics.target[i]?optics.target[i]:12);
        else txt(1137,y+4,22,DIM,1,"–");
        if (glassFits(i)) tick(1174,y-2,CYAN);
    }
    if(n<3) {
        txt(721,577,19,DIM,0,"Align all three rings to lock them in.");
    } else {
        keycap(721,552,42,"E",optics.confirm[0]?WHITE:SUN);
        keycap(774,552,86,"Enter",optics.confirm[1]?WHITE:CYAN);
        txt(880,573,21,WHITE,0,"Hold both keys");
        box(721,594,473,4,DIM,70);
        box(721,594,473*clamp(optics.hold/.55f,0,1),4,CYAN,255);
    }
}

/* Chapter V. The corridor keeps moving while the two calls are on screen. */
enum { TRACK=0, CALLS, TURN, WALL, OPENING, CHASE_X=324, GROUND_Y=602 };
#define PRISM_PINK 0xff76b6
static struct {
    unsigned seed;
    int mode, leg, authentic, way, action, hits, obstacle[2], toast;
    float distance, scroll, clock, leap, stumble, x, y, duration, scan[2], early, doorGap;
    bool bonus, save, passed[2];
} pursuit;
static float chaseSpeed(void) {
    return 360+36*pursuit.leg;
}
static float hurdleDistance(int i) {
    return (i?1950.f:1030.f)-pursuit.distance;
}
static int callX(int i) {return i?842:438;}
static int callY(void) {return 241;}
static void chaseLeg(void) {
    pursuit.mode=TRACK;
    pursuit.hits=0;
    pursuit.clock=pursuit.distance=pursuit.leap=0;
    pursuit.passed[0]=pursuit.passed[1]=false;
    pursuit.obstacle[0]=(pursuit.leg&1)?6:5;
    pursuit.obstacle[1]=11-pursuit.obstacle[0];
}
static void chaseInit(unsigned seed,bool bonus) {
    memset(&pursuit,0,sizeof pursuit);
    pursuit.bonus=pursuit.save=bonus;
    pursuit.seed=seed?seed:7363;
    chaseLeg();
}
static void chaseFork(void) {
    pursuit.clock=pursuit.early=0;
    pursuit.x=640; pursuit.y=callY();
    pursuit.scan[0]=pursuit.scan[1]=0;
    pursuit.way=randx(&pursuit.seed)&1;
    pursuit.authentic=randx(&pursuit.seed)&1;
    pursuit.duration=8.5f-1.25f*pursuit.leg-.75f*pursuit.hits;
    pursuit.mode=CALLS;
    tone(720,.085f,.42f,310);
    tone(880,.045f,.68f,-140);
}
static void chaseTurn(bool ok) {
    pursuit.mode=TURN;
    pursuit.clock=0;
    pursuit.toast=ok?1:2;
    if (!ok) pursuit.save=false;
    tone(ok?520:260,.13f,.7f,480);
}
static int chaseStep(Input k,Input old,float dt) {
    pursuit.clock+=dt;
    pursuit.stumble=fmaxf(0,pursuit.stumble-dt);
    pursuit.early=fmaxf(0,pursuit.early-dt);
    float sp=chaseSpeed();
    if (pursuit.mode==TRACK) {
        pursuit.scroll+=dt*sp;
        pursuit.distance+=dt*sp;
        pursuit.leap=fmaxf(0,pursuit.leap-dt);
        int want=k.key[0][NAV_U]?5:k.key[0][NAV_D]?6:0;
        if (want && (!pursuit.leap || pursuit.leap<.3f || pursuit.action!=want)) {
            int key=want==5?NAV_U:NAV_D;
            int i=pursuit.passed[0]?1:0;
            if (!old.key[0][key] ||
                (hurdleDistance(i)>0 && hurdleDistance(i)<sp*.52f && !pursuit.leap)) {
                pursuit.action=want;
                pursuit.leap=1.f;
                tone(want==5?248:215,.07f,.39f,want==5?590:-390);
            }
        }
        for (int i=0;i<2;i++) if (!pursuit.passed[i] && hurdleDistance(i)<=0) {
            pursuit.passed[i]=true;
            if (pursuit.action==pursuit.obstacle[i] && pursuit.leap>0) {
                tone(715,.07f,.35f,400);
            } else {
                pursuit.hits++;
                pursuit.stumble=.86f;
                pursuit.leap=0;
                tone(118,.18f,.53f,-133);
                tone(84,.13f,.77f,-90);
            }
        }
        if (pursuit.distance>=2480) {
            if (pursuit.leg<3) chaseFork();
            else {
                pursuit.mode=WALL;
                pursuit.duration=9.f-.75f*pursuit.hits;
                pursuit.clock=0;
            }
        }
    } else if (pursuit.mode==CALLS) {
        pursuit.scroll+=dt*790/pursuit.duration;
        prismMove(k,dt,&pursuit.x,&pursuit.y,450);
        pursuit.x=clamp(pursuit.x,372,908);
        pursuit.y=clamp(pursuit.y,171,301);
        for (int i=0;i<2;i++) if (pursuit.scan[i]<1) {
            if (dist(pursuit.x-callX(i),pursuit.y-callY())<84) {
                pursuit.scan[i]+=dt/(pursuit.bonus?.26f:.6f);
                if (pursuit.scan[i]>=1) {
                    pursuit.scan[i]=1;
                    if (i==pursuit.authentic) note(1);
                    else tone(221,.14f,.5f,-160);
                }
            }
        }
        int turn=(k.key[0][NAV_R]&&!old.key[0][NAV_R])-(k.key[0][NAV_L]&&!old.key[0][NAV_L]);
        bool ready=pursuit.scan[pursuit.authentic]>=1;
        if (turn && !ready) pursuit.early=.8f;
        bool correct=(turn>0)==pursuit.way;
        if (turn && ready) {
            if (!correct && !pursuit.save) return -1;
            chaseTurn(correct);
        } else if (pursuit.clock>=pursuit.duration) {
            if (!pursuit.save) return -1;
            chaseTurn(false);
        }
    } else if (pursuit.mode==TURN) {
        pursuit.scroll+=dt*sp;
        if (pursuit.clock>1.45f) {
            pursuit.leg++;
            chaseLeg();
        }
    } else if (pursuit.mode==WALL) {
        pursuit.scroll+=dt*870/pursuit.duration;
        if (pursuit.clock>=5.3f && k.key[1][ACT]) {
            pursuit.mode=OPENING;
            pursuit.doorGap=41+870*clamp(1.f-pursuit.clock/pursuit.duration,0,1);
            pursuit.clock=0;
            tone(118,.18f,1.66f,108);
            note(1);
        } else if (pursuit.clock>=pursuit.duration) return -1;
    } else {
        pursuit.scroll+=dt*sp;
        if (pursuit.clock*sp>=pursuit.doorGap+449) return 1;
    }
    return 0;
}

static void hazardBand(int x,int y,int w,int h) {
    box(x,y,w,h,0x11171b,255);
    for(int i=0;i<h;i++)
        for(int j=-20;j<w;j+=24) {
            int a=j+h-i, z=a+12;
            if (a<0) a=0;
            if (z>w) z=w;
            if(z>a) box(x+a,y+i,z-a,1,SUN,245);
        }
}
static void hazardGirder(int x,int y,int w,int h) {
    box(x-4,y-4,w+8,h+8,0x03090b,252);
    box(x,y,w,h,0x28373e,255);
    box(x+2,y,w-4,5,0x718087,255);
    box(x+3,y+7,w-6,h-13,0x121c25,255);
    border(x+8,y+10,w-16,h-22,0xa67233,255);
    for(int k=0;k<4;k++) {
        int u=x+(k&1?w-6:6),v=y+(k&2?h-6:6);
        box(u-2,v-2,4,4,0xe19e44,255);
    }
}
static void hurdle(int i) {
    int x=CHASE_X+(int)hurdleDistance(i);
    if (x<-86 || x>W+84) return;
    bool low=pursuit.obstacle[i]==5;
    if(low) {
        ellipse(x,GROUND_Y,78,6,INK,185);
        hazardGirder(x-54,GROUND_Y-66,108,66);
        hazardBand(x-43,GROUND_Y-39,86,18);
        box(x-37,GROUND_Y-67,74,3,SUN,240);
    } else {
        for (int k=-1;k<=1;k+=2) {
            int t=x+30*k;
            box(t-10,0,20,385,0x0c1015,255);
            box(t-7,0,14,384,0x5a686d,255);
            box(t-5,0,4,384,0xa2a5a3,255);
            for (int y=0;y<376;y+=48) box(t-12,y,24,12,0x252526,255);
        }
        hazardGirder(x-62,372,124,98);
        hazardBand(x-54,436,108,21);
        glow(x,409,54,RED,230);
        box(x-28,404,56,10,RED,255);
        box(x-26,406,52,3,WHITE,205);
    }
    if (!pursuit.passed[i]) {
        int y=low?461:299;
        bool now=hurdleDistance(i)<chaseSpeed()*.82f;
        panel(x-68,y,136,42,now?SUN:DIM);
        if(now) {
            box(x-68,y,136,42,SUN,245);
            box(x-68,y+40,136*clamp(hurdleDistance(i)/(chaseSpeed()*.82f),0,1),3,WHITE,255);
        }
        keycap(x-60,y+8,30,low?"W":"S",now?INK:SUN);
        txt(x-20,y+28,18,now?INK:WHITE,0,low?"Jump":"Slide");
        diamond(x,y+52,5,now?SUN:DIM,255);
    }
}
static void hallDoor(void) {
    float t=clamp(pursuit.clock/pursuit.duration,0,1);
    int x=CHASE_X+(1-t)*870+41;
    int h=365;
    if(pursuit.mode==OPENING) {
        h-=clamp(pursuit.clock*3.8f,0,1)*365;
        x=CHASE_X+(int)(pursuit.doorGap-pursuit.clock*chaseSpeed());
    }
    box(x-24,0,210,GROUND_Y,INK,228);
    glow(x+102,418,171,CYAN,95);
    for (int k=0;k<=2;k++) {
        int a=x-30+k*104;
        hazardGirder(a,0,30,GROUND_Y);
        box(a+6,69,5,476,CYAN,150);
    }
    hazardGirder(x,182,188,55);
    box(x+32,207,126,5,h?RED:CYAN,250);
    if (h>18) {
        hazardGirder(x,237,188,h);
        for(int i=265;i<237+h-43;i+=42) {
            box(x+14,i,160,28,0x34444d,255);
            box(x+14,i,160,3,0x64757b,225);
        }
        hazardBand(x+10,237+h-34,168,22);
        if(h>216) {
            diamond(x+94,386,52,INK,255);
            diamond(x+94,386,48,SUN,225);
            diamond(x+94,386,44,INK,255);
            txt(x+94,398,-34,WHITE,1,"05");
        }
    }
}
static void hallRunners(void) {
    for(int i=1;i>=0;i--) {
        int x=CHASE_X-i*157;
        float t=fmodf(pursuit.scroll/155.f+i*.39f,1);
        int y=GROUND_Y-2-i*3, action=2;
        if (pursuit.mode==TRACK) {
            float phase=1-pursuit.leap;
            if(i==0 && pursuit.leap>0) {
                action=pursuit.action;
                t=phase;
            }
            if (i==1) for(int j=0;j<2;j++) {
                float p=.5f-(hurdleDistance(j)+157)/chaseSpeed();
                if (p>0 && p<1) {action=pursuit.obstacle[j]; t=p;}
            }
        }
        if (pursuit.stumble>.5f && i==0) x-=27;
        ellipse(x,y+3,54,7,INK,186);
        if(action==5) y-=124.f*4.f*t*(1.f-t);
        drawHero(i,x,y,1,action,t,154);
    }
}
static void hallCall(int i) {
    int x=callX(i), y=callY(), head=102;
    bool real=i==pursuit.authentic, read=pursuit.scan[i]>=1;
    bool right=real?pursuit.way:!pursuit.way;
    Col col=read?(real?CYAN:PRISM_PINK):DIM;
    panel(x-175,head,350,293,col);
    txt(x-148,head+32,16,col,0,"INCOMING   /   0%d",i+1);
    txt(x+148,head+32,16,col,2,read?(real?"GENUINE":"FAKE"):"...");
    box(x-157,head+48,314,166,DARK,255);
    if (read && !real) {
        glow(x,y,86,PRISM_PINK,114);
        mascot(0,2,x,y,145);
    } else face(2,3,x,head+211,157);
    if (!read || !real) {
        unsigned seed=11+(unsigned)(g.time*19)+i*132;
        for(int j=0;j<10;j++) {
            int u=x-145+randx(&seed)%205;
            int v=y-77+randx(&seed)%142;
            box(u,v,58+randx(&seed)%38,1+randx(&seed)%6,j%2?PRISM_PINK:CYAN,96);
        }
        for (int v=-83;v<=75;v+=4) box(x-157,y+v,314,2,INK,124);
    } else tick(x+128,y+48,CYAN);
    box(x-157,head+214,314,3,DIM,40);
    box(x-157,head+214,314*pursuit.scan[i],3,col,245);
    txt(x,head+266,-32,read&&!real?PRISM_PINK:WHITE,1,right?"Go right!":"Go left!");
}
static void hallHUD(void) {
    box(0,0,W,76,INK,230);
    txt(39,48,-27,SUN,0,"05   /   CHASE");
    for (int i=0;i<3;i++) {
        int x=267+i*58;
        diamond(x,39,17,i<pursuit.leg?CYAN:i==pursuit.leg?SUN:DIM,235);
        if (i<pursuit.leg) tick(x,39,INK);
        else txt(x,46,18,INK,1,"%d",i+1);
        if (i<2) box(x+20,38,18,2,DIM,144);
    }
    if(pursuit.save) txt(1240,46,19,CYAN,2,"TRUST   +1");
    if (pursuit.mode==CALLS || pursuit.mode==WALL) {
        float left=fmaxf(0,pursuit.duration-pursuit.clock);
        Col c=left>2?SUN:RED;
        box(484,34,333,8,DIM,60);
        box(484,34,333*left/pursuit.duration,8,c,255);
        txt(843,49,-29,c,0,"%.1f",left);
    }
    box(0,637,W,83,INK,244);
    if (pursuit.mode==TRACK) {
        keycap(89,664,40,"W",SUN);
        txt(146,685,22,WHITE,0,"Jump");
        keycap(271,664,40,"S",SUN);
        txt(328,685,22,WHITE,0,"Slide");
        txt(1194,685,21,CYAN,2,pursuit.leg<3?"Luca, get the prism ready. Fork ahead.":"Luca, get ready to open the gate.");
        if (pursuit.stumble>0) {
            panel(454,125,372,65,RED);
            txt(640,166,23,RED,1,"Collision!   -0.75 s");
        }
    } else if (pursuit.mode==CALLS) {
        bool ready=pursuit.scan[pursuit.authentic]>=1;
        hallCall(0); hallCall(1);
        if(!ready) prismLens(pursuit.x,pursuit.y,100,pursuit.scan[pursuit.x>640]);
        else for (int i=0;i<2;i++) {
            int x=543+i*194;
            panel(x-88,427,176,52,SUN);
            keycap(x-74,440,35,i?"D":"A",SUN);
            txt(x-23,460,20,WHITE,0,i?"Right":"Left");
        }
        txt(54,684,21,pursuit.early>0?RED:ready?SUN:DIM,0,
            ready?"Klara, pick a turn!":"Klara, wait for Luca to check the call.");
        txt(1226,684,21,CYAN,2,ready?"Luca, tell Klara which way to go!":
            pursuit.scan[1-pursuit.authentic]>=1?"Fake! Check the other call.":
            "Luca, use the arrows to scan a face.");
    } else if (pursuit.mode==TURN) {
        txt(640,687,22,CYAN,1,pursuit.toast==1?"Correct turn":"Trust paid off. Luca corrected your turn!");
        box(0,0,W,H,INK,255*clamp(1-fabsf(pursuit.clock-.83f)*3,0,1));
    } else if (pursuit.mode==WALL) {
        const char *lines[]={"Straight ahead!","That's a wall!","I can see that!","LUCA!","Trust me!"};
        int j=(int)clamp(pursuit.clock/1.12f,0,4);
        Col c=j%2?SUN:CYAN;
        panel(96,151,420,122,c);
        txt(123,190,20,c,0,j%2?"KLARA":"LUCA");
        txt(123,245,-39,WHITE,0,"%s",lines[j]);
        if (pursuit.clock>=5.3f) {
            keycap(433,664,85,"Enter",CYAN);
            txt(538,686,24,WHITE,0,"Luca, open the gate!");
        } else txt(640,686,22,DIM,1,"Gate locked. Wait for the signal.");
    } else txt(640,686,23,CYAN,1,"Gate open");
}
static void chaseDraw(void) {
    int offset=((int)pursuit.scroll)%W;
    drawBackdrop(7,offset);
    for(int j=0;j<2;j++) {
        int x=551+W*j-offset;
        if (x<-280 || x>W+90) continue;
        for(int i=0;i<2;i++) {
            int a=x+179*i;
            box(a-75,281,150,85,0x351f37,228);
            for(int y=281;y<366;y+=4) box(a-75,y,150,1,PRISM_PINK,40);
            if ((int)(g.time*1.53f)%2==i) mascot(0,1,a,323+4*sinf(g.time*5),72);
            else for(int k=0;k<3;k++) {
                int u=a-45+k*33;
                for (int d=0;d<=22;d++) {
                    box(u+22-d,323+d,6,2,PRISM_PINK,181);
                    box(u+22-d,323-d,6,2,PRISM_PINK,181);
                }
            }
        }
    }
    if (pursuit.mode==TRACK) { hurdle(0); hurdle(1); }
    if (pursuit.mode==WALL || pursuit.mode==OPENING) hallDoor();
    hallRunners();
    hallHUD();
}

#ifdef MC_TEST
static Input opticsBot(void) {
    Input k={0};
    static bool release;
    for (int i=0;i<3;i++) if (!optics.found[i]) {
        float dx=glassX(i,optics.target[i])-optics.x;
        float dy=glassY(i,optics.target[i])-optics.y;
        if (fabsf(dx)>5) k.key[1][dx>0?NAV_R:NAV_L]=true;
        if (fabsf(dy)>5) k.key[1][dy>0?NAV_D:NAV_U]=true;
        break;
    }
    if (glassCount()==3) k.key[0][ACT]=k.key[1][ACT]=true;
    else if (!release) {
        int i=optics.selected;
        if (glassFits(i)) k.key[0][NAV_D]=true;
        else if (optics.found[i]) k.key[0][NAV_R]=true;
    }
    release=!release;
    return k;
}
static Input chaseBot(void) {
    Input k={0};
    if (pursuit.mode==TRACK) {
        int i=pursuit.passed[0]?1:0;
        if (hurdleDistance(i)>0 && hurdleDistance(i)<chaseSpeed()*.52f)
            k.key[0][pursuit.obstacle[i]==5?NAV_U:NAV_D]=true;
    } else if (pursuit.mode==CALLS) {
        int i=pursuit.authentic;
        if (pursuit.scan[i]>=1) k.key[0][pursuit.way?NAV_R:NAV_L]=true;
        else if (fabsf(pursuit.x-callX(i))>12) k.key[1][i?NAV_R:NAV_L]=true;
    } else if (pursuit.mode==WALL && pursuit.clock>5.8f) k.key[1][ACT]=true;
    return k;
}
#endif
