// Dimensions and orientation are scenic approximations from D19_004 and D19_006.
void curvedLookout(P p){
 P red=C(0xb22f22),deep=C(0x68271a);
 auto deck=[&](float t,int s,float r=0.f){return p+X*(cosf(t)*float(8+s*1.52+r))+Z*(6+sinf(t)*(9+s*1.52+r))+Y*(1.2*sinf(t));};
 for(int s:{-1,1}){
   auto ramp=[&](float v){return p+X*(s*v*8)+Z*(v*6);};
   for(int j=0;j<=32;j++){
    P a=ramp(j/32.f);box(a-Y*.1,X*1.4,Y*.105,Z*.26,cedar);
    if(j%8==0)bar(a-Y*12,a,.17,deep);
   }
 }
 for(int j=0;j<90;j++){
  float t=j*PI/90,b=(j+1)*PI/90;
  P mid=(deck(t,0)+deck(b,0))*.5;
  box(mid-Y*.079,unit(deck(t,1)-deck(t,-1))*1.59,Y*.104,unit(deck(b,0)-deck(t,0))*.205,C(0x9d6242)*R(.87,1.14));
  for(int s:{-1,1}){
    P a=deck(t,s),c=deck(b,s);
    bar(a,c,.105,red);bar(a-Y*.34,c-Y*.34,.132,deep);
    bar(a,a+Y*1.09,.032,red);bar(a+Y*1.09,c+Y*1.09,.078,red);
    bar(a+Y*.42,c+Y*.42,.042,red);
    if(j%9==0){bar(a-Y*1.8,a+Y*1.16,.077,red);bar(a-Y*1.79,deck(b+PI*8/90,s),.055,red);}
    if(j%18==0)bar(a-Y*24,a-Y*1.65,.198,deep);
  }
 }
 clearGround(p+Z*11,15);
}
void bambooCircle(P p){
 // A short neck leads from the main walk to the ring around the planted island.
 P o=p+Z*9.38;
 clearGround(o,8);
 for(int j=0;j<=19;j++){
  P b=p+Z*(j*.267);
  box(b-Y*.108,X*1.53,Y*.106,Z*.14,cedar*R(.87,1.32));
 }
 for(int k:{-1,1}){
   P a=p+X*(1.49*k)+Z*1.53;
   for(int j=0;j<12;j++){P b=a+Z*(j*.248);bar(b,b+Y*1.04,.032,cedar);}
   bar(a+Y*1.03,a+Z*2.88+Y*1.03,.057,cedar);
 }
 for(int i=0;i<136;i++){
   float t=i*tau/136;P a=dir(t),b=dir(t+tau/136);
   quad(o+a*2.62,o+b*2.62,o+b*5.36,o+a*5.36,C(0x995634)*R(.81,1.33),0,Y);
   for(float r:{2.62f,5.34f}){
    P q=o+a*r,d=o+b*r;
    bar(q-Y*.13,d-Y*.13,.141,cedar);
    if(i%17==0)bar(q-Y*24,q,.142,charcoal);
    if(r>4&&a.z<-.94)continue;
    bar(q,q+Y*1.01,.028,cedar);
    bar(q+Y*.99,d+Y*.99,.058,cedar);
    bar(q+Y*.29,d+Y*.29,.032,cedar);
   }
 }
 for(int j=0;j<23;j++){
   P a=o+dir(tau*j*.381966)*R(.19,1.73)-Y*15;
   bamboo(a,R(15.8,19.1),R(.049,.084),dir(j)*R(.17,1.3),1);
 }
}
void redGrotto(P p,P f){
 P green=C(0x22654e),granite=C(0xac5542);
 for(int j=-4;j<=13;j++){
  float along=j*1.98;
  P b=p+f*along; b.y=elev(b);
  P wall=b-lateral(f)*5.82;
  for(int i=0;i<5;i++){
    P q=wall+Y*(i*2.48-1.42);
    float r=R(2.94,3.54)+(i>=2?1.12:0);
    tube(q,q+Y*2.65,r,r*R(.94,1.16),granite*R(.82,1.17),11,14,.91,.084);
    if(i>=2)for(int k=0;k<8;k++){
     P a=q+Z*r+X*R(-1.65,1.65)+Y*R(.32,1.49);
     for(int l=0;l<=3;l++)spray(a-Y*float(l)*.34,dir(R(0,tau))+Y*.45,Y,R(.36,1.27),C(0x547236)*R(.64,1.28));
    }
  }
  P post=b+lateral(f)*1.94;
  P next=post+f*1.98;next.y=elev(b+f*1.98);
  bar(post-Y*1.12,post+Y*1.055,.046,green);
  for(float y:{.25f,.76f,1.02f})bar(post+Y*y,next+Y*y,.042,green);
 }
 P tablet=p+f*2.12-lateral(f)*1.89+Y*1.76;
 box(tablet,f*1.7,Y*.653,lateral(f)*.28,C(0x892614),14);
 sign(tablet+lateral(f)*.32,f,1.44,9,2);
}
void lakeGate(P p,P side){
 // H01_073, H01_085. The real-world bearing and scale have not been surveyed.
 P f=lateral(side),tan=C(0xb68253),light=C(0xd1a775);
 for(int k:{1,-1}){
   P foot=p+side*k*3.13;
   box(foot+Y*.42,side*1.12,Y*.65,f*.87,tan);
   for(int l:{1,-1}){
    P a=foot+f*l*.86;
    box(a+Y*2.15,side*1.12,Y*1.17,f*.063,C(0x302a2a));
    for(int j:{-1,1}){
     bar(a+side*j*1.11-Y*2.85,a+side*j*1.11+Y*3.73,.125,light);
     for(int d:{-1,1})bar(a+Y*2.08+side*j+f*l*.106,a+Y*(2.08+d*1.01)+f*l*.106,.051,light);
     bar(a+Y*1.01+side*j+f*l*.106,a+Y*3.16-side*j+f*l*.106,.036,tan);
    }
    for(int i=-12;i<=12;i++){
      P b=a+side*float(i*.088)+f*l*.094;
      bar(b-Y*1.69,b+Y*1.03,.044,tan*R(.79,1.18),1);
    }
   }
 }
 box(p+Y*3.64,side*4.31,Y*.41,f*1.02,tan);
 roof(p+Y*3.84,side,5.51,2.13,1.13);
 box(p+Y*5.22,side*2.68,Y*.92,f*.895,tan);
 for(int k:{-1,1})sign(p+Y*5.27+f*(k*1.022),side,2.41,11);
 roof(p+Y*6.02,side,3.54,1.88,1.42);clearGround(p,7.23);
}

// Inferred lookout based on LY270 to LY272. The spur is not surveyed.
void glassSpur(P origin){
 P d=lookoutDir,u=lateral(d),steel=C(0x9caead);
 auto at=[&](float v){return origin+d*v+Y*lookoutRise(v);};
 for(int j=0;j<24;j++){
  float t=1.6+1.6*j;
  P a=at(t),b=at(t+1.6);
  bool glazing=t>=27.1;
  clearGround(a,3.8);
  if(glazing){
   box((a+b)*.5-Y*.079,u*1.41,Y*.074,d*.81,white,17);
   bar(a-u*1.39,b-u*1.39,.06,steel);bar(a+u*1.39,b+u*1.39,.06,steel);
   bar(a-u*1.39,a+u*1.39,.014,steel);
  }else{
   for(int g=0;g<5;g++){
    P step=at(t+.32*g+.16);box(step-Y*.073,u*1.43,Y*.091,d*.164,C(0x914233)*R(.8,1.14));
   }
  }
  for(int s:{-1,1}){
    P p=a+u*(s*1.38),q=b+u*(s*1.38);
    if(j%4==0)bar(p-Y*17,p-Y*.11,.115,charcoal);
    P col=glazing?steel:cedar;
    bar(p-Y*.16,p+Y*1.09,.038,col);
    bar(p+Y*1.07,q+Y*1.07,.043,col);
    bar(p-Y*.17,q-Y*.17,.084,charcoal);
    if(glazing)quad(p,q,q+Y*1.04,p+Y*1.04,white,18,u*s);
    else for(float z:{.29f,.63f})bar(p+Y*z,q+Y*z,.03,cedar);
    if(j%7==1&&s==1&&!glazing){
      P pole=p+u*.36;bar(pole-Y*9,pole+Y*3.06,.062,charcoal);
      tube(pole+Y*3,pole+Y*3.57,.14,.195,C(0xfaf0d2),8,10);
      tube(pole+Y*3.57,pole+Y*3.68,.37,.025,charcoal);
    }
  }
 }
 P l=at(40)-u*1.38,r=at(40)+u*1.38;
 bar(l,l+Y*1.075,.054,steel);bar(r,r+Y*1.075,.054,steel);
 bar(l+Y*1.07,r+Y*1.07,.043,steel);
 quad(l,r,r+Y*1.04,l+Y*1.04,white,18,d);
 clearGround(at(33),8.35);clearGround(at(45),12.8);clearGround(at(61),15.9);clearGround(at(85),24);
}
