// Temple reference LY441, LY448, LY449. The small nine-tier object in LY450
// stands on legs in a courtyard. It is not a second Guanhai tower.
void censer(P p){
 P bronze=C(0x543b24),dark=C(0x31271e),patina=C(0x466455);
 tube(p-Y*.22,p+Y*.1,.87,.87,stone,10,22);
 tube(p+Y*.1,p+Y*.102,.87,0,stone,10,22);
 for(int j=0;j<3;j++){
   P d=dir(j*tau/3);
   tube(p+Y*.09+d*.46,p+Y*.56+d*.344,.07,.092,bronze);
   tube(p+Y*.113+d*.46,p+Y*.154+d*.46,.105,.099,patina);
 }
 tube(p+Y*.42,p+Y*.646,.35,.58,bronze,24);
 tube(p+Y*.646,p+Y*.843,.58,.526,patina,24);
 tube(p+Y*.84,p+Y*.881,.539,.544,brass,24);
 tube(p+Y*.881,p+Y*.882,.544,0,dark,24);
 for(int j=0;j<9;j++){
  float r=.437-j*.029,h=.883+.439*j-.0049*j*j;
  float y=.883+.439*(j+1)-.0049*(j+1)*(j+1);
  tube(p+Y*h,p+Y*(y-.084),r*.56,r*.56,dark,8);
  tube(p+Y*(y-.113),p+Y*y,r*1.14,r*.69,bronze,8);
  tube(p+Y*(y-.126),p+Y*(y-.10),r*1.17,r*1.17,patina,8);
  for(int m=0;m<8;m++){
   P d=dir(m*PI*.25);
   bar(p+Y*h+d*r*.79,p+Y*(y-.11)+d*r*.79,.016,bronze);
   bar(p+Y*(y-.1)+d*r,p+Y*(y-.038)+d*r*1.32,.014,bronze);
   if(m%2==0)tube(p+Y*(y-.124)+d*r*1.22,p+Y*(y-.17)+d*r*1.22,.012,.024,brass,6);
  }
 }
 tube(p+Y*4.4,p+Y*4.79,.139,.014,brass,10);
 // Cords and folded pennants radiating from the finial, after LY450.
 for(int i=0;i<10;i++){
   float a=tau*(i+.33)/10;
   P dirn=dir(a),axis=lateral(dirn);
   float span=8.5f+.8f*cosf(i*2.7f);
   auto at=[&](float t){return p+Y*(4.67f-.82f*t-.415f*sinf(t*PI))+dirn*(span*t);};
   P end=at(1.f);P base=on(end);
   if(nearRoad(base).dist<.9f)continue;
   tube(base-Y*.22,end+Y*.11,.047,.034,C(0x743c26),7,23);
   tube(end+Y*.11,end+Y*.24,.061,.013,brass,7);
   for(int k=0;k<21;k++){
     float t=k/21.f;
     P foot=at(t),next=at(t+1.f/21);
     bar(foot,next,.005,C(0x492c18));
     if(k<1)continue;
     P l=at(t+.004),r=at(t+.043);
     P cloth=(k+i)%4==0?C(0xbc4531):C(0xe4ae54);
     P low=(l+r)*.5-Y*(.127+.061*cosf(k*2.4+i))+axis*.081;
     P mid=(l+r)*.5+axis*.037-Y*.027;
     auto tri=[&](P x,P y,float v){
        P n=unit(cross3(x-low,y-low));
        vtx(x,n,cloth*v,35,0,0);vtx(y,n,cloth*v,35,1,0);vtx(low,n,cloth*v,35,.5,1);
     };
     tri(l,mid,.94);tri(mid,r,.71);
   }
 }
}
void hall(P a,P side){
 P f=lateral(side),red=C(0xa14126),blue=C(0x224d58),cream=C(0xf2deb3),ochre=C(0xcb9d45);
 clearGround(a,14.);
 box(a-Y*2.39,side*10,Y*2.79,f*6.37,stone,22);
 for(int k:{-1,1})for(int j=0;j<4;j++){
   P step=a+f*k*(7.62-.338*j)+Y*(j*.125);
   box(step-Y*.46,side*3.24,Y*.493,f*.23,stone,22);
   for(int m:{-1,1})box(step+side*m*3.24,side*.11,Y*.24,f*.24,cream,22);
 }
 for(int i=0;i<3;i++){
   float w=8.91-1.68*i,l=5.45-.53*i;
   P b=a+Y*(.421+i*3.61);
   box(b+Y*1.76,side*w,Y*1.76,f*l,red,22);
   for(int s:{-1,1}){
    P face=b+f*(l+.07)*s;
    for(int j=-4;j<=4;j++){
     P v=face+side*(w*.219*j);
     box(v+Y*1.687,side*w*.093,Y*1.23,f*.073,C(0x37221c),23);
     for(int k=-3;k<=3;k++)box(v+Y*1.675+side*(k*w*.023)+f*s*.09,side*.017,Y*1.17,f*.028,cream,23);
     for(float y:{.61f,1.3f,2.4f,2.76f})
       box(v+Y*y+f*s*.104,side*w*.095,Y*.026,f*.032,ochre,23);
    }
    for(int j=-5;j<=5;j++){
     P v=face+side*(.20*w*j)+f*s*.336;
     tube(v,v+Y*3.26,.15,.13,red,12,23);
     tube(v+Y*.04,v+Y*.28,.172,.158,cream,10,22);
     for(int k=0;k<4;k++)
      box(v+Y*(2.76+.135*k),side*(.215+.086*k),Y*.063,f*(.18+.083*k),k%2?blue:ochre);
    }
    P frieze=face+Y*3.17+f*.79*s;
    box(frieze,side*(w+.46),Y*.206,f*.124,blue,23);
    for(int n=-16;n<=16;n++){
     P mid=frieze+side*n*w*.062+f*s*.131;
     for(int k:{-1,1})for(int h:{-1,1})bar(mid+side*k*.118,mid+Y*h*.116,.016,n%2?ochre:cream);
    }
    for(float dy:{-.216f,.212f})box(frieze+Y*dy,side*(w+.52),Y*.028,f*.147,ochre);
   }
   for(int k:{-1,1}){
    P wall=b+side*k*(w+.067);
    for(int j=-3;j<=3;j++){
     P mid=wall+f*(j*l*.272);
     box(mid+Y*1.712,f*(l*.112),Y*.932,side*.084,cream,22);
     for(int m=-2;m<=2;m++)box(mid+Y*1.712+side*k*.11+f*(m*l*.043),f*.021,Y*.942,side*.026,red,23);
     for(float h:{.806f,1.16f,2.22f,2.64f})
       box(mid+Y*h+side*k*.122,f*(l*.113),Y*.032,side*.037,red,23);
    }
    for(float h:{.522f,2.93f,3.25f})box(wall+Y*h,f*(l+.31),Y*.091,side*.181,blue);
    for(int j=-4;j<=4;j++)tube(wall+f*l*(j*.25)+side*k*.18,wall+Y*3.42+f*l*(j*.25)+side*k*.18,.137,.126,red,12,23);
   }
   roof(b+Y*3.48,side,w+1.52,l+1.36,2.04);
   // Three staggered front gables and decorated ridgelines.
   for(int k:{-1,1}){
    P q=b+f*k*(l+1.41)+Y*3.495;
    P edge=side*(3.25-i*.29);
    quad(q-edge,q+edge,q+Y*1.89,q+Y*1.89,cream,22,f*k);
    for(int t:{-1,1}){
     bar(q+edge*t,q+Y*1.89,.089,ochre,23);
     bar(q+edge*t+Y*.156,q+Y*2.046,.078,charcoal,23);
     P tip=q+edge*t;
     bar(tip,tip+side*t*.6+Y*.32,.094,ochre);
     tube(tip-Y*.408,tip-Y*.16,.079,.034,brass,9);
    }
    bar(q-edge,q+edge,.132,red);
   }
 }
 P tip=a+Y*13.01;
 tube(tip,tip+Y*2.08,.22,.02,ochre,12);
 for(int i=0;i<4;i++)tube(tip+Y*(i*.33),tip+Y*(.248+i*.33),.33-.04*i,.164,brass,14);
}
// Two flared woven bamboo shades by the museum footbridge, based on D19_003.
void wovenShade(P p){
 P reed=C(0xcb904d),band=C(0x603720);
 for(int j=0;j<8;j++){
  float x=j*.125;
  float r=.49+2.44*x*x;
  P level=p+Y*(x*4.83);
  for(int i=0;i<38;i++){
    P d=dir(i*tau/38),e=dir((i+1)*tau/38);
    bar(level+d*r,level+e*r,.027,j%2?reed:band);
    for(int s:{-1,1})bar(level+d*r,level+Y*.60375+dir(i*tau/38+.127*s)*(.49+2.44*(x+.125)*(x+.125)),.018,reed);
  }
 }
 tube(p+Y*4.825,p+Y*4.851,2.966,2.943,band,38);
 tube(p+Y*4.842,p+Y*4.86,2.937,0,C(0xa76f38),38);
 tube(p+Y*4.71,p+Y*4.725,2.85,0,reed,38);
}
// Sandstone retaining wall, stair, arch and square openings. K03_229, K03_230.
void fort(P p){
 P red=C(0xb04e2e),dark=C(0x542a1b);
 clearGround(p,10.5);
 float sill=1.36;
 for(int k=0;k<8;k++){
   P step=p+Z*(3.92-.284*k)+Y*(.17*k+.082);
   box(step-Y*1.25,X*1.782,Y*1.25,Z*.154,red,14);
   box(step,X*1.784,Y*.039,Z*.156,C(0xce8462),14);
   for(int side:{-1,1})box(step+X*side*1.82+Y*.093,X*.115,Y*.167,Z*.158,red,14);
 }
 for(int j:{-1,1})box(p+Y*(sill+1.6)+X*(1.145*j),X*.107,Y*1.6,Z*1.132,dark,14);
 box(p+Y*(sill-1.42),X*6.92,Y*1.411,Z*1.81,red,14);
 // The old photograph shows daylight beyond the vault, without a surveyed continuation.
 // Shaded voussoirs and a short raised stone sill, with an opening to the trees beyond.
 for(int i=0;i<6;i++){
   P slab=p-Z*(.31+i*.609)+Y*sill;
   box(slab-Y*.49,X*1.331,Y*.484,Z*.307,C(0x634536)*(.74+.067*i),22);
   for(int k:{-1,1}){
     for(int j=0;j<6;j++)
       box(slab+X*(k*1.167)+Y*(.171+j*.34),X*.133,Y*.169,Z*.305,dark*(.35+.042*i+.041*cosf(i+j)),22);
   }
 }
 for(int s:{-1,1})box(p-Z*3.47+X*(s*.982)+Y*(sill+.631),X*.095,Y*.653,Z*.109,dark,22);
 for(float h:{.439f,1.156f})bar(p-Z*3.47-X*.98+Y*(sill+h),p-Z*3.47+X*.98+Y*(sill+h),.049,dark,22);
 for(int i=-3;i<=3;i++)for(int j=0;j<3;j++){
   P leafBase=p+X*(i*.45)-Z*4.11+Y*(.77f+.37f*j);
   spray(leafBase,X*.36+Y*.64,Y,1.14,C(0x648331));
 }
 for(int k:{-1,1}){
  P foot=p+Y*sill+Z*1.14+X*k*1.04;
  for(int j=0;j<12;j++){
    float y=(j+.5)*.371;
    for(int i=0;i<8;i++){
      if(k==1&&i>=4&&i<7&&j>=3&&j<=7){
        box(foot+X*k*(.724*(i+.5))+Y*y-Z*.372,X*.363,Y*.186,Z*.548,dark*.58,14);
        continue;
      }
      float u=.724*(i+.5);
      box(foot+X*k*u+Y*y,X*.359,Y*.182,Z*R(.612,.67),red*R(.70,1.08),14);
    }
  }
  for(int i=0;i<15;i++){
    P a=foot+X*k*i*.383+Y*4.555;
    box(a,X*.195,Y*.088,Z*.721,C(0x794634),14);
    if(i%2==0)box(a+Y*.242,X*.169,Y*.192,Z*.596,red,14);
    if(i%3==0)for(int j=0;j<4;j++)spray(a+Z*.73+X*(.12*j),dir(j)-Y,Y,.623,C(0x577326));
    if(i%4==1||i==11)for(int g=-2;g<=2;g++){
      P q=a+Z*.752+X*(.081*g);
      int count=6+((i*3+g*7+16)%14);
      for(int h=0;h<count;h++){
       P lower=q-Y*.082+X*(.052*sinf(1.3*h+g*2.7));
       bar(q,lower,.005,C(0x46381c));
       leaf(q,lower+X*(h%2?-.095:.104)+Z*.048,.041,C(0x5e772e)*(.81+.22*cosf(h+i+g)));
       q=lower;
      }
    }
  }
 }
 for(int j=0;j<22;j++){
   auto at=[&](int i,float r){return p+Y*(sill+1.94)+Z*1.14+(X*cosf(i*PI/22.f)+Y*sinf(i*PI/22.f))*r;};
   P a=at(j,1.04),b=at(j+1,1.04),c=at(j,1.411),d=at(j+1,1.411);
   quad(a+Z*.741,b+Z*.741,d+Z*.741,c+Z*.741,red*R(.86,1.23),14,Z);
   quad(a+Z*.741,a-Z*4.79,b-Z*4.79,b+Z*.741,dark*.51,22);
   P v=(d+c)*.5;
   box(v+Y*((p.y+sill+4.49-v.y)*.5),X*(abs(d.x-c.x)*.51+.018),Y*((p.y+sill+4.49-v.y)*.5),Z*.661,red,14);
 }
 // Narrow blind arch on the right, with a recessed cool-coloured backing (J03_1037).
 P recess=p+Y*(sill+2.163)+X*5.02+Z*1.826;
 box(recess-Y*.206-Z*.366,X*.632,Y*.872,Z*.052,C(0x7593a5),22);
 for(int k=0;k<16;k++){
   auto arch=[&](int i,float r){return recess+(X*cosf(i*PI/16)+Y*sinf(i*PI/16))*r;};
   P a=arch(k,.619),b=arch(k+1,.619),c=arch(k+1,.984),h=arch(k,.984);
   quad(a,b,c,h,red*R(.56,.93),14,Z);
   quad(a,a-Z*.397,b-Z*.397,b,dark*.62,14);
   box((h+c)*.5+Y*((.89f+c.y*-1+recess.y)*.5),X*(abs(c.x-h.x)*.51+.012),Y*(.061+.5*max(0.f,.85f+recess.y-c.y)),Z*.1,red*.71,14);
 }
 for(int k:{1,-1})for(int i=0;i<3;i++)
    box(recess+X*(k*.848)-Y*(.175+i*.355)-Z*.196,X*.231,Y*.175,Z*.207,red*R(.51,.91),14);
 box(recess-Y*1.094,X*1.119,Y*.087,Z*.17,C(0x785641),14);
 sign(p+Y*5.325+Z*1.91,X,1.19,10,5);
 for(int k=0;k<25;k++){
   P a=p+dir(k*1.74)*R(5.1,8.2);
   if(a.z<p.z-3.75&&abs(a.x-p.x)>4.96)tube(a-Y*3,a+Y*R(6.39,12.41),R(1.7,3.8),R(1.76,3.53),red*R(.59,1.04),8,14,1,.081);
 }
}
