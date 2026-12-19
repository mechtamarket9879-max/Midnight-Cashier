// Reproduce the word wrapping in text.inc with the actual game font.
#include "../src/game.c"
#include <assert.h>
int main(void) {
    init(117);
    int count=0,maxLines=0;
    for(int scene=0;scene<NUM_SCENES;scene++){
        for(const Cue *q=script[scene];q->line;q++) {
            int w=q->who<2?872:(q->who<4||q->who==7?856:1080);
            int rows=0;
            const char *s=q->line;
            while(*s){
                int px=0;
                const char *sp=NULL;
                while(*s){
                    if(*s==' ')sp=s;
                    int r=rune(&s);
                    assert(stbtt_FindGlyphIndex(type,r)!=0);
                    px+=glyph(0,25,r)->advance;
                    if(px>w && sp){s=sp+1;break;}
                }
                rows++;
            }
            if(rows>3)fprintf(stderr,"Too long: %s\n",q->line);
            assert(rows<=3);
            if(rows>maxLines)maxLines=rows;
            count++;
        }
    }
    printf("%d dialogue cues in %d sequences. At most %d rows, all glyphs found.\n",count,NUM_SCENES,maxLines);
    for(int i=0;i<11;i++){
        int chapter=i==0?1:i<4?2:i==4?3:i<7?4:5;
        char b[128];snprintf(b,sizeof b,"%s   /   %s",numerals[chapter],sets[i].name);
        assert(width(0,19,b)+width(0,16,sets[i].hour)<287);
    }
    for(int i=1;i<=5;i++)assert(width(0,21,chapters[i])+width(0,21,numerals[i])+25<302);
    return 0;
}
