// Shared terminal for chapters II and III. All choices are discrete taps.
// The archive and the rail dispatcher keep their evidence until a new run.
typedef struct {
    int chapter, left, right, camera[3], feed;
    bool ready[2], archive, moving, braking;
    int seen, route, selected, channel[3], stop;
    float travel, warning;
    const char *msg;
} PzState;
static PzState pz;

static int pzReceiver(void) {
    for (int j=0; j<3; ++j)
        if (pz.right == pz.channel[j]) return j;
    return -1;
}
static void puzzleInit(int chapter, unsigned seed) {
    pz = (PzState){.chapter=chapter};
    for (int j=0; j<3; ++j) {
        pz.camera[j]=(seed%3 + ((seed&16u)?2:1)*j)%3;
        if (pz.camera[j]==1) pz.feed=j;
        pz.channel[j]=((seed>>6)%7 + 2*j + (j==2))%7;
    }
    // Never start with all three switches correct.
    pz.route=1+(seed>>10)%6;
    if (chapter==2) pz.seen=1;
}
static void pzWarn(const char *text) {
    pz.msg=text;
    pz.warning=3.3f;
    tone(198,.08f,.38f,-250);
}
static void pzShift(int *n, int dir, int count, int player) {
    if (!dir) return;
    *n=(*n+count+dir)%count;
    pz.ready[player]=false;
    pz.warning=0;
    tone(player?540:370,.05f,.11f,-240);
}
static bool puzzleStep(Input k, Input old, float dt) {
    if (pz.warning>0) pz.warning-=dt;
    int dir[2], pressed[2];
    for (int i=0; i<2; ++i) {
        bool *a=k.key[i], *b=old.key[i];
        dir[i]=((a[NAV_R]&&!b[NAV_R])||(a[NAV_D]&&!b[NAV_D]))
              -((a[NAV_L]&&!b[NAV_L])||(a[NAV_U]&&!b[NAV_U]));
        pressed[i]=a[ACT]&&!b[ACT];
    }
    if (pz.chapter==2) {
        pzShift(&pz.left,dir[0],3,0);
        pzShift(&pz.right,dir[1],pz.archive?13:3,1);
        pz.seen |= 1 << pz.left;
        for (int i=0; i<2; ++i) if (pressed[i]) {
            pz.ready[i]=!pz.ready[i];
            note(i);
        }
        if (pz.ready[0] && pz.ready[1]) {
            pz.ready[0]=pz.ready[1]=false;
            if (!pz.archive && pz.seen!=7)
                pzWarn("Shine the light on all three ovens. Watch for flashes on the monitors.");
            else if (pz.archive && pz.right!=5)
                pzWarn("Find the frame with all three masks. Scroll through the footage.");
            else if (pz.left!=1 || (!pz.archive && pz.right!=pz.feed))
                pzWarn(pz.archive?"There's a wall behind that oven. Look for the opening.":"No match. Find the oven and the screen where the flash is missing.");
            else if (pz.archive) return true;
            else {
                pz.archive=true;
                pz.left=0; pz.right=12;
                pz.warning=0;
                tone(180,.07f,.75f,700);
            }
        }
    } else if (pz.braking) {
        pz.travel-=dt*2.8f;
        if (pz.travel<=-.22f) pz.moving=pz.braking=false;
    } else if (pz.moving) {
        int prev=(int)pz.travel;
        pz.travel+=dt*1.25f;
        if ((int)pz.travel!=prev) tone(330+80*prev,.055f,.4f,40);
        if (pz.stop<3 && pz.travel>=pz.stop+.31f) {
            pz.braking=true;
            pz.left=pz.stop;
            pzWarn("Emergency stop. Flip the highlighted switch and try again.");
        } else if (pz.travel>=3.18f && pz.travel-dt*1.25f<3.18f) {
            tone(784,.077f,.96f,-20);
            tone(1175,.055f,1.3f,5);
        } else if (pz.travel>=3.95f) return true;
    } else {
        pzShift(&pz.left,dir[0],3,0);
        pzShift(&pz.right,dir[1],7,1);
        if (pressed[0]) {
            // The lever for each junction is linked to the one on its right.
            pz.selected ^= (3<<pz.left)&7;
            pz.warning=0;
            tone(160,.12f,.22f,-450);
        }
        if (pressed[1]) {
            int j=pzReceiver();
            if (pz.seen!=7) {
                if (j<0) pzWarn("Static. Tune to one of the frequencies above the switches.");
                else if (pz.seen&(1<<j)) pzWarn("Signal already received. Pick a frequency without a check mark.");
                else {
                    pz.seen |= 1<<j;
                    pz.warning=0;
                    note(1);
                }
            }
            else {
                pz.stop=0;
                while (pz.stop<3 && !((pz.route^pz.selected)&(1<<pz.stop))) ++pz.stop;
                pz.travel=-.22f;
                pz.moving=true;
                pz.warning=0;
                note(1);
            }
        }
    }
    return false;
}
static void pzBracket(int x,int y,int w,int h,Col c) {
    border(x,y,w,h,c,115);
    for (int n=0;n<4;n++) {
        int a=x+(n&1?w-2:0), b=y+(n&2?h-2:0);
        box(a-(n&1?16:0),b,18,2,c,255);
        box(a,b-(n&2?16:0),2,18,c,255);
    }
}
static void pzOven(int x, int y, bool lamp, bool monitor) {
    Col shell=monitor?0x547475:0x996549;
    Col edge=monitor?0x94beb5:0xffb877;
    ellipse(x,y,110,10,0,115);
    box(x-86,y-85,172,85,INK,255);
    ellipse(x,y-78,86,52,INK,255);
    ellipse(x,y-78,83,49,shell,255);
    box(x-83,y-78,166,70,shell,255);
    for (int i=0; i<5; i++) {
        int w=i==0?59:i==1?77:83;
        box(x-w,y-110+20*i,w*2,3,INK,130);
        for(int j=-1;j<2;j++) box(x+j*45+15*(i&1),y-108+20*i,3,18,INK,125);
    }
    ellipse(x,y-68,63,42,edge,210);
    box(x-63,y-68,126,45,edge,210);
    ellipse(x,y-66,58,39,INK,255);
    box(x-58,y-66,116,43,INK,255);
    for (int i=0; i<5; i++) {
        int h=9+(int)(6*sinf(5*g.time+i+x));
        ellipse(x-40+20*i,y-36,12,h,monitor?CYAN:RED,145);
    }
    box(x-72,y-31,144,8,edge,255);
    box(x-74,y-23,148,5,INK,190);
    for(int i=-1;i<=1;i++) box(x-5+i*19,y-15,10,5,INK,210);
    glow(x,y-43,58,monitor?CYAN:SUN,49);
    if (lamp) {
        glow(x,y-65,102,WHITE,260);
        ellipse(x,y-65,44,42,WHITE,112);
        ellipse(x,y-65,33,32,WHITE,124);
        if (monitor) {
            box(x-119,y-70,238,10,WHITE,75);
            box(x-98,y-66,196,2,WHITE,200);
        }
    }
}
static void pzScan(int x,int y,int w,int h) {
    for (int j=0;j<h;j+=4) box(x,y+j,w,1,INK,85);
    box(x,y+(int)(g.time*48)%h,w,1,WHITE,38);
}
static void pzLive(void) {
    for (int j=0;j<3;j++) {
        int x=284+j*356;
        bool lit=pz.left==j;
        bool echo=pz.camera[j]==pz.left && j!=pz.feed;
        box(x-167,154,334,187,0x352725,245);
        for (int k=0;k<7;k++) box(x-167,160+k*22,334,2,INK,95);
        pzOven(x,324,lit,false);
        if (lit) {
            for (int k=0;k<75;k++)
                box(x-41+k/2,266+k,83-k,1,SUN,71);
            pzBracket(x-168,153,336,189,SUN);
        }
        txt(x-151,181,17,(pz.seen&(1<<j))?SUN:DIM,0,"0%d",j+1);
        if (lit && pz.ready[0]) tick(x+141,175,SUN);
        box(x-167,363,334,187,echo?0x43645e:0x163334,255);
        for (int k=0;k<7;k++) box(x-167,370+k*22,334,2,INK,90);
        pzOven(x,533,echo,true);
        pzScan(x-167,363,334,187);
        if (pz.right==j) {
            pzBracket(x-168,362,336,189,CYAN);
            if (pz.ready[1]) tick(x+141,385,CYAN);
        }
        txt(x-151,391,17,CYAN,0,"CAM %c",'A'+j);
        ellipse(x-144,529,4,4,RED,140+110*sinf(g.time*4));
        txt(x-130,534,14,WHITE,0,"REC");
    }
}
static void pzMask(int x,int y,int side) {
    ellipse(x,y,32,5,INK,140);
    for (int i=-1;i<=1;i+=2) {
        box(x-6+i*11,y-43,12,43,0x0b191e,255);
        box(x-9+i*11+4*side,y-5,19,5,INK,255);
    }
    ellipse(x,y-66,26,29,0x365557,255);
    box(x-26,y-66,52,30,0x365557,255);
    box(x-23,y-66,46,30,0x0b191e,255);
    box(x-26,y-48,52,6,0x274147,255);
    ellipse(x,y-87,23,24,0x0b191e,255);
    ellipse(x+3*side,y-85,16,17,0xb4cdc1,255);
    for(int i=-1;i<=1;i+=2) ellipse(x+5*side+i*7,y-88,5,3,INK,255);
    box(x+5*side-5,y-77,10,3,INK,255);
    for(int i=0;i<10;i++) line(x+side*17,y-64+i,x+side*50,y-71+i,0x182e33,255);
    ellipse(x+side*51,y-67,6,7,INK,255);
}
static void pzArchive(void) {
    int t=pz.right;
    int distance=abs(t-5);
    int opened=distance>3?0:132-distance*36;
    box(117,154,1046,290,0x254548,255);
    for (int j=0;j<9;j++) {
        box(117,160+24*j,1046,2,INK,78);
        for (int k=0;k<12;k++)
            box(151+k*87+40*(j&1),162+24*j,2,22,INK,78);
    }
    box(117,347,1046,97,0x183337,255);
    for (int j=-9;j<=9;j++) line(640+j*53,347,640+j*63,442,CYAN,19);
    for (int j=0;j<4;j++) box(117,350+19*j+j*j*3,1046,1,CYAN,32);
    box(568,217,144,147,INK,255);
    box(573,221,134,139,0,255);
    for(int j=0;j<6;j++) box(575,298+j*10,128-j*10,7,0x244145,255);
    for(int j=0;j<3;j++) {
        int x=284+j*356;
        if (j==1) x+=opened;
        pzOven(x,374,false,true);
        if(j==pz.left) {
            pzBracket(x-96,230,192,155,SUN);
            if(pz.ready[0]) tick(x+79,248,SUN);
        }
        txt(x,413,19,pz.left==j?SUN:DIM,1,"OVEN  0%d",j+1);
    }
    if (distance<3) pzMask(475-distance*85,366,1);
    if (distance<2) pzMask(572-distance*75,387,1);
    if (distance==0) pzMask(895,383,-1);
    pzScan(117,154,1046,290);
    box(117,154,1046,42,INK,190);
    txt(138,181,16,CYAN,0,"CAM %c    /    BACKUP",'A'+pz.feed);
    txt(1140,181,16,WHITE,2,"00 : 13 : 07    /    %03d",112+t);
    txt(126,475,15,DIM,0,"FOOTAGE     /     00 : 13");
    txt(1155,475,15,CYAN,2,"FRAME  %03d  /  124",112+t);
    for (int i=0;i<13;i++) {
        int x=166+79*i;
        bool sel=i==t;
        box(x-36,489,72,54,sel?CYAN:DIM,sel?48:13);
        for(int j=-2;j<=2;j++) {
            box(x-3+j*13,493,6,4,sel?CYAN:DIM,95);
            box(x-3+j*13,535,6,4,sel?CYAN:DIM,95);
        }
        if (sel) pzBracket(x-36,489,72,54,CYAN);
        txt(x,523,19,sel?CYAN:DIM,1,"%03d",112+i);
        if(sel && pz.ready[1]) tick(x+25,515,CYAN);
    }
}

static void pzRail(int x,int y,int u,int v,Col c,int alpha) {
    for (int j=-4;j<=4;j++) line(x,y+j,u,v+j,c,abs(j)==4?alpha:alpha*2/3);
}
static int pzLevel(int j) { return pz.selected&(1<<j) ? 1:-1; }
static void pzLocomotive(int x,int y) {
    glow(x+30,y-9,45,SUN,105);
    for(int j=-1;j<2;j++) {
        ellipse(x+22*j,y-3,7,7,INK,255);
        ellipse(x+22*j,y-3,5,5,WHITE,225);
    }
    box(x-35,y-33,69,25,SUN,255);
    box(x-36,y-30,72,11,WHITE,255);
    box(x-36,y-20,72,4,RED,255);
    box(x-30,y-36,58,4,WHITE,255);
    box(x-21,y-40,24,4,DIM,255);
    box(x+31,y-11,8,4,WHITE,255);
    for(int j=0;j<6;j++) box(x-32+j*11,y-29,8,8,INK,255);
}
static int pzFrequency(int i) { return 84+2*i; }
static void pzRails(void) {
    const int start=220, mid=313, pitch=280, rise=75;
    box(117,154,1046,295,0x0a2024,255);
    for(int i=0;i<43;i++) box(136+i*24,154,1,295,CYAN,12);
    for(int i=0;i<12;i++) box(117,167+i*24,1046,1,CYAN,12);
    pzRail(137,mid,start,mid,SUN,255);
    pzRail(start+pitch*3,mid,1147,mid,SUN,255);
    for(int j=0;j<3;j++) {
        int x=start+j*pitch;
        bool tuned=pz.channel[j]==pz.right, seen=pz.seen&(1<<j);
        Col c=tuned?CYAN:seen?WHITE:DIM;
        if(tuned) {
            box(x+4,155,pitch-8,292,CYAN,13);
            box(x+4,154,pitch-8,2,CYAN,255);
            if(!pz.moving) glow(x+140,194,57,CYAN,55);
        }
        txt(x+140,187,19,c,1,"%d MHz",pzFrequency(pz.channel[j]));
        if (seen) tick(x+85,180,CYAN);
        for (int s=-1;s<=1;s+=2) {
            int y=mid+s*rise;
            bool active=pzLevel(j)==s;
            bool closed=(pz.route&(1<<j))?s<0:s>0;
            Col track=active?SUN:DIM;
            int a=active?255:70;
            pzRail(x,mid,x+rise,y,track,a);
            pzRail(x+rise,y,x+pitch-rise,y,track,a);
            pzRail(x+pitch-rise,y,x+pitch,mid,track,a);
            if (seen && closed) {
                ellipse(x+140,y,20,20,INK,255);
                for(int n=-2;n<=2;n++) {
                    line(x+130+n,y-10,x+150+n,y+10,RED,255);
                    line(x+130+n,y+10,x+150+n,y-10,RED,255);
                }
            } else if (!seen) {
                ellipse(x+140,y,17,17,INK,255);
                txt(x+140,y+7,20,DIM,1,"?");
            } else {
                ellipse(x+140,y,13,13,CYAN,255);
                tick(x+140,y,INK);
            }
        }
        if (!pz.moving && j==pz.left) {
            glow(x,mid,57,SUN,150);
            pzBracket(x-26,mid-26,52,52,SUN);
            txt(x+140,mid+5,16,SUN,1,"%s",j==0?"LEVER  1 + 2":j==1?"LEVER  2 + 3":"LEVER  3");
        }
        ellipse(x,mid,19,19,j==pz.left?SUN:DIM,255);
        ellipse(x,mid,17,17,j==pz.left?SUN:INK,255);
        txt(x,mid+7,20,j==pz.left?INK:WHITE,1,"%d",j+1);
    }
    int xEnd=1122;
    bool picked=pz.moving && pz.travel>=3.18f;
    if (!picked) {
        glow(xEnd,mid-34,55,CYAN,120);
        ellipse(xEnd-13,mid-34,11,11,CYAN,255);
        ellipse(xEnd-13,mid-34,6,6,INK,255);
        box(xEnd-4,mid-37,25,6,CYAN,255);
        box(xEnd+16,mid-31,5,7,CYAN,255);
        box(xEnd+5,mid-31,5,5,CYAN,255);
        txt(xEnd,mid+32,15,CYAN,1,"KEY");
    }
    txt(162,mid+32,15,DIM,1,"DEPOT");
    float pos=pz.moving?pz.travel:-.22f;
    if (pos>3.21f) pos=3.21f;
    int trainX=start+(int)(pitch*pos);
    int trainY=mid;
    if (pos>=0 && pos<3) {
        int j=(int)pos;
        int t=trainX-start-j*pitch;
        int off=t<rise?t:t>pitch-rise?pitch-t:rise;
        trainY+=off*pzLevel(j);
    }
    pzLocomotive(trainX,trainY);
    if (picked) {
        float progress=(pz.travel-3.18f)/.77f;
        glow(trainX,trainY-18,95,CYAN,170*(1-progress));
        for(int i=0;i<12;i++) {
            float d=(24+progress*45), a=i*.523599f;
            diamond(trainX+d*sinf(a),trainY-20+d*cosf(a),6-4*progress,WHITE,255*(1-progress));
        }
        tick(xEnd,mid+27,CYAN);
    }
    txt(118,482,15,DIM,0,"RECEIVER   /   MHz");
    txt(1162,482,15,CYAN,2,"SIGNALS    %d / 3",!!(pz.seen&1)+!!(pz.seen&2)+!!(pz.seen&4));
    for(int i=0;i<7;i++) {
        int x=190+150*i;
        bool sel=pz.right==i;
        box(x-72,496,144,48,sel?CYAN:DIM,sel?43:13);
        if(sel) pzBracket(x-72,496,144,48,CYAN);
        txt(x-47,527,20,sel?CYAN:DIM,0,"%d",pzFrequency(i));
        bool signal=false;
        for(int j=0;j<3;++j) if(pz.channel[j]==i && (sel || (pz.seen&(1<<j)))) signal=true;
        for(int j=0;j<14;j++) {
            int h=1+(signal?5:1)*fabsf(sinf(.68f*j+g.time*3))+((signal&&sel)?6:0);
            box(x+j*4,520-h,2,2*h,sel?CYAN:DIM,signal?255:85);
        }
    }
}

static void puzzleDraw(void) {
    bool rails=pz.chapter==3;
    const char *title=rails?"DISPATCH":pz.archive?"BAKERY ARCHIVE":"BLIND SPOT";
    const char *hint;
    if (rails)
        hint=pz.moving?(pz.braking?"Track blocked. Train returning to depot.":pz.travel>=3.18f?
            "Key recovered. Route clear.":"Train in motion. Watching the signals."):pz.seen==7?
            "Route the yellow line around the red crosses, then send the train.":
            "Luca, tune to the three frequencies above the tracks. Press Enter on each one.";
    else if (pz.archive)
        hint="Find the frame with three masked figures. Select the oven hiding the passage.";
    else
        hint="Check all three ovens in turn. Find the oven and camera with no flash.";
    box(0,0,1280,720,INK,125);
    panel(81,35,1118,647,CYAN);
    box(116,61,4,32,SUN,255);
    txt(138,92,-34,WHITE,0,"%s",title);
    txt(1160,86,17,CYAN,2,"%s",rails?"03   /   METRO     +     NODE  03":
            pz.archive?"02   /   FOOTAGE     +     02  /  02":"02   /   FOOTAGE     +     01  /  02");
    txt(117,129,20,WHITE,0,"%s",hint);
    if (rails) pzRails();
    else if (pz.archive) pzArchive();
    else pzLive();
    if (pz.warning>0) {
        box(117,555,1046,35,RED,28);
        txt(640,579,18,RED,1,"%s",pz.msg);
    } else if (rails) {
        txt(640,578,17,DIM,1,"Klara, each lever flips its switch and the next one to the right. The last lever only flips its own.");
    } else {
        txt(640,578,17,DIM,1,"%s",pz.ready[0]?"Klara is ready. Luca, press Enter to check.":
            pz.ready[1]?"Luca is ready. Klara, press E to check.":
            "Confirm both choices.  •  Press your key again to undo.");
    }
    box(117,598,1046,1,DIM,66);
    box(640,612,1,42,DIM,66);
    txt(119,641,19,SUN,0,"KLARA");
    keycap(211,621,56,"A / D",SUN);
    txt(278,641,18,WHITE,0,"%s",rails?"Switch":pz.archive?"Oven":"Light");
    keycap(398,621,33,"E",SUN);
    txt(443,641,18,SUN,0,"%s",rails?"Flip":pz.ready[0]?"Undo":"Select");
    txt(674,641,19,CYAN,0,"LUCA");
    for(int s=-1;s<=1;s+=2) {
        int x=782+s*18;
        keycap(x-15,621,30,"",CYAN);
        box(x-8,633,17,2,CYAN,255);
        for(int j=0;j<2;j++) {
            line(x+s*8,633+j,x+s*2,627+j,CYAN,255);
            line(x+s*8,633+j,x+s*2,639+j,CYAN,255);
        }
    }
    txt(827,641,18,WHITE,0,"%s",rails?"Tune":pz.archive?"Frame":"Camera");
    keycap(948,621,75,"ENTER",CYAN);
    txt(1035,641,18,CYAN,0,"%s",rails?(pz.seen==7?"Send":"Scan"):pz.ready[1]?"Undo":"Select");
}

#ifdef MC_TEST
static Input puzzleBot(void) {
    Input k={0};
    if (pz.chapter==2) {
        if (!pz.archive && pz.seen!=7) k.key[0][NAV_R]=true;
        else if (!pz.ready[0]) k.key[0][pz.left==1?ACT:NAV_R]=true;
        int targetFrame=pz.archive?5:pz.feed;
        if (!pz.ready[1]) k.key[1][pz.right==targetFrame?ACT:NAV_L]=true;
    } else if (!pz.moving) {
        if (pz.seen!=7) {
            int j=pzReceiver();
            k.key[1][j>=0 && !(pz.seen&(1<<j))?ACT:NAV_R]=true;
        }
        else if (pz.selected==pz.route) k.key[1][ACT]=true;
        else {
            int j=0;
            while (!((pz.selected^pz.route)&(1<<j))) ++j;
            k.key[0][pz.left==j?ACT:NAV_R]=true;
        }
    }
    return k;
}
#endif
