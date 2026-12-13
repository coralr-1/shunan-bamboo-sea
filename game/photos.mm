#define TESTING
#include "main.mm"
int main(int argc,char **argv){@autoreleasepool{
 [NSApplication sharedApplication];startup(1920,1080);actor.portraitStart();
 auto g=[[Game alloc]initWithFrame:NSMakeRect(0,0,1280,720) device:dev];
 auto press=[&](int k){
   [g keyDown:[NSEvent keyEventWithType:NSEventTypeKeyDown location:NSZeroPoint modifierFlags:0 timestamp:0 windowNumber:0 context:nil characters:@"" charactersIgnoringModifiers:@"" isARepeat:NO keyCode:k]];
   [g keyUp:[NSEvent keyEventWithType:NSEventTypeKeyUp location:NSZeroPoint modifierFlags:0 timestamp:0 windowNumber:0 context:nil characters:@"" charactersIgnoringModifiers:@"" isARepeat:NO keyCode:k]];
 };
 auto shoot=[&](const char *name,int pose){@autoreleasepool{
   for(int k=0;k<8&&posing!=pose;k++)press(49);
   assert(posing==pose);P before=actor.pos;
   studio.tick(.03);press(35);assert(shotRequest);
   string file=string(argv[1])+"/"+name+".png";
   setenv("ZHUHAI_SAMPLE",file.c_str(),1);
   studio.capture(studio.camera());shotRequest=false;
   assert(W==1920&&H==1080&&output.width==W&&output.height==H&&hd(before,actor.pos)<.001);
   fprintf(stderr,"saved %s %dx%d\n",name,studio.portrait?2160:3840,studio.portrait?3840:2160);
 }};
 press(15);assert(!modern);press(8);assert(modern&&posing==1);press(9);
 press(37);press(40);studio.d=4.79;studio.height=1.164;studio.yaw-=.49;
 shoot("林间取景",6);
 press(53);assert(!posing&&!modern);press(15);assert(modern);actor.follow();
 for(int i=0;i<78;i++)actor.step(1./30);
 auto pause=actor.pos;auto progress=actor.route.left;press(8);
 studio.angle+=.067;studio.yaw=PI-studio.angle-.79;studio.d=3.97;studio.height=1.14;studio.tilt=-.018;studio.blur=1;
 shoot("竹影回眸",2);
 press(9);studio.yaw+=.27;studio.d=2.60;studio.height=1.36;studio.lens=1;studio.tilt=.017;studio.pan=-.11;studio.blur=1;press(45);
 shoot("竹下合影",7);studio.yaw+=.54;studio.d=2.55;studio.pan=-.11;shoot("竹下浅笑",8);studio.pan=0;
 studio.yaw=-studio.angle-.16;studio.d=4.93;studio.height=1.32;studio.tilt=-.045;studio.blur=0;
 shoot("穿行长廊",5);
 press(8);assert(actor.automatic&&actor.route.left==progress);
 actor.step(.033);assert(hd(pause,actor.pos)>.06);
 actor.fast=true;int count=0;while(actor.automatic&&count++<2000)actor.step(1./30);
 assert(hd(actor.pos,marks[6])<.4);
 actor.fast=false;
 press(8);studio.angle=angle(towerBase-actor.pos);studio.tilt=-.339;studio.yaw=PI-studio.angle+.65;studio.height=1.41;studio.lens=0;studio.d=5.81;
 shoot("楼前小憩",1);
 press(31);studio.tilt=-.14;studio.pan=-.43;
 shoot("观海楼前",3);press(31);press(8);
 actor.selectGoal(8);actor.keys[7]=true;actor.follow();count=0;
 while(actor.automatic&&count++<16000)actor.step(1./30);assert(hd(actor.pos,marks[8])<.4);
 actor.keys.reset();actor.use();actor.walkToGlass();
 press(8);studio.blur=0;studio.angle+=.01;studio.ev=-1;sunlight=2;studio.tilt=.255;studio.height=1.44;studio.d=4.82;studio.yaw=-studio.angle-1.07;
 shoot("竹尖听风",3);press(8);
 actor.keys[7]=true;while(actor.automatic)actor.step(1./30);actor.keys.reset();
 actor.selectGoal(13);actor.keys[7]=true;actor.follow();count=0;
 while(actor.automatic&&count++<20000)actor.step(1./30);actor.keys.reset();
 assert(hd(actor.pos,marks[13])<.4);
 press(8);studio.angle=angle(templeAxis);studio.yaw=PI-studio.angle+.4;studio.d=4.2;studio.height=1.48;studio.tilt=-.211;studio.lens=0;studio.blur=0;smileLevel=1;sunlight=2;
 shoot("寺前留影",7);press(8);
 actor.selectGoal(15);actor.keys[7]=true;actor.follow();count=0;
 while(actor.automatic&&count++<20000)actor.step(1./30);actor.keys.reset();
 assert(hd(actor.pos,marks[15])<.4);
 actor.theta=actor.heading=angle(lookoutDir);actor.keys[13]=true;
 for(int k=0;k<333;k++)actor.step(1./30);actor.keys.reset();
 press(8);studio.angle=actor.theta;studio.yaw=-studio.angle-.16;studio.d=4.65;studio.height=1.46;studio.tilt=.277;studio.lens=0;studio.blur=0;studio.ev=-1;sunlight=2;
 shoot("望龙坪远眺",4);press(8);
 assert(!posing);
 auto still=actor.pos;press(8);press(11);assert(studio.orbiting&&posing==8&&lookLens);
 auto origin=studio.angle;
 for(int k=0;k<361;k++)studio.tick(1.f/30);
 assert(!studio.orbiting&&hd(still,actor.pos)<.001f&&abs(studio.angle-origin-1.654f)<.001f);
 press(11);assert(studio.orbiting);press(11);assert(!studio.orbiting);
 press(11);studio.drag(10,-2);assert(!studio.orbiting);press(8);
 fprintf(stderr,"PASS orbit over 12s, actor fixed, replay, cancel and manual takeover\n");
 render(actor.camera(),actor.clock);
 fprintf(stderr,"PASS native photo mode, ten output images, live frame restored, navigation resumed\n");
}}
