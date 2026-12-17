/* Ghost Exposure - a six-frame roll of spirit photographs */
#include <gb/gb.h>
#include <gb/cgb.h>
#include <stdint.h>

typedef uint8_t u8;

#define INK RGB(2,2,5)
#define PAPER RGB(31,30,25)
enum { IVORY, AQUA, ROSE, AMBER, DUSK, MINT, RED, SKY };
static const palette_color_t inks[] = {
 INK,RGB(7,6,12),RGB(16,15,21),PAPER,
 INK,RGB(4,10,14),RGB(6,23,24),RGB(17,31,30),
 INK,RGB(13,6,13),RGB(27,12,16),RGB(31,22,22),
 INK,RGB(14,8,8),RGB(31,15,8),RGB(31,25,11),
 INK,RGB(5,4,10),RGB(10,8,16),RGB(19,15,23),
 INK,RGB(3,12,11),RGB(6,25,16),RGB(20,31,18),
 INK,RGB(12,4,9),RGB(31,7,9),RGB(31,15,14),
 INK,RGB(7,5,12),RGB(12,9,16),RGB(19,17,26)
};
static const palette_color_t spirits[] = {
 0,INK,RGB(5,22,24),RGB(20,31,29),
 0,INK,RGB(31,12,14),RGB(31,24,21),
 0,INK,RGB(6,25,16),RGB(25,31,18),
 0,INK,RGB(31,15,8),RGB(31,27,12)
};
static const u8 letters[][7]={
 {14,17,19,21,25,17,14},{4,12,4,4,4,4,14},{14,17,1,6,8,16,31},
 {30,1,1,14,1,1,30},{2,6,10,18,31,2,2},{31,16,30,1,1,17,14},
 {7,8,16,30,17,17,14},{31,1,2,4,8,8,8},{14,17,17,14,17,17,14},
 {14,17,17,15,1,2,28},{0},{0},{0},{0},{0},{0},{0},
 {14,17,17,31,17,17,17},{30,17,17,30,17,17,30},
 {15,16,16,16,16,16,15},{30,17,17,17,17,17,30},
 {31,16,16,30,16,16,31},{31,16,16,30,16,16,16},
 {15,16,16,23,17,17,15},{17,17,17,31,17,17,17},
 {14,4,4,4,4,4,14},{7,2,2,2,2,18,12},
 {17,18,20,24,20,18,17},{16,16,16,16,16,16,31},
 {17,27,21,21,17,17,17},{17,25,25,21,19,19,17},
 {14,17,17,17,17,17,14},{30,17,17,30,16,16,16},
 {14,17,17,17,21,18,13},{30,17,17,30,20,18,17},
 {15,16,16,14,1,1,30},{31,4,4,4,4,4,4},
 {17,17,17,17,17,17,14},{17,17,17,17,17,10,4},
 {17,17,17,21,21,27,17},{17,17,10,4,10,17,17},
 {17,17,10,4,4,4,4},{31,1,2,4,8,16,31}
};
static const char * const faces[]={
 "........................",
 ".........kkkkkk.........",
 ".......kksssssskk.......",
 ".....kksswwwwwwsskk.....",
 "....kswwwwwwwwwwwwsk....",
 "...kswwwwwwwwwwwwwwsk...",
 "...kswwwwwwwwwwwwwwsk...",
 "..kswwwwwwwwwwwwwwwwsk..",
 "..kswwwwkkwwwwwwkkwwsk..",
 "..kswwwwkkwwwwwwkkwwsk..",
 "..kswwwwkkwwwwwwkkwwsk..",
 "..kswwwswwwkwwkwwwswsk..",
 ".kswwwsswwwwkkwwwwsswsk.",
 "kswwswwwwwwwwwwwwwwswwsk",
 "kswkswwwwwwwwwwwwwwskwsk",
 ".kkkswwwwwwwwwwwwwwskkk.",
 "...kswwwwwwwwwwwwwssk...",
 "...kswwwwwwwwwwwwsssk...",
 "..kswwwwwwwwwwwwsssk....",
 "..ksswwsskwwwwsksssk....",
 ".ksssskkskkssskkkssk....",
 ".kkkkk..k..kkk...kk.....",
 "........................",
 "........................",
 "........................",
 "....kk............kk....",
 "...kwwkk........kkwwk...",
 "...kswwwkkkkkkkkwwwsk...",
 "...kswwwwwwwwwwwwwwsk...",
 "...kswwwwwwwwwwwwwwsk...",
 "...kswwwwwwwwwwwwwwsk...",
 "..kswwwwwwwwwwwwwwwwsk..",
 "..kswwkkwwwwwwkkwwwwsk..",
 "..kswwkkwwwwwwkkwwwwsk..",
 "..kswwkkwwwwwwkkwwwwsk..",
 "..kswswwwwkkwwwwswwwsk..",
 ".kswsswwwkkkkwwwsswwwsk.",
 "kswwwwwwwwwwwwwwwwwwwwsk",
 "kswkswwwwwwwwwwwwwwskwsk",
 ".kkkswwwwwwwwwwwwwwskkk.",
 "...kswwwwwwwwwwwwwwsk...",
 "...ksswwwwwwwwwwwwwsk...",
 "....ksswwwwwwwwwwwwwsk..",
 "....kssskwwwwkswwwwssk..",
 "....ksskkkssskksswssssk.",
 ".....kk...kkk..kkkkkkk..",
 "........................",
 "........................"
};
enum { BLANK=0, FILM=44, STAR, DOT, RULE, POST, CORNER, BAR, EMPTY, BUTTON,
       DASH, FOCUS, SLASH, POINT, SHINE, LENS, BRICK, SHADOW=64, BIG=84 };
static const u8 tools[][8]={
 {255,255,195,129,129,195,255,255},
 {0,8,8,62,8,8,0,0},{0,0,0,0,12,0,0,0},
 {0,0,255,0,255,255,0,0},{0x34,0x34,0x34,0x34,0x34,0x34,0x34,0x34},
 {0,0,15,16,39,36,44,44},{0,126,126,126,126,126,126,0},
 {0,0,0,0,126,0,0,0},{0,0,0,0,0,0,0,0},
 {0,0,0,0,24,0,0,0},{0,0,0,255,255,0,0,0},
 {1,2,4,8,16,32,64,0},{0,0,0,0,0,24,24,0},
 {24,24,60,255,255,60,24,24},{60,66,153,165,165,153,66,60},
 {0,0,0,36,126,126,126,0}
};
static u8 tile[16];
static void mono(u8 t,const u8 *bits,u8 c){
 u8 i;
 for(i=0;i<8;i++){
  tile[i*2]=(c&1)?bits[i]:0;
  tile[i*2+1]=(c&2)?bits[i]:0;
 }
 set_bkg_data(t,1,tile);
}
static const char logo[]="GHOSTEXPUR";
static void graphics(void){
 u8 a,b,i,j,k,x,y,m,mask;
 u8 bits[8]={0};
 mono(0,bits,0);
 for(i=0;i<43;i++){
  for(y=0;y<7;y++)bits[y]=letters[i][y]<<2;
  mono(i+1,bits,3);
 }
 for(i=0;i<sizeof(tools)/8;i++)mono(FILM+i,tools[i],
   (i==0 || i==3 || i==4 || i==5 || i==10)?2:(i==7 || i==9)?1:3);
 for(i=0;i<10;i++)for(b=0;b<4;b++){
  for(y=0;y<8;y++){
   j=(b&2)*4+y;
   mask=j<14?letters[logo[i]-48][j>>1]:0;
   if(b&1)m=((mask&4)?192:0)|((mask&2)?120:0)|((mask&1)?14:0);
   else m=((mask&16)?112:0)|((mask&8)?30:0)|((mask&4)?3:0);
   tile[y*2]=j<11?m:0;tile[y*2+1]=m;
  }
  set_bkg_data(BIG+i*4+b,1,tile);
 }
 for(a=0;a<2;a++)for(b=0;b<9;b++){
  for(y=0;y<8;y++){
   j=a*24+(b/3)*8+y;
   const char *pixels=faces[j]+(b%3)*8;
   m=mask=0;
   for(x=0;x<8;x++){
    k=*pixels++;
    m<<=1;mask<<=1;
    if(k=='k'||k=='w')m++;
    if(k=='s'||k=='w')mask++;
   }
   tile[y*2]=m;tile[y*2+1]=mask;
  }
  set_sprite_data(a*9+b,1,tile);
  for(y=0;y<16;y+=2){
   m=tile[y+1];tile[y+1]=tile[y]&~m;tile[y]=m;
  }
  set_bkg_data(SHADOW+a*9+b,1,tile);
 }
 for(y=0;y<8;y++){
  m=(y==1)?24:(y==2)?60:(y==3||y==4)?126:(y==5||y==6)?24:0;
  tile[y*2]=tile[y*2+1]=m;
 }
 set_sprite_data(18,1,tile);
 for(y=0;y<8;y++){
  tile[y*2]=tile[y*2+1]=(y>0&&y<7)?102:0;
 }
 set_sprite_data(20,1,tile);
 for(y=0;y<8;y++)tile[y*2]=tile[y*2+1]=tools[13][y];
 set_sprite_data(19,1,tile);
}
static void cell(u8 x,u8 y,u8 id,u8 palette){
 set_bkg_tile_xy(x,y,id);set_bkg_attribute_xy(x,y,palette);
}
static void text(u8 x,u8 y,const char *s,u8 p){
 while(*s){
  u8 c=*s++;
  cell(x++,y,c==' '?0:c=='/'?SLASH:c-47,p);
 }
}
static void label(u8 row,const char *s,u8 p){
 u8 n=0;
 while(s[n])n++;
 text((20-n)/2,row,s,p);
}
static void band(u8 y,u8 t,u8 p){
 u8 x;
 for(x=0;x<20;x++)cell(x,y,t,p);
}
static const palette_color_t black[4]={INK,INK,INK,INK};
static void wipe(void){
 HIDE_SPRITES;
 for(u8 p=0;p<8;p++)set_bkg_palette(p,1,black);
 fill_bkg_rect(0,0,20,18,0);
 for(u8 i=0;i<30;i++)hide_sprite(i);
}
static void reveal(void){
 SHOW_BKG; SHOW_SPRITES; DISPLAY_ON;
 vsync(); set_bkg_palette(0,8,inks);
}
static void giant(u8 x,u8 y,const char*s,u8 p){
 while(*s){
  u8 i=0;
  while(logo[i]!=*s)i++;
  for(u8 j=0;j<4;j++)cell(x+(j&1),y+(j>>1),BIG+i*4+j,p);
  x+=2;s++;
 }
}
static void spirit(u8 a,u8 x,u8 y){
 u8 id=9*a;
 for(u8 i=0;i<9;i++){
  set_sprite_tile(id,id);set_sprite_prop(id,a);
  move_sprite(id++,x+8+(i%3)*8,y+16+(i/3)*8);
 }
}
static void ding(uint16_t pitch,u8 env){
 NR21_REG=0x80;NR22_REG=env;NR23_REG=(u8)pitch;NR24_REG=0x80|(pitch>>8);
}
static void shutter(void){
 NR41_REG=0;NR42_REG=0xf1;NR43_REG=0x27;NR44_REG=0x80;
}
static const u8 bob[16]={0,1,2,2,3,2,2,1,0,0,0,0,0,0,0,0};
static u8 keys,edge,gold;
static void poll(void){
 u8 old=keys;
 keys=joypad();edge=keys&~old;
}
static void title(u8 complete){
 wipe();
 band(0,FILM,DUSK);band(17,FILM,DUSK);
 for(u8 i=0;i<26;i++)cell((i*13)%20,1+(i*3)%8,i%4?DOT:STAR,SKY);
 giant(5,3,"GHOST",AQUA);giant(2,6,"EXPOSURE",AMBER);
 cell(4,2,STAR,AMBER); cell(15,4,STAR,ROSE); cell(13,1,STAR,DUSK);
 if(complete){
  label(9,"ALL 6 PHOTOS",MINT);
  text(4,11,"GOLD   0 / 6",AMBER);cell(11,11,gold+1,AMBER);
  label(13,gold==6?"PICTURE PERFECT":"THEY SAID CHEESE",IVORY);
  label(15,"START NEW ROLL",AQUA);
 }else{
  label(9,"MATCH BOTH GHOSTS",IVORY);
  label(10,"AT THE FLASH",AMBER);
  label(12,"HOLD A OR B",AQUA);
  label(13,"TO BRAKE ONE",IVORY);
  label(15,"PRESS START",ROSE);
 }
 reveal();
 u8 t=0;
 do {
  vsync();poll();
  spirit(0,8,18+bob[(t>>2)&15]);spirit(1,128,18+bob[((t>>2)+8)&15]);
  if(!(t&31)){
   cell(1,15,t&32?STAR:SHINE,AMBER);cell(18,15,t&32?STAR:SHINE,AMBER);
  }
  if(complete && t<32 && !(t&7))ding(1640+10*t,0xa3);
  t++;
 }while(!(edge&(J_START|J_A|J_B)));
}

/* Each ghost moves half a pixel per tick from one side of its lane.
   The little pointer projects where coasting will leave it at flash time.
   A and B share a single brake. Direction bits choose the entrance sides. */
typedef struct {u8 target[2],rightSide,interval;} Photo;
static const Photo roll[]={
 {{72,32},2,12},
 {{120,88},2,12},
 {{64,104},1,12},
 {{88,96},2,10},
 {{88,72},3,10},
 {{64,88},2,9}
};
static u8 number,timeLeft,pressed,step,focus[2],position[2],forecast[2],prior[2];
static const Photo *photo;
static const char *const clues[]={
 "STOP A IN PLACE","STOP B IN PLACE","SHARE THE BRAKE",
 "WATCH BOTH RAILS","BRAKE EARLY","LAST EXPOSURE"
};
static void meter(u8 i){
 u8 p=i<4?RED:i<8?AMBER:AQUA;
 cell(i+2,1,BAR,p);
}
static void layout(void){
 u8 x,y;
 wipe();
 cell(1,0,LENS,AMBER);
 text(3,0,"SHOT 1/6",IVORY);cell(8,0,2+number,AMBER);
 text(13,0,"FLASH",AMBER);
 cell(18,0,SHINE,AMBER);
 cell(1,1,POST,IVORY);cell(18,1,POST,IVORY);
 for(x=0;x<16;x++)meter(x);
 for(x=1;x<19;x++){
  cell(x,2,RULE,SKY);cell(x,13,RULE,SKY|64);
  cell(x,8,DASH,DUSK);
 }
 for(y=3;y<13;y++){
  cell(0,y,POST,SKY);cell(19,y,POST,SKY|32);
 }
 cell(0,2,CORNER,SKY);cell(19,2,CORNER,SKY|32);
 cell(0,13,CORNER,SKY|64);cell(19,13,CORNER,SKY|96);
 for(u8 a=0;a<2;a++){
  u8 p=a+1,g=photo->target[a]>>3;
  y=4+5*a;
  for(x=0;x<8;x++)cell(3+(x*7+number+a)%16,y+(x*5+number)%3,x%3?DOT:STAR,DUSK);
  cell(1,y+1,'A'-47+a,p);
  for(x=3;x<19;x++)cell(x,y+3,(x>=g&&x<g+3)?FOCUS:DASH,p);
  for(x=0;x<9;x++)cell(g+x%3,y+x/3,SHADOW+9*a+x,p);
  cell(g+1,y-1,STAR,p);
  position[a]=0;
  prior[a]=0;
 }
 label(14,clues[number],AMBER);
 label(16,"PARK ARROWS ON BARS",IVORY);
 label(17,"CENTER FOR GOLD",AMBER);
}
static u8 centered(u8 a){
 return forecast[a]+3>=photo->target[a] && forecast[a]<=photo->target[a]+3;
}
static void aim(u8 a){
 u8 reverse=photo->rightSide&(1<<a),x,lead,y=32+40*a;
 x=reverse?128-(position[a]>>1):24+(position[a]>>1);
 lead=reverse?128-((position[a]+timeLeft)>>1):24+((position[a]+timeLeft)>>1);
 forecast[a]=lead;
 focus[a]=(lead+10>=photo->target[a] && lead<=photo->target[a]+10);
 if(focus[a]!=prior[a]){
  ding(focus[a]?1820+a*65:1350,0x92);
  prior[a]=focus[a];
 }
 u8 drift=0;
 if(pressed!=a+1)drift=bob[(timeLeft>>2)&15]>>1;
 spirit(a,x,y+drift);
 set_sprite_tile(18+a,centered(a)?19:18);
 set_sprite_prop(18+a,centered(a)?3:(focus[a]?2:a));
 move_sprite(18+a,lead+16,y+40);
 set_sprite_tile(20+a,20);set_sprite_prop(20+a,a);
 if(pressed==a+1)move_sprite(20+a,16,y+32);
 else hide_sprite(20+a);
}
static void update(u8 a){
 u8 held=pressed==a+1;
 if(!held)position[a]++;
 aim(a);
 if(focus[a]){
  cell(1,4+a*5,SHINE,centered(a)?AMBER:MINT);
 }else cell(1,4+a*5,0,IVORY);
}
static u8 result(void){
 u8 ok=focus[0]&&focus[1],t=0;
 palette_color_t flash[4]={PAPER,PAPER,PAPER,PAPER};
 shutter();
 for(u8 p=0;p<8;p++)set_bkg_palette(p,1,flash);
 vsync();vsync();vsync();
 set_bkg_palette(0,8,inks);
 for(u8 y=14;y<18;y++)band(y,0,IVORY);
 for(u8 a=0;a<2;a++){
  hide_sprite(20+a);
  cell(1,5+5*a,'A'-47+a,focus[a]?MINT:RED);
 }
 if(ok){
  if(centered(0)&&centered(1)){
   gold++;label(14,"GOLD SHOT",AMBER);
   cell(3,14,SHINE,AMBER);cell(15,14,SHINE,AMBER);
  }else label(14,"IN FOCUS",MINT);
  label(16,number==5?"A  DEVELOP FILM":"A  NEXT SHOT",AMBER);
  for(u8 i=0;i<2;i++){
   cell((photo->target[i]>>3)+1,3+5*i,SHINE,MINT);
  }
 }else{
  if(!focus[0]&&!focus[1])label(14,"BOTH MISSED",RED);
  else {
   u8 a=focus[0]?1:0;
   u8 ahead=(forecast[a]>photo->target[a]) ^ !!(photo->rightSide&(1<<a));
   if(ahead)label(14,a?"BRAKE B MORE":"BRAKE A MORE",RED);
   else label(14,a?"BRAKE B LESS":"BRAKE A LESS",RED);
  }
  label(16,"A  RETRY",AMBER);
 }
 do {
  vsync();poll();
  if(t==0)ding(ok?1680:1450,0xa3);
  if(t==7)ding(ok?1800:1170,0x94);
  if(t==14&&ok)ding(1900,0xa5);
  if(t<32)t++;
 }while(!(edge&(J_START|J_A|J_B)));
 return ok;
}
static u8 take(void){
 photo=roll+number;
 timeLeft=photo->interval*16;step=0;pressed=0;
 layout();
 aim(0);aim(1);
 reveal();ding(1590,0x91);
 u8 bars=16;
 while(timeLeft){
  vsync();poll();
  if(edge&J_SELECT)return 0;
  if((keys&(J_A|J_B))==(J_A|J_B)){
   if(edge&J_B)pressed=2;else if(edge&J_A)pressed=1;
  }else pressed=(keys&J_A)?1:(keys&J_B)?2:0;
  timeLeft--;
  if(++step==photo->interval){
   step=0;
   cell(--bars+2,1,EMPTY,DUSK);
   if(bars&&bars<=4)ding(1710+(4-bars)*40,0x72);
  }
  update(0);update(1);
 }
 vsync();
 return result();
}
void main(void){
 DISPLAY_OFF;
 cpu_fast();
 NR52_REG=0x80;NR50_REG=0x77;NR51_REG=0xff;
 set_bkg_palette(0,8,inks);set_sprite_palette(0,4,spirits);
 graphics();SPRITES_8x8;
 title(0);
 while(1){
  number=0;gold=0;
  while(number<6)number+=take();
  title(1);
 }
}
