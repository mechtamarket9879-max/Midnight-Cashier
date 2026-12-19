
static void shade(int x,int y,int w,int h,bool vertical,int a,int b,Col ink){
    int n=vertical?h:w;
    for(int i=0;i<n;i++){
        int v=a+(b-a)*i/n;
        if(v)box(vertical?x:x+i,vertical?y+i:y,vertical?w:1,vertical?1:h,ink,v);
    }
}
static void sparkle(int x,int y,int s,Col c){
    diamond(x,y,s/2,c,255);
    for(int j=-1;j<=1;j++){
        box(x+j,y-s+abs(j)*3,1,2*s-abs(j)*6,c,255);
        box(x-s+abs(j)*3,y+j,2*s-abs(j)*6,1,c,255);
    }
}
static void marker(int cx,int cy,int w,int h,Col c){
    for(int j=-1;j<2;j+=2)for(int i=-1;i<2;i+=2){
        int x=cx+i*w/2,y=cy+j*h/2;
        box(x-(i>0?10:0),y,12,2,c,230);
        box(x,y-(j>0?10:0),2,12,c,230);
    }
}
static void stripe(int x,int y,int w,Col col){
    box(x,y,w,1,col,125);
    diamond(x,y,3,col,255);diamond(x+w,y,3,col,255);
}
static void marble(int x,int y,int r,Col color){
    ellipse(x,y,r+4,r+4,INK,234);
    arc(x,y,r,r,1,color,196,2);diamond(x,y,r/2,color,255);
}
static void floating(int which,int x,int y,int sz,bool stars){
    float t=g.time*3.1f+which*1.83f;
    int pose=stars?2:(sinf(t*.73f)>.4f?1:0);
    x+=sinf(t*.57f)*sz*.085f;y+=sinf(t)*sz*.047f;
    mascot(which,pose,x,y,sz);
    if(stars)for(int i=0;i<5;i++){
        float u=6.2832f*i/5+t*.36f;
        sparkle(x+cosf(u)*sz*.47f,y+sinf(u)*sz*.38f,5+3*sinf(t+i),i&1?WHITE:SUN);
    }
}
static void titleScreen(void){
    drawBackdrop(1,0);drizzle();
    shade(0,0,830,H,false,250,0,0x040d18);
    shade(0,0,543,H,false,160,0,0x05131c);
    shade(0,435,W,285,true,0,238,0x06101b);
    int yo=(1-easeOut(g.age*1.4f))*24;
    for(int i=0;i<2;i++){
        int x=i?954:750,y=i?551:563;
        ellipse(x,y,56,8,0x090e12,172);
        drawHero(i,x,y,i?3:1,0,g.time*.73f+i*.34f,i?176:162);
    }
    int u=68;
    stripe(u,76,46,SUN);
    txt(u+64,82,16,SUN,0,"CASE  117     /     PARIS     2047");
    txt(u-3,197+yo,-105,WHITE,0,"MIDNIGHT");
    txt(u-3,304+yo,-111,SUN,0,"CASHIER");
    txt(u+2,349+yo,23,WHITE,0,"A mystery for two");
    stripe(u+3,391,358,0xce9561);
    txt(u+2,440,17,DIM,0,"CHOOSE A CHAPTER");
    keycap(u,461,34,"<",WHITE);keycap(u+340,461,34,">",WHITE);
    txt(u+187,482,21,WHITE,1,"%s     %s",numerals[z.option],chapters[z.option]);
    int y=529;
    box(u,y,374,60,SUN,252);
    txt(u+23,y+39,23,INK,0,z.option==1?"Start game":"Start chapter");
    border(u+276,y+14,78,32,INK,168);
    txt(u+315,y+36,16,INK,1,"ENTER");
    sparkle(u+371,y+1,9+4*sinf(g.time*4),WHITE);
    box(0,629,W,91,0x06121b,211);box(0,629,W,1,SUN,59);
    for(int i=0;i<2;i++){
        int x=68+i*382;
        txt(x,681,-22,pen[i],0,i?"02    LUCA":"01    KLARA");
        keycap(x+134,659,86,i?"Arrows":"WASD",pen[i]);
        txt(x+234,679,17,DIM,0,"+");
        keycap(x+262,659,i?74:37,act[i],pen[i]);
    }
    txt(1215,680,16,DIM,2,"F1   Controls      F11   Full screen");
}
static void chapterCard(void){
    drawBackdrop(z.scene,0);
    if(z.scene==1)drizzle();
    box(0,0,W,H,0x020c13,174);
    int y=362+(1-easeOut(g.age*1.42f))*49;
    txt(640,y-82,18,SUN,1,"PARIS  2047     /     %s",sets[z.scene].hour);
    stripe(407,y-46,192,SUN);stripe(681,y-46,192,SUN);
    txt(640,y-34,-29,SUN,1,"%s",numerals[z.chapter]);
    txt(640,y+54,-69,WHITE,1,"%s",chapters[z.chapter]);
    txt(640,y+115,22,DIM,1,"%s",sets[z.scene].name);
    box(0,0,W,H,0x030c11,255*(1-sat(g.age*2.6f)));
}
static void eyes(int who,int expression,float t,int y){
    int x=W-(int)(458*easeOut(t*4.8f)),w=458,h=139;
    Col c=pen[who];int xx=who?70:89,yy=who?143:157;
    box(x-13,y-7,w+15,h+14,INK,255);box(x-8,y-4,w+8,h+8,c,255);
    box(x,y,w,h,0x172338,255);
    for(int j=0;j<h;j+=4)box(x,y+j,w,1,c,j%8==0?44:75);
    sprite(heads[who],expression%3*384+xx,expression/3*384+yy,212,65,x,y,w,h,false,false);
    for(int i=0;i<15;i++){
        int l=14+i*i*3%95;
        box(x-l-14,y+(i*569)%h,l,1,c,164);
    }
    for(int j=0;j<h;j++)box(x-16,y+j,(h-j)/5+2,1,INK,255);
    line(x-16+h/5,y,x-16,y+h,c,255);
}
static void doorScene(void){
    float t=g.age;int px=W-easeOut(t*2.1f)*849;
    int d=t>=1.1f;
    box(0,0,W,H,INK,62);box(px-13,0,13,H,INK,255);box(px-7,0,4,H,SUN,255);
    sprite(door,d*950+10,12,929,796,px,0,849,720,false,false);
    if(t>=1.95f)eyes(0,4,t-1.95f,345);
    box(0,0,W,H,WHITE,(int)(104*(1-sat(fabsf(t-1.1f)*7.1f))));
    box(0,0,W,H,INK,255*sat((t-3.53f)*2.5f));
}
static void display(void){
    const int *s=sets[z.scene].screen;
    if(!s[2])return;
    int x=s[0]*2,y=s[1]*2,w=(s[2]-s[0])*2,h=(s[3]-s[1])*2;
    int cx=x+w/2,cy=y+h/2;
    box(x,y,w,h,0x071923,213);
    if(z.mode==TALK&&z.beat==TV){
        box(x,y,w,h,SUN,255);
        txt(cx,cy+14,-44,INK,1,"Zcash");
    }else if(z.mode==TALK&&((z.beat==CALL&&z.line<=6)||(z.beat==LOGS&&z.line==4))){
        face(2,cue()->who==2?cue()->emotion:0,cx,y+h,h);
    }else if(z.scene==0&&z.keys==0){
        txt(cx,cy+8,-25,WHITE,1,"00 : 17");
    }else if(z.scene==4&&z.keys<3){
        txt(cx,cy+7,20,SUN,1,"00:00     /     PLATFORM  03");
    }else{
        int n=z.keys?z.keys:1;
        bool shock=z.mode==TALK&&(z.beat==FIRSTKEY||z.beat==MOUSE||z.beat==TRAIN||z.beat==AUTHORIZE);
        if(z.scene==6||z.scene==9){
            if(z.mode==TALK&&z.beat==PINK)mascot(0,cue()->who==3&&cue()->emotion==5?3:0,cx,cy,h-12);
            else if(z.mode==TALK&&(z.beat==LOCAL||z.beat==LOCKDOWN))txt(cx,cy+5,18,CYAN,1,"OFFLINE");
            else floating(0,cx,cy,h-12,false);
        }else for(int j=0;j<n;j++){
            int size=(int)fminf(h-4,w/n-3);
            floating(j,x+(j*2+1)*w/(n*2),cy,size,shock&&j==n-1);
        }
    }
    for(int i=0;i<h;i+=5)box(x,y+i,w,1,0x03070d,58);
    box(x,y+(int)(g.time*37)%h,w,2,CYAN,38);
}
static void heroWorld(int i){
    Player *p=&g.p[i];int x=p->x,y=p->y;
    int h=clamp(132+(y-379)*.135f,125,176)+i*12;
    int a=p->moving?(p->faceTime>.62f?2:1):0;
    float phase=p->moving?p->cycle:g.time*.73f+i*.36f;
    if(z.reach[i]>0){a=3;phase=1-z.reach[i]/.68f;}
    else if(z.engaged[i])a=i&&z.scene>1&&z.scene!=10?8:4;
    else if(!p->moving&&z.mode==WALK&&nearby(i))a=4;
    if(z.scene==10){h=125+i*10;a=8;}
    if(i==0&&a==4){
        int u=p->dir==3?-1:p->dir==1?1:0,v=p->dir==2?-1:p->dir?0:1;
        for(int j=-40;j<=40;j++)line(x+u*31,y-h/2,x+u*123+j*v,y-h/2+v*90+j*u,0xffd588,24);
        glow(x+u*122,y-h/2+v*90,53,0xffd88c,86);
    }
    ellipse(x,y,44,8,0x030814,124);
    drawHero(i,x,y,p->dir,a,phase,h);
    if(z.mode==WALK){
        ellipse(x,y+5,11,3,pen[i],220);
        if(z.engaged[i])tick(x,y-h-16,pen[i]);
    }
}
static void landmark(Landmark t,int i,int extra){
    bool in=distanceTo(i,t.x,t.y)<(extra?89:90);
    int w=width(0,16,t.label)+(in?78:24);
    if(!i&&in)w-=30;
    int x=clamp(2*t.x,w/2+12,W-w/2-12),y=t.y*2;
    int py=y-(extra?242:198)+(int)(sinf(g.time*3+i)*3);
    if(z.scene==1&&i)py+=43;
    if(extra&&z.scene==2)py-=6;
    Col c=extra?WHITE:pen[i];
    box(x-w/2,py-24,w,34,INK,234);
    box(x-w/2,py+10,w,2,c,225);
    txt(x,py-1,16,c,1,in?"%s   %s":"%s%s",in?act[i]:"",t.label);
    for(int j=0;j<6;j++)box(x-5+j,py+14+j,11-j*2,1,c,255);
    if(!extra||in||!z.engaged[i]){
        arc(2*t.x,y,extra?32:45,extra?8:11,1,c,in?235:134,2);
        if(!in)diamond(2*t.x,y,5,c,255);
    }
}
static void directions(void){
    const Location *loc=sets+z.scene;
    box(21,19,322,46,INK,224);
    box(21,19,4,46,SUN,255);
    txt(40,49,19,WHITE,0,"%s   /   %s",numerals[z.chapter],loc->name);
    txt(327,48,16,SUN,2,"%s",loc->hour);
    for(int i=0;i<2;i++)if(!z.engaged[i])landmark(loc->spot[i],i,0);
    int j=bonusId();
    if(j>=0&&!z.extra[j]&&!z.engaged[1])landmark(bonusPoint[j],1,1);
    shade(0,637,W,83,true,0,228,0x030b12);
    for(int i=0;i<2;i++){
        int x=i?W-29:29,align=i?2:0;
        txt(x,698,17,pen[i],align,"%s    /    %s     %s",i?"LUCA":"KLARA",z.engaged[i]?"Ready":i?"Arrows + Enter":"WASD + E",
            z.engaged[i]?"":loc->spot[i].label);
    }
    txt(640,697,15,DIM,1,"F1    Help");
}
static void roomScene(void){
    drawBackdrop(z.scene,0);
    if(z.scene==1)drizzle();
    if(z.scene!=7)display();
    int first=g.p[0].y>g.p[1].y;
    heroWorld(first);heroWorld(1-first);
    if(z.mode==WALK)directions();
}
static void sideScene(void){
    drawBackdrop(z.scene,0);display();
    bool result=z.mode==RESULT;
    bool afterwards=z.mode==TALK;
    float u=result?g.age:0;
    float a=easeOut((u-.06f)*2.1f);
    int x=272,y=1016;
    bool hitK=z.decisions[0]==1,hitL=z.decisions[1]==1;
    if(result){
        if(hitL){
            int bot=209+240*easeOut(u*2);
            box(226,190,32,bot-183,0x522b20,255);
            box(236,190,6,bot-183,RED,255);
            for(int i=-1;i<2;i+=2)for(int j=-8;j<=8;j++)
                line(242+i*48+j,bot,242+i*67+j,bot+91,0xaa5133,255);
            box(174,bot,136,26,0x46262a,255);
            box(174,bot+8,136,6,RED,255);
            x-=a*126;
        }else if(hitK){
            int r=865-540*easeOut((u-.1f)*1.32f);
            box(r-52,513,104,54,0x2d3236,255);border(r-52,513,104,54,SUN,255);
            for(int i=-1;i<2;i+=2)ellipse(r+i*34,581,13,13,0x040a13,255);
            y+=a*115;
            if(u<.28f){glow(x+120,436,75,SUN,200);line(x+118,436,1210,380,SUN,230);}
        }else{x-=88*a;y+=88*a;}
    }
    if(afterwards){x=319;y=962;}
    for(int i=0;i<2;i++){
        int px=i?y:x;
        int pose=z.scene==9?4:afterwards?0:7;
        if(result){
            if(u<.74f)pose=(z.decisions[i]==2?(i&&hitK?9:6):9);
            else pose=i?4:7;
        }
        ellipse(px,598,80,13,INK,181);
        drawHero(i,px,598,i?3:1,pose,result?fminf(u*1.53f,.98f):g.time*.64f,227+i*17);
    }
}
