// Lower curtain and overhanging sandstone suggested by the D19_009 reference.
// Coordinates are local to the approach. The lip is uneven and streams accelerate
// under gravity. Each ribbon retains its own flow coordinates along the arc.
void cascade(P p,P d,bool big){
 float scale=big?1.f:.535f;
 P u=lateral(d);auto &site=cataracts[big];
 site={p,u,d,scale};
 auto v=[&](float x,float y,float z){return p+(u*x+Y*y+d*z)*scale;};
 clearGround(p,13*scale);
 auto canopy=[&](P b,float r,P color){
   int start=vertices.size();crown(b,r,color,2);
   for(int k=start;k<vertices.size();++k)vertices[k].c.w=48;
 };
 auto lip=[](float x){return 9.16f+.28f*sinf(x*.68)+.17f*sinf(x*1.43)+.038f*sinf(x*5.8);};
 auto rim=[](float x){return .47f*sinf(x*.56)+.37f*cosf(x*1.47)+.10f*sinf(x*3.1)+.52f;};
 auto ledge=[](float h){
   return .44f+1.97f*expf(-powf((h-.39f)*5,2))+.28f*sinf(31*h)+.16f*cosf(h*55);
 };
 auto wall=[&](int i,int j){
   float x=i*.25f,h=min(1.f,j/42.f),z=rim(x)+ledge(h);
   float outer=smooth((abs(x)-5.9)/4.6);
   z+=.115f*sinf(2.4*x+11*h)+.163f*cosf(4*x-4.8*h)-outer*(3.25+1.69*cosf(x));
   float y=mix(-1.6f,lip(x),h)+.23f*sinf(x*.63+h*3)*sinf(h*PI)+outer*(h*3.03f);
   float k=.79f+.164f*sin(14*h+sin(x))+.081f*cos(x*2);
   P c=C(0x74452d)*k;
   if(j>38)c=C(0x42572d)*k;
   if(j>42){
     float a=(j-42)*.1f;
     y+=a*(.21f+.15f*sinf(x)+outer*1.22f)-4.5*smooth((a-.6)/.4);
     z+=.85f*(j-42);
   }
   return pair<P,P>{v(x,y,z),c};
 };
 for(int i=-52;i<52;i++)for(int j=0;j<52;j++){
   auto a=wall(i,j),b=wall(i+1,j),c=wall(i+1,j+1),e=wall(i,j+1);
   P n=unit(cross3(e.first-a.first,b.first-a.first));if(simd_dot(n,d)>0)n=-n;
   if(j<42&&j%3==0){
     P hi=wall(i,j+3).first;
     walkspace::insert(walkspace::span(a.first,hi,.18f));
   }
   quad(a.first,b.first,c.first,e.first,a.second,47,n);
 }
 for(int side:{-1,1}){
   // Root the shoulders in the continuous wall instead of balancing loose stones.
   for(int i=0;i<86;i++){
     float x=side*R(4.21,12.42),h=R(.13,.995);
     float outer=smooth((abs(x)-5.9)/4.6);
     float z=rim(x)+ledge(h)-outer*(3.25+1.69*cosf(x));
     P b=v(x,mix(-1.6f,lip(x),h)+outer*h*3.03f,z-.33);
     float w=R(.42,1.71)*scale;
     if((h>.79||outer>.68)&&i%3==0)canopy(b,w,C(0x45672e)*R(.62,1.08));
     for(int t=0;t<6;t++)spray(b+dir(t)*w*.36,dir(R(0,tau))+Y*.11,Y,w*R(.31,1.26),C(0x507036)*R(.55,1.08));
   }
   for(int i=0;i<19;++i){
     float x=side*R(4.33,12.7),z=rim(x)+R(1.2,5.8);
     P foot=v(x,lip(x)-1.12,z);
     float H=R(5.2,10.94)*scale;
     bamboo(foot,H,R(.042,.078)*scale,dir(R(0,tau))*2.2*scale,0);
     canopy(foot+Y*(H*.71),R(1.56,2.84)*scale,C(0x436828)*R(.56,1.12));
   }
   for(int i=0;i<35;i++){
     float a=R(.15,2.41);P b=v(side*9.38*sinf(a),R(-.68,.22),-4.68+6.34*cosf(a));
     boulder(b,R(.65,1.88)*scale);
     for(int j=0;j<3;j++)spray(b+Y*.23*scale,dir(R(0,tau))+Y*.63,Y,R(.44,1.72)*scale,C(0x668634)*R(.37,1.06));
   }
 }
 // The source is screened by bamboo upstream. Preserve sky between the groves.
 for(int i=0;i<34;i++){
   float x=R(-8.1f,8.1f),a=abs(x-1.42);
   canopy(v(x,lip(x)+R(.11,1.92)+a*.43,R(3.21,6.11)),R(1.12,2.38)*scale,C(0x548135)*R(.64,1.14));
 }
 // Tufts along the rim, hanging roots and leaves.
 for(int i=0;i<120;i++){
   float x=R(-11,11);P a=v(x,lip(x)+.09,rim(x)+R(.55,2.97));
   if(abs(x)<3.8)continue;
   spray(a,dir(R(0,tau))+Y*.49,Y,R(.65,1.68)*scale,C(0x739336)*R(.56,1.04));
   if(i%2)continue;
   float z=rim(x)+.02;
   for(int k=1;k<16;k++){
     P b=v(x+sinf(i+k*.4)*.16,lip(x)-k*.187,z-.24f);
     tube(a,b,.012*scale,.009*scale,C(0x454520),4);
     for(int s:{-1,1})leaf(b,b+(u*(s*.105)+dir(k*1.3)*.153-Y*.19)*scale,.063*scale,C(0x5e7723)*R(.48,1.25));
     a=b;
   }
 }
 // Water-darkened basin, elliptical shoreline and ripples around the impact.
 P mid=v(0,0,-4.43);
 for(int k=0;k<88;k++){
   auto bank=[&](float a){return v(9.12*cosf(a),0,6.53*sinf(a)-4.43);};
   for(P a:{mid,bank(tau*k/88),bank(tau*(k+1)/88)}){
     P q=site.local(a);vtx(a,Y,white,46,q.x,q.z);
   }
 }
 auto flow=[&](float x,float width,float speed,float offset,float life){
   float top=lip(x)-.03,age=sqrtf(2*top*scale/9.81f);
   float seed=R(0,99);
   auto vertex=[&](float s,float t){
     float a=(s-.5f)*width;
     float dx=x+a*(.93f+.36f*t+.72*t*t)+.126f*sinf(seed+4.16*t)*t-(1.51f+.49f*cosf(seed))*t+.14f*t*t;
     float y=lip(x+a)+.087-t*t*(lip(x+a)+.31);
     float z=rim(x+a)+.43f-(speed*t+.23f*t*t)-offset-.059*cosf(seed+4*t)-.19*sinf(2.31f*(x+a))*t;
     P q=v(dx,y,z);P normal=unit(Y*speed-d*(top*t*2.f));
     vtx(q,normal,P{width,age,seed},13,s,t);
   };
   for(int k=0;k<26;k++)for(int j=0;j<3;j++){
     float a=float(j)/3,b=float(j+1)/3,t=k/26.f,h=(k+1)/26.f;
     vertex(a,t);vertex(b,t);vertex(b,h);vertex(b,h);vertex(a,h);vertex(a,t);
   }
   for(int i=0;i<int(69*life);i++){
     float r=R(.005,.037)*scale;
     P a=v(x-1.47+R(-.6,.6),R(.06,.68),rim(x)-speed+R(-.67,.43));
     quad(a-u*r,a+Y*r,a+u*r,a-Y*r,white,15,-d);
   }
 };
 for(int band=0;band<2;band++){
   float x=band?-.82:-2.36;
   while(x<(band?2.16:3.26)){
     float w=R(.19,.62);
     float mod=.5+.5*cosf(1.34*x+.76);
     flow(x,w,R(1.7,2.32)+mod*.84+band*.49,.14*band,1);
     x+=w*R(.67,1.21)+((x< -1.7&&x> -2.2)||R()<.105?.34:0);
   }
 }
 if(big){
   for(float x:{-4.02f,-3.93f,-3.83f,4.38f,4.46f,5.71f})flow(x,R(.048,.116),R(1.38,1.96),0,.41);
 }
}
