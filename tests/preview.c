
#define MC_TEST 1
#include "../src/game.c"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"
static u8 img[H][W][3];
static void snap(const char *name){
    char path[255];snprintf(path,sizeof path,"build/%s.png",name);
    render();
    for(int y=0;y<H;y++) for(int x=0;x<W;x++){
        Col c=pixels[x+W*y];
        img[y][x][0]=c>>16;img[y][x][1]=c>>8;img[y][x][2]=c;
    }
    stbi_write_png(path,W,H,3,img,W*3);
}
static void lineTest(int id,int n,const char *name){
    say(id);z.line=n;z.letters=150;z.lineAge=1.1f;g.age=5;z.arrival=5;snap(name);
}
int main(void){
    init(742);
    g.age=g.time=1.4f;snap("menu");
    start(1,22871);
    g.time=1.34f;g.age=1;snap("chapter");
    lineTest(INTRO,3,"intro");lineTest(INTRO,9,"luca");
    mode(WALK);snap("bank");
    mode(FIND);g.index[0]=z.original;snap("find");
    mode(CLEAN);redactRequest(frames+z.original,&revised);snap("raw");g.redact=true;snap("clean");
    z.keys=1;lineTest(FIRSTKEY,3,"pink");
    title(2);mode(WALK);z.arrival=2;snap("street");
    mode(DOORWAY);g.age=2.84f;snap("door");
    enter(2);mode(WALK);z.arrival=2;snap("bakery");
    mode(PUZZLE);puzzleInit(2,z.seed);snap("oven");
    pz.archive=true;pz.right=5;snap("cam");
    enter(3);z.keys=2;lineTest(MOUSE,5,"mouse");
    title(3);mode(PUZZLE);puzzleInit(3,z.seed);snap("rails");
    title(4);mode(LIGHT);opticsInit(z.seed);snap("optics");
    z.keys=4;lineTest(CALL,2,"call");lineTest(CALL,15,"eyes");
    countdown(false);g.age=2.14f;snap("duel");lineTest(PINK,3,"why");
    title(5);mode(GUIDE);snap("guide");chaseStart();
    for(int i=0;i<300;i++){step(chaseBot(),1.f/30);if(i==47)snap("chase");if(pursuit.mode==CALLS){snap("turn");break;}}
    enter(8);openArchive();z.page=z.matchId;z.paper=1;snap("archive");
    countdown(true);g.age=2.11f;snap("sync");lineTest(LOCAL,0,"local");
    enter(10);lineTest(DAWN,7,"ending");mode(CREDITS);snap("credits");
    g.paused=true;snap("pause");
    return 0;
}
