
static void wrap(int x,int y,int w,int size,int height,Col c,const char *s,int visible){
    char linebuf[450];int n=0;
    while(*s&&visible>0){
        const char *start=s,*lastSpace=NULL,*end=s;
        int px=0;
        while(*s){
            if(*s==' ')lastSpace=s;
            int r=rune(&s);
            px+=glyph(0,size,r)->advance;
            if(px>w&&lastSpace){
                end=lastSpace;s=end+1;break;
            }
            end=s;
        }
        n=0;
        const char *p=start;
        while(p<end&&visible-->0)rune(&p);
        n=(int)(p-start);
        if(n>=(int)sizeof linebuf)n=sizeof linebuf-1;
        memcpy(linebuf,start,n);linebuf[n]=0;
        txt(x,y,size,c,0,"%s",linebuf);
        y+=height;visible--;
    }
}
static void monitor(int person,int pose){
    int x=640,y=252;
    Col col=person==2?VIOLET:ROSE;
    box(x-246,77,492,333,0x051522,235);
    border(x-246,77,492,333,col,184);
    marker(x,243,502,343,col);
    txt(x-222,109,15,col,0,person==2?"IN   /   LE-BAGETE":"LOCAL   /   LUMI");
    for(int j=0;j<5;j++)box(x+181+j*9,108-j*3,6,4+j*3,col,218);
    if(person==2)face(2,pose,x,397,278);
    else floating(0,x,y,243,true);
    for(int j=0;j<322;j+=4)box(x-241,82+j,482,1,0x041322,46);
}
static void telephone(void){
    box(460,44,360,414,0x090c13,255);
    border(460,44,360,414,CYAN,235);
    box(477,60,326,377,0x142634,255);
    txt(501,94,16,CYAN,0,"06:16     /     OFFLINE");
    for(int i=0;i<4;i++){
        int u=1+2*(i%2),v=i/2;
        floating(i,490+u*75,194+v*147,136,i==0&&z.line==1);
    }
}
static void dialogue(void){
    const Cue *c=cue();
    int i=c->who,e=c->emotion;
    bool photo=z.beat==INTRO&&z.line>=2;
    if(photo){
        int delta=easeOut((g.age-.5f)*.11f)*68;
        sprite(meeting,0,0,meeting.w,meeting.h,-delta/2,-delta/3,W+delta,H+delta,false,false);
    }
    if(z.beat==INTRO&&z.line<2){
        shade(0,0,W,333,true,178,0,INK);
        txt(62,90,-43,WHITE,0,"PARIS    /    2047");
        txt(65,128,19,SUN,0,"00:17      SAINT-GERMAIN BANK");
    }
    if(z.beat==CALL&&z.line<7){
        box(0,0,W,H,0x050c18,123);
        monitor(2,i==2?e:0);
    }
    if(z.beat==FIRSTKEY&&z.line>=3&&z.line<=6){
        box(0,0,W,H,0x0c0914,99);monitor(3,0);
    }
    if(z.beat==LOCAL){
        box(0,0,W,H,0x03070c,176);telephone();
    }
    if((z.beat==CALL&&z.line==7)||(z.beat==PINK&&z.line==9)){
        float q=1-sat(z.lineAge*.78f);
        for(int j=0;j<42;j++){
            int y=(j*173+((int)(g.time*16))*59)%H;
            box((j*947)%980,y,180+j*211%730,1+j%12,j&1?CYAN:ROSE,156*q);
        }
    }
    if((z.beat==TRAIN&&z.line==3)||(z.beat==PINK&&z.line==0)||(z.beat==CALL&&z.line==8))eyes(0,e,z.lineAge,113);
    if((z.beat==CALL&&z.line==15)||(z.beat==MOUSE&&z.line==9))eyes(1,e,z.lineAge,117);
    if(z.beat==TV&&z.line==0){
        box(385,124,510,205,SUN,255);txt(640,261,-95,INK,1,"Zcash");
        txt(640,306,15,INK,1,"COMMERCIAL BREAK");
    }
    if(i==7){
        box(0,0,W,455,INK,73);
        panel(432,91,416,297,ROSE);floating(1,640,239,254,false);
    }
    static const char *labels[]={"KLARA WEISS","LUCA LE CROIS SAN","CREATOR","LUMI","SYSTEM","PARIS    /    NEWS","COMMERCIAL","RATATOUILLE"};
    static const Col colors[]={SUN,CYAN,VIOLET,ROSE,CYAN,WHITE,SUN,ROSE};
    Col color=colors[i];
    bool pic=i<4||i==7,right=i==1||i==3;
    int cy=490+(int)(18*(1-easeOut(z.lineAge*6)));
    int begin=pic&&!right?308:100,end=right?964:1180;
    shade(0,357,W,363,true,0,217,0x020810);
    box(49,cy,1182,169,0x07131f,242);
    box(49,cy,1182,2,color,176);
    box(49,cy+166,1182,1,color,60);
    box(49,cy,4,169,color,255);
    box(1227,cy,4,169,color,255);
    if(pic){
        int center=right?1091:178;
        int dx=15*(1-easeOut(z.lineAge*6));
        for(int j=0;j<169;j++){
            int v=(right?995:72)+(169-j)/4;
            box(v,cy+j,185,1,color,34);
        }
        if(i==7)mascot(1,0,center,cy+48,198);
        else{
            if(i<=1&&fmodf(z.lineAge,3.25f)>3.13f)e=7;
            face(i,e,center+(right?dx:-dx),cy+158,i>=2?222:253);
        }
    }
    int len=width(0,17,labels[i])+44;
    box(begin,cy-19,len,36,color,255);
    txt(begin+20,cy+5,17,INK,0,"%s",labels[i]);
    for(int j=0;j<4;j++){
        int h=(int)(6+12*(.5f+.5f*sinf(j*1.6f+g.time*18)));
        box(begin+len+13+6*j,cy-h/2,3,h,color,227);
    }
    wrap(begin,cy+60,end-begin,25,34,WHITE,c->line,(int)z.letters);
    txt(64,694,15,DIM,0,"%s    /    %s",sets[z.scene].hour,sets[z.scene].name);
    bool done=z.letters>=letters(c->line);
    txt(1188,695,16,done?WHITE:DIM,2,done?"E   /   ENTER     Next":"E   /   ENTER     Show full line");
    diamond(1210,689+2*sinf(g.time*5),6,color,255);
}
static void archiveDraw(void){
    box(0,0,W,H,0x030b15,205);
    const Ticket *a=frames+z.original,*b=z.archive+z.page;
    char memo[64];decodeNote(b->uri,memo);
    txt(62,64,-34,WHITE,0,"117    /    BACKUP ORDER");
    txt(1210,61,17,CYAN,2,"ARCHIVE    /    ZIP-321     +     TESTNET");
    txt(640,122,22,WHITE,1,"Find the sheet with seal 117. Match the full code and both shares to an archived request.");
    for(int i=0;i<2;i++){
        int x=i?650:62;
        panel(x,162,565,421,pen[i]);
        txt(x+27,206,-23,pen[i],0,i?"LUCA    /    REQUEST":"KLARA    /    MANUAL");
        txt(x+530,205,19,WHITE,2,"%d  /  3",(i?z.page:z.paper)+1);
        keycap(x+27,526,80,i?"<   /   >":"A   /   D",pen[i]);
        txt(x+122,546,17,WHITE,0,"Browse");
        keycap(x+291,526,67,act[i],pen[i]);
        txt(x+378,546,17,g.locked[i]?pen[i]:WHITE,0,g.locked[i]?"Undo":"Confirm");
        if(g.locked[i])tick(x+527,540,pen[i]);
    }
    int paper=z.paper;
    box(93,232,502,253,0xf9ebc9,255);
    txt(119,275,19,INK,0,"SAINT-GERMAIN BANK   /   REGISTER");
    txt(119,314,17,0x745534,0,"COPY OF THE ORIGINAL REQUEST");
    txt(119,383,-48,INK,0,"CODE %04d",paper==1?a->code:(a->code+2441+719*paper)%9000+1000);
    int rate=paper==1?a->ratio:paper==0?40:30;
    txt(119,446,-32,INK,0,"%d / %d",rate,100-rate);
    arc(498,394,62,62,1,0x9b361f,211,3);arc(498,394,55,55,1,0x9b361f,211,1);
    txt(498,410,-39,0x9b361f,1,"%d",116+paper);
    drawQr(797,359,b);
    txt(933,264,16,DIM,0,"MEMO.1 FIELD");
    txt(933,311,-33,CYAN,0,"CODE %04d",b->code);
    txt(933,351,-28,WHITE,0,"%d / %d",b->ratio,100-b->ratio);
    wrap(933,393,256,17,24,WHITE,memo+10,90);
    txt(640,651,19,g.error?RED:DIM,1,g.error?"No match. Check the seal, all four digits and both shares.":"Compare with the original frame from the bank. No payment needed.");
}
