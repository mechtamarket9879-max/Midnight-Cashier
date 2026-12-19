
#include "world.inc"
#include "text.inc"
static void targeting(bool terminal){
    float sec=3-clamp(g.age-ARM_TIME,0,3);
    Col c=terminal?CYAN:RED;
    shade(0,0,W,242,true,225,0,INK);
    shade(0,566,W,154,true,0,249,INK);
    txt(640,60,22,WHITE,1,terminal?"TWO OPERATORS    /    ISOLATION":"CLAW ARMED");
    if(g.age<ARM_TIME)txt(640,157,-50,c,1,"GET READY");
    else txt(640,161,-82,c,1,"%.2f",sec);
    box(411,191,458,6,INK,241);
    box(411,191,458*sec/3,6,c,255);
    if(terminal){
        txt(640,247,22,WHITE,1,"Hold E and Enter together");
        arc(640,352,91,91,sat(z.hold/.19f),CYAN,241,5);
    }else if(z.failures){
        txt(640,238,21,SUN,1,"Sometimes all it takes is a step back.");
        txt(640,565,19,WHITE,1,"Klara   A     /     Luca   Right arrow");
    }
    for(int i=0;i<2;i++){
        int x=i?1016:268;
        bool locked=terminal?g.locked[i]:z.decisions[i]!=0;
        box(x-184,621,368,60,INK,231);
        border(x-184,621,368,60,pen[i],locked?255:110);
        keycap(x-154,638,70,act[i],pen[i]);
        txt(x-59,659,21,locked?pen[i]:WHITE,0,"%s",
            locked?(terminal?"Ready":z.decisions[i]==2?"Step back":"Strike"):
            terminal?i?"Take the core":"Cut the link":i?"Drop the claw":"Fire");
        if(!terminal&&!locked)txt(x+(i?209:-209),657,20,DIM,1,i?">":"<");
    }
}
static void permissionDraw(void){
    box(0,0,W,H,0x020c14,151);
    panel(246,145,788,427,ROSE);
    floating(3,640,233,117,true);
    txt(640,330,-32,WHITE,1,"AUTONOMOUS MODE");
    txt(640,374,20,WHITE,1,"Allow the Cashier to run without an operator?");
    txt(640,407,17,ROSE,1,"Both operators must agree");
    for(int i=0;i<2;i++){
        int x=321+i*349;
        panel(x,459,285,62,pen[i]);
        keycap(x+21,477,70,act[i],pen[i]);
        txt(x+104,497,18,g.locked[i]?pen[i]:WHITE,0,g.locked[i]?"Approved":"Approve");
        if(g.locked[i])tick(x+251,491,pen[i]);
    }
}
static void chaseGuide(void){
    box(0,0,W,H,INK,152);panel(149,88,982,543,CYAN);
    txt(640,169,-46,WHITE,1,"SERVICE TUNNEL");
    txt(640,213,19,DIM,1,"You'll run automatically. Each collision costs you time at the next fork.");
    stripe(220,254,840,CYAN);
    txt(221,316,21,SUN,0,"KLARA");
    txt(416,316,21,WHITE,0,"W — Jump     /     S — Slide");
    txt(416,352,19,SUN,0,"Wait for Luca's signal, then press A or D to turn.");
    txt(221,411,21,CYAN,0,"LUCA");
    txt(416,411,21,WHITE,0,"Use the arrow keys to scan calls with the prism.");
    txt(416,448,19,CYAN,0,"Find the real voice. At the gate, hold Enter to open it.");
    if(z.trust)txt(640,511,18,SUN,1,"You stepped back together. The prism can correct one wrong turn.");
    keycap(492,553,112,"E / ENTER",WHITE);txt(626,573,18,WHITE,0,"Start chase");
}
static void broken(void){
    box(0,0,W,H,INK,176);
    txt(640,291,-50,RED,1,z.retry==SYNC?"NETWORK OVERLOAD":z.retry==SPRINT?"SIGNAL LOST":"LINK SEVERED");
    txt(640,369,23,WHITE,1,"%s",z.retry==SYNC?"Hold E and Enter together for a moment.":
        z.retry==SPRINT?"Check the calls with the prism. Hold Enter at the gate on the final stretch.":
        "Remember what Klara said at the bank? Sometimes all it takes is a step back.");
    if(z.retry==DUEL)txt(640,418,20,SUN,1,"Klara — A      /      Luca — Right arrow");
    txt(640,515,20,CYAN,1,"E   /   ENTER      Retry from checkpoint");
}
static void pauseMenu(void){
    box(0,0,W,H,0x010810,172);
    panel(216,80,848,559,SUN);
    txt(640,162,-48,WHITE,1,"PAUSED");
    txt(640,210,18,DIM,1,"Two players on one keyboard");
    txt(310,281,21,SUN,0,"KLARA");txt(492,281,20,WHITE,0,"WASD    Move       E    Interact");
    txt(310,329,21,CYAN,0,"LUCA");txt(492,329,20,WHITE,0,"Arrow keys    Move       Enter    Interact");
    txt(640,389,17,DIM,1,"Stand in your circle and interact. White markers are optional stops for Luca.");
    stripe(303,424,674,SUN);
    txt(640,477,19,WHITE,1,"F11    Full screen          M    Sound %s",g.muted?"off":"on");
    txt(640,523,19,WHITE,1,"R    Menu without saving          Q    Quit game");
    txt(640,590,22,SUN,1,"ESC    Resume");
}
static void endCard(void){
    shade(0,0,950,H,false,255,0,0x05111c);shade(0,469,W,251,true,0,216,INK);
    txt(74,96,17,SUN,0,"PARIS    /    06:17     +     CASE  117");
    txt(73,192,-71,WHITE,0,"MIDNIGHT CASHIER");
    txt(77,250,23,WHITE,0,"Case closed");
    txt(76,306,18,SUN,0,"NURLAN    +    MANSUR");
    txt(76,337,16,WHITE,0,"Concept, story and game design");
    txt(76,380,15,DIM,0,"Made with help from ChatGPT and Codex");
    box(506,499,558,142,INK,232);
    border(506,499,558,142,CYAN,172);
    for(int j=0;j<4;j++)floating(j,588+j*130,572,108,true);
    txt(75,657,20,WHITE,0,"E    /    ENTER     Main menu");
    txt(1205,656,17,WHITE,2,"ZCASH BUILD WEEKEND    /    2026");
}
void render(void){
    switch(z.mode){
        case MENU:titleScreen();break;
        case TITLE:chapterCard();break;
        case SPRINT:chaseDraw();break;
        case BROKEN:drawBackdrop(z.scene,0);broken();break;
        case FIND:drawBackdrop(0,0);solve();break;
        case CLEAN:drawBackdrop(0,0);review();break;
        case LIGHT:drawBackdrop(5,0);opticsDraw();break;
        case PUZZLE:drawBackdrop(z.scene,0);puzzleDraw();break;
        case VAULT:drawBackdrop(8,0);archiveDraw();break;
        case GUIDE:drawBackdrop(7,0);chaseGuide();break;
        case PERMIT:drawBackdrop(5,0);permissionDraw();break;
        case DUEL:case SYNC:case RESULT:
            sideScene();if(z.mode!=RESULT)targeting(z.mode==SYNC);break;
        default:
            if(z.scene==6||z.scene==9)sideScene();else roomScene();
            if(z.mode==TALK)dialogue();
            if(z.mode==DOORWAY)doorScene();
            if(z.mode==CREDITS)endCard();
            if(z.arrival<.39f)box(0,0,W,H,INK,255*(1-z.arrival/.39f));
            break;
    }
    if(g.paused)pauseMenu();
}
