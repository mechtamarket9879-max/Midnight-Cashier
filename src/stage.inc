
// Coordinates in stage data use the original 640 x 360 pixel art grid.
typedef struct { int x,y; const char *label; } Landmark;
typedef struct {
    const char *name,*hour;
    int floor[4], spawn[4], screen[4];
    Landmark spot[2];
} Location;
static const Location sets[]={
    {"Bank vault", "00:17",{32,181,606,327},{239,238,395,238},{477,52,598,104},
     {{98,187,"Box 117"},{574,187,"Receipt"}}},
    {"Rue de Rivoli","00:24",{18,263,620,332},{165,285,94,285},{0},
     {{260,268,"Door"},{307,268,"Lock"}}},
    {"Le-Bagete Bakery","00:25",{66,201,548,329},{485,286,398,279},{55,31,168,79},
     {{328,207,"Ovens"},{139,207,"Cameras"}}},
    {"Behind oven two","00:28",{64,172,535,330},{159,272,221,278},{270,47,387,86},
     {{240,181,"Cables"},{337,181,"Network"}}},
    {"Arsenal station","00:31",{31,175,607,304},{90,235,159,242},{237,43,404,65},
     {{164,182,"Switches"},{492,182,"Console"}}},
    {"Underground hub","00:36",{41,195,605,330},{242,281,350,277},{246,74,398,133},
     {{113,203,"Projector"},{463,203,"Prism"}}},
    {"Line of fire","00:38",{0},{136,299,508,299},{246,133,400,218}},
    {"Tunnel","00:40",{0},{115,302,191,302},{240,143,315,182}},
    {"Control room","00:42",{34,192,604,327},{270,271,380,273},{196,60,447,113},
     {{67,201,"Manual"},{565,201,"Archive"}}},
    {"Two keys","00:43",{0},{136,300,508,300},{246,135,400,217}},
    {"Rue de Rivoli","06:17",{0},{58,270,94,270},{0}}
};
static const char *chapters[]={"","Pickup Code","Freshly Baked","Train Zero","A Step Back","Till Six"};
static const char *numerals[]={"","I","II","III","IV","V"};
static const char *act[]={"E","ENTER"};
#define ROSE 0xff91b6
#define VIOLET 0xc7a3fa
static Image heads[4],friends,door,meeting,cast;
static Col scenery[11][W*H];

static Image resource(int i){return load(assets[i][0],assets[i][1]);}
static void readStage(void){
    stbtt_InitFont(&type[0],assets[19][0],0);
    stbtt_InitFont(&type[1],assets[20][0],0);
    for(int b=0;b<11;b++){
        Image im=resource(b);
        if(im.w!=640||im.h!=360)abort();
        for(int y=0;y<H;y++)for(int x=0;x<W;x++)
            scenery[b][y*W+x]=rgb(im.data+4*((y>>1)*640+(x>>1)));
        stbi_image_free(im.data);
    }
    for(int j=0;j<4;j++)heads[j]=resource(j+11);
    friends=resource(15);door=resource(16);meeting=resource(17);cast=resource(18);
}
static void drawBackdrop(int id,int shift){
    shift=((shift%W)+W)%W;
    if(!shift){memcpy(pixels,scenery[id],sizeof pixels);return;}
    for(int j=0;j<H;j++){
        Col *r=scenery[id]+j*W;
        memcpy(pixels+j*W,r+shift,(W-shift)*4);
        memcpy(pixels+j*W+(W-shift),r,shift*4);
    }
}
static void sprite(Image im,int sx,int sy,int sw,int sh,int x,int y,int w,int h,bool flip,bool rough){
    if(w<=0||h<=0||x+w<=0||y+h<=0||x>=W||y>=H)return;
    int dx=sw*256/w,dy=sh*256/h;
    for(int j=y<0?-y:0;j<h&&y+j<H;j++){
        int yf=j*dy,py=yf>>8;
        if(py>=sh-1&&!rough)py=sh-2;
        u8 *row=im.data+4*((sy+py)*im.w+sx);
        for(int i=x<0?-x:0;i<w&&x+i<W;i++){
            int xf=(flip?w-1-i:i)*dx,px=xf>>8;
            if(px>=sw-1&&!rough)px=sw-2;
            u8 *q=row+px*4;
            int a=rough?q[3]:alpha(q,im.w*4,xf&255,yf&255);
            if(a)dot(x+i,y+j,rough?rgb(q):interp(q,im.w*4,xf&255,yf&255),a);
        }
    }
}
static void drawHero(int i,int x,int y,int dir,int action,float phase,int height){
    int r=(i*3+(dir==3?1:dir))*10+action;
    int f=(int)floorf(phase*8)&7, side=height*96/76;
    sprite(cast,f*96,r*96,96,96,x-side/2,y-side*94/96,side,side,dir==3,true);
}
static void face(int who,int expression,int centerX,int bottomY,int size){
    sprite(heads[who],(expression%3)*384,(expression/3)*384,384,384,centerX-size/2,bottomY-size,size,size,false,false);
}
static void mascot(int which,int pose,int cx,int cy,int size){
    sprite(friends,pose*320,which*320,320,320,cx-size/2,cy-size/2,size,size,false,false);
}
static float sat(float a){return clamp(a,0,1);}
static float easeOut(float a){a=1-sat(a);return 1-a*a*a;}
static void drizzle(void){
    for(int i=0;i<206;i++){
        int q=(int)(g.time*(440+(i%13)*29)),x=(i*491+1380-q/5%1380)%1380,y=(i*177+q)%829;
        line(x,y,x-3,y+15,0xabdafb,45+i%5*10);
        if(y>530&&y<668&&i%4==1)ellipse(x,y,(y%7)+1,1,0x96c7e3,55);
    }
}
static void hud(void){
    box(0,0,W,72,INK,228);
    box(0,71,W,1,CYAN,75);
    txt(58,46,-24,WHITE,0,"117   /   EVIDENCE");
    txt(1220,45,17,CYAN,2,"ZCASH    /    TESTNET     +     OFFLINE");
}
