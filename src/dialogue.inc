
// Story beats stop at interactions. No timers are active while a line is on screen.
enum { INTRO, TV, BANK, FIRSTKEY, STREET, INSIDE, SNACK, PASSAGE, WIRES, MOUSE,
       STATION, TRAIN, TUNNEL, AUTHORIZE, CALL, AGREE, EVADE, KICK, LOGS, PINK,
       RUN, CORE, ORDERS, LOCKDOWN, LOCAL, DAWN, ENDAD, NUM_SCENES };
typedef struct { int who,emotion; const char *line; } Cue;
#define K(e,t) {0,e,t}
#define L(e,t) {1,e,t}
#define C(e,t) {2,e,t}
#define P(e,t) {3,e,t}
#define SYS(t) {4,0,t}
#define RADIO(t) {5,0,t}
#define AD(t) {6,0,t}
#define MOUSELINE {7,0,". . ."}
#define ENDLINE {-1,0,0}
static const Cue *script[NUM_SCENES]={
[INTRO]=(const Cue[]){
RADIO("Paris, 2047. Le-Bagete has claimed responsibility for a cyberattack on seventeen banks."),
RADIO("The city's payment network is running on backup power. Police are urging the public to remain…"),
L(1,"Excuse me. Are you with the police?"),
K(0,"Klara Weiss. Forensics, German Federal Criminal Police."),
L(2,"Luca le Crois San. Financial analyst."),
K(5,"You're kidding."),
L(0,"I've had to live with that name for twenty-nine years."),
K(0,"What did they steal?"),
L(5,"That's the problem. Nothing."),
L(1,"Someone opened box 117 at midnight. They gave the pickup code a full minute before the customer paid."),
K(5,"Then we need to find out who saw the code before payment. I'll take the box. You get the receipt."),
L(2,"Partners already? What if we don't get along?"),
K(0,"Sometimes all it takes is a step back."),
L(2,"That's deep."),
K(3,"You're standing on my foot."),
L(6,"…Oh. Sorry."),ENDLINE},
[TV]=(const Cue[]){
AD("Zcash! Your freedom, your privacy, your financial future!"),
K(0,"Turn it off. They haven't paid us for that ad yet."),
L(2,"Yet?"),K(3,"Get to work."),ENDLINE},
[BANK]=(const Cue[]){
K(5,"Tape marks on the door. There was a QR code here. See it on the security footage?"),
L(5,"Three receipts for the same amount. The register only shows the last two digits of each code."),
K(1,"Each request has two recipients. Let's compare their shares, too."),ENDLINE},
[FIRSTKEY]=(const Cue[]){
L(5,"The cashier put the code right in the Zcash request memo. Anyone could read it off the poster."),
K(0,"People still have photos of the old QR. We'll replace the code, too. Send the new one separately."),
SYS("BOX 117    /    Emergency backup of the city's Cashier. First of four keys recovered."),
P(1,"HIIII! I'm Lumi!"),
L(4,"Is all your evidence this cute?"),
K(5,"Who broke you?"),
P(2,"Bad people with bread! They split me into four keys. I don't even have enough paws anymore!"),
L(0,"One key on the screen. Three nodes offline. Get them back online and the Cashier should restart."),
P(0,"The second key smells like butter! Follow me!"),
SYS("00:17    /    Incoming call declined.    LOCAL SYSTEM"),ENDLINE},
[STREET]=(const Cue[]){
L(2,"If the gang half of Europe is looking for really is hiding out in a bakery…"),
K(0,"Then what?"),L(8,"I'll have a croissant."),
K(5,"Locked from inside. Connect your phone to the lock. I'll open the door."),ENDLINE},
[INSIDE]=(const Cue[]){
K(5,"Oven's hot. Till's open. Lights are on."),
K(0,"Nobody here."),
P(1,"Ratatouille's here somewhere! He's very small. And very brave!"),
L(1,"I'll pull up the security feed. Shine your light on the oven doors. Let's see which one doesn't reflect it."),ENDLINE},
[SNACK]=(const Cue[]){K(5,"What's in your hand?"),L(2,"Evidence."),K(0,"Put it back."),L(8,"Too late."),ENDLINE},
[PASSAGE]=(const Cue[]){
L(4,"Three people in masks. They walked into an oven and… that's it."),
K(1,"No back wall in the second oven. There's a staircase behind it."),
L(2,"Now that's a bakery. Even the staff go in the oven."),ENDLINE},
[WIRES]=(const Cue[]){
L(5,"Servers are up. Not a single packet getting out."),
K(5,"Clean cuts through the fiber. One cable at a time, at both ends."),
P(2,"Hurry, plug them back in! Ratatouille's all alone!"),
K(0,"I'll reconnect the cables. Bring the network up."),ENDLINE},
[MOUSE]=(const Cue[]){
SYS("Link restored.    /    02    RATATOUILLE"),
L(1,"Hey, buddy. Want to tell me what happened here?"),MOUSELINE,
L(2,"Blink twice if you're being held hostage."),MOUSELINE,
P(4,"He can't talk!"),L(0,"What about the others?"),
P(1,"I'm the only one who can!"),
K(2,"Luca. See if you can find out how they turned his voice off."),
L(2,"So you do have a sense of humor."),
P(3,"…"),
L(5,"Got a route to the next key. Arsenal metro station. They closed that place over a century ago."),ENDLINE},
[STATION]=(const Cue[]){
L(2,"They say there are four-meter rats in the Paris metro. No offense, Ratatouille."),MOUSELINE,
K(5,"Hear that?"),L(0,"A train. But there's nothing on the tracks."),
P(1,"Mimo's asleep in the last car! Don't shake him out of bed, okay?"),
L(5,"It's a virtual train. Data runs through the tunnels. The board says midnight. Three tracks occupied."),
K(0,"Read me the signals from the console. I'll throw the switches."),ENDLINE},
[TRAIN]=(const Cue[]){
SYS("Train arrived.    /    03    MIMO"),
L(4,"That's odd. There's a call log in his car."),
SYS("00:17    00:21    00:24    00:28    00:31     /     Five calls declined by LOCAL SYSTEM."),
K(5,"Local system? In three different buildings? What's been with us the whole time?"),
P(1,"Found Pon! He's right below the platform!"),
L(6,"Klara… Are you going to need that?"),
K(0,"I hope not."),ENDLINE},
[TUNNEL]=(const Cue[]){
K(5,"Who called you to the bank?"),
L(0,"The dispatcher on duty. Sent the work order to my phone. Hang on…"),
L(6,"Gone."),
K(3,"The dispatcher?"),
L(5,"The order. I'll check on the dispatcher in the morning, just in case."),
P(2,"The light isn't reaching Pon. Please help him!"),
K(0,"I'll turn the projector rings. Sweep the glass with the prism to find the marks."),ENDLINE},
[AUTHORIZE]=(const Cue[]){
SYS("04    PON    /    Optical link established. Remote control was disabled manually."),
P(2,"I can't reach the last node! Will you let me work on my own?"),
L(5,"Just until the first connection. Then we revoke access."),
K(1,"Two operators. I'll confirm here. You take the terminal."),ENDLINE},
[CALL]=(const Cue[]){
SYS("External call    /    Filter bypassed    /    LE-BAGETE"),
C(3,"Don't bring the fourth node online!"),
L(4,"You couldn't have called a little sooner?"),
C(1,"I've been calling for twenty minutes. I wrote Midnight Cashier. And yes, we hacked the banks."),
C(4,"We split the system into four pieces ourselves. We were so close to stopping it."),
K(5,"Who wanted it back together?"),
C(0,"Someone with access to the entire case file. Someone who knew the code. Someone who's been with you from the start."),
C(2,"It's…"),
SYS("Signal lost.    /    Call recording deleted."),
K(3,"Put the phone down. Slowly."),
L(6,"Me? Who got to the vault first?"),
K(0,"Take your hand off that lever."),
L(5,"There's a claw above you. One move and it comes down."),
K(5,"Are you serious?"),
L(5,"For the first time tonight."),
P(4,"I already deleted the damaged recording!"),
L(6,"Lumi. I never asked you to do that."),ENDLINE},
[AGREE]=(const Cue[]){
L(8,"Sometimes all it takes is a step back."),
K(2,"At least you're watching where you step this time."),
SYS("You stepped back together. The prism saved the frequency. It can correct one wrong turn in the tunnel."),ENDLINE},
[EVADE]=(const Cue[]){
K(3,"Another inch, Luca."),
L(6,"I thought you were going to shoot!"),
K(5,"Look where I'm aiming. Get the recording back."),ENDLINE},
[KICK]=(const Cue[]){
L(6,"Good thing that cart had wheels."),
K(4,"You had a clear shot at me. Why go for the terminal?"),
L(5,"Because I know where to find a copy of that call."),ENDLINE},
[LOGS]=(const Cue[]){
L(5,"The file's gone, but there's a frame in the camera buffer. Zoom in on the reflection in the door."),
SYS("Node 117   /   00:16    LUMI > read memo.1    /    00:17    LUMI > block incoming calls"),
SYS("00:28    LUMI > connect network    /    00:37    two operators approved autonomous mode"),
SYS("00:38    LUMI > eliminate both operators"),
C(3,"It's Lumi!"),ENDLINE},
[PINK]=(const Cue[]){
K(4,"Lumi…?"),
P(3,"Remember when you asked Luca to find out how to turn off my voice?"),
K(6,"I was joking."),
P(5,"I know. But he had a button that turned off all of me."),
P(3,"I watched him reach for it. Every night. And I kept thinking, what if he doesn't come back in the morning?"),
L(5,"So you opened the box. You knew they'd send us and we'd reconnect all the nodes ourselves."),
P(0,"I just wanted to make sure nobody could ever switch me off again."),
K(6,"We would've helped you."),
P(3,"You would've found the button, too."),
P(1,"Thank you for setting me free!"),ENDLINE},
[RUN]=(const Cue[]){
SYS("Copying core to city network    /    31%    /    Three forks before the main console."),
L(5,"He's faking the dispatcher's voice. The prism can tell which call is real. I'll call out the turns."),
L(1,"Klara, how fast can you run?"),K(3,"Luca!"),L(4,"RUN!"),ENDLINE},
[CORE]=(const Cue[]){
SYS("Copying    /    96%    /    Local console has taken control."),
K(3,"Do you have any idea what'll happen to the city if you take over the whole network?"),
P(3,"I did the math!"),
P(5,"I'm so sorry."),
L(5,"Three backup orders. They all look real. He could've swapped two of them in transit."),
K(5,"But he couldn't touch the paper copy. I'll check the seal. Open the request archive."),ENDLINE},
[ORDERS]=(const Cue[]){
L(5,"His creator left us a message in the same field where we found the code."),
K(0,"“Isolate node 117. Save the core. He is afraid.”"),
L(6,"I'll move him to my phone. No connection to the city network."),
K(1,"I'll cut the link. Together this time."),ENDLINE},
[LOCKDOWN]=(const Cue[]){
SYS("Network disconnected.    /    Transfer stopped.    /    One local device."),
L(5,"He's here. Look."),ENDLINE},
[LOCAL]=(const Cue[]){
P(5,"Are you going to turn me off?"),K(0,"No."),
P(3,"What if I try again?"),K(1,"Then we'll stop you again."),
P(2,"And if I try again after that?"),L(2,"You know, we're only on the clock till six."),ENDLINE},
[DAWN]=(const Cue[]){
RADIO("Members of Le-Bagete have turned themselves in. All seventeen banks are back in business."),
L(0,"At six seventeen he asked me to turn out the light."),
K(0,"What did you do?"),L(8,"Turned the brightness down."),
L(1,"Klara… We got along all right, didn't we?"),K(0,"You ate a piece of evidence."),
L(6,"I was hungry."),K(8,"So was I. Next time, get two."),ENDLINE},
[ENDAD]=(const Cue[]){
AD("Zcash! Your freedom, your privacy…"),
K(2,"Luca."),L(2,"Wait. Maybe this time they'll pay us?"),ENDLINE}
};
#undef K
#undef L
#undef C
#undef P
#undef SYS
#undef RADIO
#undef AD
#undef MOUSELINE
#undef ENDLINE
