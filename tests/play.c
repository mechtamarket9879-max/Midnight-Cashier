// Headless integration suite. Start once, then drive every chapter and retry
// through the same input and time-step entry point used by the Windows game.
#ifdef NDEBUG
#undef NDEBUG
#endif
#define MC_TEST 1
#include "../src/game.c"
#include <assert.h>

enum { NONE = -1, RUNS = 36 };
static int runId, ticks, defeats, rescued;
static bool beats[NUM_SCENES];

static void frame(Input keys) {
    step(keys, 1.f / 30);
    ++ticks;
    if (z.mode == TALK) {
        assert(z.beat >= 0 && z.beat < NUM_SCENES);
        assert(cue()->line && cue()->who >= 0 && cue()->who <= 7);
        beats[z.beat] = true;
    }
}
static void idle(int n) {
    while (n-- > 0) frame((Input){0});
}
static Input buttons(int a, int b) {
    Input k = {0};
    if (a != NONE) k.key[0][a] = true;
    if (b != NONE) k.key[1][b] = true;
    return k;
}
static void tap(int a, int b) {
    frame(buttons(a,b));
    idle(1);
}
static void expect(enum Mode wanted) {
    if (z.mode != wanted) {
        fprintf(stderr, "Run %d, tick %d, chapter %d, scene %d, got %d, expected %d\n",
                runId, ticks, z.chapter, z.scene, z.mode, wanted);
        assert(z.mode == wanted);
    }
}
static void freezeCheck(void) {
    enum Mode before = z.mode;
    float age = g.age, t = g.time;
    frame((Input){.esc=true});
    assert(g.paused);
    idle(155);
    assert(age == g.age && t == g.time);
    expect(before);
    frame((Input){.esc=true});
    assert(!g.paused && age == g.age && t == g.time);
    idle(1);
}
static void approach(bool extras) {
    int scene = z.scene;
    int bonus = bonusId();
    for (int j=0; j<220 && z.mode==WALK; ++j) {
        Input k = {0};
        for (int p=0; p<2; ++p) {
            if (z.engaged[p]) continue;
            bool side = p==1 && extras && bonus>=0 && !z.extra[bonus];
            Landmark goal = side ? bonusPoint[bonus] : sets[scene].spot[p];
            float dx = 2*goal.x - g.p[p].x, dy = 2*goal.y - g.p[p].y;
            if (fabsf(dx)>13) k.key[p][dx>0?NAV_R:NAV_L]=true;
            if (fabsf(dy)>13) k.key[p][dy>0?NAV_D:NAV_U]=true;
            if (fabsf(dx)<=13 && fabsf(dy)<=13 && !g.prev.key[p][ACT]) k.key[p][ACT]=true;
        }
        frame(k);
    }
    assert(z.mode != WALK);
    if (extras && bonus>=0) assert(z.extra[bonus]);
}

static void bankTest(void) {
    int a = -1, b = -1, pairs = 0;
    for (int i=0; i<3; i++) {
        Ticket *t = &frames[i];
        assert(t->ratio>=60 && t->ratio<=80 && t->ratio%10==0);
        assert(t->code==readMemo(t->uri) && t->code>=1000 && t->code<=9999);
        assert(qrcodegen_getSize(t->qr)>0);
        for (int j=0; j<3; j++) {
            bool fits = t->code%100==receipts[j].code && t->ratio==receipts[j].ratio;
            assert(fits==match(t,receipts+j));
            if (fits) { ++pairs; a=i; b=j; }
        }
    }
    assert(pairs==1 && a==z.original && a+b>0);
    idle(9);
    tap(ACT,ACT);
    expect(FIND);
    assert(g.error>0 && g.tries==1 && !g.locked[0] && !g.locked[1]);
    for(int j=0; j<a; ++j) tap(NAV_R,NONE);
    for(int j=0; j<b; ++j) tap(NONE,NAV_R);
    tap(ACT,NONE);
    assert(g.locked[0] && !g.locked[1]);
    tap(NONE,ACT);
    expect(CLEAN);
    Ticket *original=frames+a;
    const char *memo=strstr(original->uri,"&memo.1=");
    assert(memo && strlen(revised.uri)==(size_t)(memo-original->uri));
    assert(memcmp(original->uri,revised.uri,strlen(revised.uri))==0);
    assert(!strstr(revised.uri,"memo") && readMemo(revised.uri)==-1);
    assert(revisedOK(original,&revised) && !revisedOK(original,original));
    Ticket changed=revised;
    *strstr(changed.uri,"tmE")='x';
    assert(!revisedOK(original,&changed));
    changed=revised;
    strstr(changed.uri,"&amount=")[11]='0';
    assert(!revisedOK(original,&changed));
    idle(8);
    tap(NONE,ACT);
    expect(CLEAN);
    assert(g.error>0 && !g.redact);
    tap(ACT,NONE);
    assert(g.redact && g.error==0);
    tap(ACT,NONE);
    assert(!g.redact);
    tap(ACT,NONE);
    tap(NONE,ACT);
    expect(TALK);
    assert(z.beat==FIRSTKEY && z.keys==1 && frames[a].code==readMemo(frames[a].uri));
}
static void archiveTest(void) {
    int answer=-1, count=0;
    const Ticket *base=frames+z.original;
    for (int i=0; i<3; ++i) {
        const Ticket *page=z.archive+i;
        assert(readMemo(page->uri)==page->code && qrcodegen_getSize(page->qr)>0);
        if (page->code==base->code && page->ratio==base->ratio) {
            ++count;
            answer=i;
        }
    }
    assert(count==1 && answer==z.matchId && answer!=z.page);
    tap(NAV_R,NONE);
    tap(ACT,ACT); // Correct paper, wrong memo.
    expect(VAULT);
    assert(g.error>0 && !g.locked[0] && !g.locked[1]);
    for (int i=0;i<3 && z.page!=answer;++i) tap(NONE,NAV_R);
    tap(NAV_L,NONE);
    tap(ACT,ACT); // Correct memo, wrong paper.
    expect(VAULT);
    assert(g.error>0 && z.paper==0 && z.page==answer);
    tap(NAV_R,NONE);
    tap(NONE,ACT);
    assert(g.locked[1] && !g.locked[0]);
    tap(ACT,NONE);
    expect(TALK);
    assert(z.beat==ORDERS);
}
static void retryTest(enum Mode reason) {
    expect(BROKEN);
    ++defeats;
    assert(z.retry==reason && z.failures==defeats);
    tap(NONE,ACT); // Guard period prevents an accidental immediate retry.
    expect(BROKEN);
    idle(14);
    tap(NONE,ACT);
    expect(reason);
    if (reason==SPRINT) assert(pursuit.leg==0 && pursuit.save==z.trust);
    else assert(!z.decisions[0] && !z.decisions[1] && z.hold==0);
}
static void puzzleTest(void) {
    if (runId%4==0) {
        // Reject a premature pair in the bakery, or a wrong route in the metro.
        if (z.chapter==2) {
            tap(ACT,ACT);
            assert(pz.warning>0 && !pz.archive && !pz.ready[0] && !pz.ready[1]);
        } else {
            for (int i=0;i<20 && pz.seen!=7;i++) {
                frame(puzzleBot());
                idle(1);
            }
            assert(pz.seen==7 && pz.selected!=pz.route);
            tap(NONE,ACT);
            assert(pz.moving);
            for(int i=0;i<120 && pz.moving;i++) idle(1);
            assert(!pz.moving && pz.warning>0);
        }
        expect(PUZZLE);
    }
    for (int i=0;i<120 && z.mode==PUZZLE;i++) {
        frame(puzzleBot());
        idle(1);
    }
    expect(TALK);
    assert(z.beat==(z.chapter==2?PASSAGE:TRAIN));
}
static void duelTest(int branch) {
    freezeCheck();
    tap(ACT,ACT); // The countdown hasn't started yet.
    assert(z.decisions[0]==0 && z.decisions[1]==0);
    if (runId%4==0) {
        idle(45);
        tap(ACT,ACT);
        retryTest(DUEL);
        idle(136); // Both players time out.
        retryTest(DUEL);
        idle(45);
        tap(ACT,NONE);
        idle(90); // A strike and a timeout still lose.
        retryTest(DUEL);
    }
    idle(45);
    expect(DUEL);
    if (branch==0) tap(NAV_L,NAV_R);
    else if (branch==1) tap(NAV_L,ACT);
    else tap(ACT,NAV_R);
    expect(RESULT);
    assert(z.trust==(branch==0));
    assert(z.decisions[0]==(branch==2?1:2) && z.decisions[1]==(branch==1?1:2));
    idle(54);
    expect(TALK);
    assert(z.beat==(branch==0 ? AGREE : branch==1 ? EVADE : KICK));
}
static void sprintTest(bool trouble) {
    bool badTurn=false, saved=false, wallFailed=false, forkFailed=false;
    assert(pursuit.bonus==z.trust);
    for (int i=0;i<5400 && z.mode==SPRINT;++i) {
        Input k=chaseBot();
        bool intentional=false;
        if (trouble && pursuit.mode==CALLS) {
            if (!badTurn && pursuit.scan[pursuit.authentic]>=1) {
                // Reverse the answer once to test both the trust save and sudden defeat.
                k=buttons(pursuit.way?NAV_L:NAV_R,NONE);
                intentional=badTurn=true;
            } else if (badTurn && !forkFailed) k=(Input){0};
        }
        if (trouble && pursuit.mode==WALL && !wallFailed) k=(Input){0};
        int stage=pursuit.mode;
        frame(k);
        if (intentional && z.trust) {
            expect(SPRINT);
            assert(pursuit.mode==TURN && !pursuit.save && pursuit.toast==2);
            saved=true;
            ++rescued;
        }
        if (z.mode==BROKEN) {
            assert(trouble);
            if (intentional) assert(!z.trust);
            else if (stage==CALLS) { assert(!forkFailed); forkFailed=true; }
            else { assert(stage==WALL && !wallFailed); wallFailed=true; }
            retryTest(SPRINT);
        }
    }
    assert(!trouble || (badTurn && saved==z.trust && forkFailed && wallFailed));
    expect(TALK);
    assert(z.beat==CORE && z.scene==8 && pursuit.leg==3);
}
static void syncTest(void) {
    if (runId%3==0) {
        idle(45);
        for (int i=0;i<92;i++) frame(buttons(ACT,NONE));
        retryTest(SYNC);
    }
    idle(45);
    for (int i=0;i<3;i++) frame(buttons(ACT,ACT));
    assert(z.hold>0);
    idle(1);
    assert(z.hold==0);
    for (int i=0;i<10 && z.mode==SYNC;i++) frame(buttons(ACT,ACT));
    expect(TALK);
    assert(z.beat==LOCKDOWN);
    idle(1);
}

static void campaign(void) {
    expect(MENU);
    bool extras=(runId%2==0);
    int titles=0, puzzles=0;
    ticks=defeats=0;
    tap(NONE,ACT);
    expect(TITLE);
    assert(z.chapter==1 && !z.keys && !z.failures && !z.extra[0] && !z.extra[1]);
    while (z.mode!=CREDITS) {
        if (ticks>14000) {
            fprintf(stderr,"Stuck in run %d, mode %d, chapter %d\n",runId,z.mode,z.chapter);
            assert(ticks<=14000);
        }
        switch (z.mode) {
            case TITLE:
                ++titles;
                assert(titles==z.chapter && z.keys==z.chapter-1);
                idle(8);
                tap(NONE,ACT);
                expect(TALK);
                break;
            case TALK:
                idle(3);
                tap(NONE,ACT);
                break;
            case WALK:
                approach(extras);
                break;
            case FIND:
                bankTest();
                break;
            case DOORWAY:
                idle(120);
                assert(z.scene==2);
                expect(TALK);
                break;
            case PUZZLE:
                ++puzzles;
                assert(z.chapter==puzzles+1);
                puzzleTest();
                break;
            case LIGHT:
                for (int i=0;i<720 && z.mode==LIGHT;i++) frame(opticsBot());
                expect(TALK);
                assert(z.keys==4 && z.beat==AUTHORIZE);
                break;
            case PERMIT:
                tap(ACT,NONE);
                expect(PERMIT);
                tap(NONE,ACT);
                expect(TALK);
                assert(z.beat==CALL);
                break;
            case DUEL:
                duelTest(runId%3);
                break;
            case GUIDE:
                idle(7);
                tap(NONE,ACT);
                expect(SPRINT);
                break;
            case SPRINT:
                sprintTest(runId%4==0);
                break;
            case VAULT:
                archiveTest();
                break;
            case SYNC:
                syncTest();
                break;
            default:
                fprintf(stderr,"Unexpected mode %d in chapter %d\n",z.mode,z.chapter);
                assert(0);
        }
    }
    assert(titles==5 && puzzles==2 && z.keys==4 && z.scene==10);
    assert(z.extra[0]==extras && z.extra[1]==extras && z.failures==defeats);
    idle(21);
    tap(NONE,ACT);
    expect(MENU);
    assert(z.option==1);
}
static void menuTest(void) {
    expect(MENU);
    frame((Input){.mute=true});
    assert(g.muted);
    idle(1);
    frame((Input){.mute=true});
    assert(!g.muted);
    tap(NONE,NAV_U);
    assert(z.option==5);
    tap(ACT,NONE);
    expect(TITLE);
    assert(z.chapter==5 && z.keys==4);
    frame((Input){.help=true});
    assert(g.paused);
    frame((Input){.reset=true});
    expect(MENU);
    assert(!g.paused && z.option==5);
    tap(NAV_R,NONE);
    assert(z.option==1);
}
int main(void) {
    init(117);
    menuTest();
    for (runId=0;runId<RUNS;runId++) campaign();
    for (int i=0;i<NUM_SCENES;i++) assert(beats[i]);
    assert(rescued>0);
    fprintf(stderr,"%d full campaigns, %d story beats, QR matching, duel branches, trust, timeouts, retries and pause passed.\n",
            RUNS,NUM_SCENES);
    return 0;
}
