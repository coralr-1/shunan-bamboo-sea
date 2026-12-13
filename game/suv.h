// Short wheelbase two-tone touring car. Local +Z points along the road.
void drawSUV(bool cabin){
 const P paint=C(0x235952),trim=C(0x202323),rubber=C(0x151619),silver=C(0xaaa9a1),bone=C(0xe3dece),tint=C(0x14252a);
 P f=roadForward(),r=lateral(facing(suv.yaw)),up=cross3(r,f);
 float pitch=suv.tilt,roll=suv.lean;P base=suv.at;
 auto start=vertices.size();
 auto slab=[](P q,float w,float h,float l,P col,int m=42){box(q,X*w,Y*h,Z*l,col,m);};
 auto disk=[](P p,P axis,float rad,float h,P col,int mat){
   tube(p,p+axis*h,rad,rad,col,32,mat);
   tube(p+axis*h,p+axis*(h+.002),rad,.0002f,col,32,mat);
 };
 auto arc=[](P c,P u,P v,float rad,float tubeR,P col,int mat,float from=0,float to=tau,int count=36){
   auto ring=[&](int i){float a=mix(from,to,i/float(count));return c+rad*(u*cosf(a)+v*sinf(a));};
   for(int j=0;j<count;j++)tube(ring(j),ring(j+1),tubeR,tubeR,col,7,mat);
 };
 auto pose=[&](int j,bool body){
   auto turn=[&](P v){return r*(v.x+(body?roll*(v.y-.5f):0))+up*(v.y+(body?pitch*v.z:0))+f*v.z;};
   for(int i=j;i<vertices.size();i++){
    auto &v=vertices[i];v.p=base+turn(v.p);v.n=unit(r*v.n.x+up*v.n.y+f*v.n.z);
   }
 };
 // Vary the superellipse section up the coachwork, with a kicked-up rear sill.
 struct Section{float y,w,rear,nose,round;};
 auto band=[](Section line,float a){
   float x=cosf(a),z=sinf(a);
   auto corner=[&](float x){return copysignf(powf(abs(x),line.round),x);};
   return X*(line.w*corner(x))+Y*line.y+Z*((line.nose-line.rear)*.5+(line.nose+line.rear)*.5*corner(z));
 };
 auto skin=[&](Section a,Section b,P color,int mat){
   for(int j=0;j<64;j++){
     auto vert=[&](int i,bool high){
       float k=tau*i/64.f;Section line=high?b:a;
       P dv=band(b,k)-band(a,k),du=band(line,k+.003f)-band(line,k-.003f);
       vtx(band(line,k),unit(cross3(dv,du)),color,mat);
     };
     vert(j,0);vert(j,1);vert(j+1,1);vert(j,0);vert(j+1,1);vert(j+1,0);
   }
 };
 if(!cabin){
   Section hull[]={{.232,.814,2.035,2.051,.245},{.298,.902,2.151,2.16,.205},{.46,.931,2.189,2.186,.175},{.51,.914,2.16,2.151,.168},{.887,.927,2.135,2.125,.173},{.948,.919,2.10,2.068,.173},{1.042,.899,2.073,1.188,.192},{1.062,.902,2.068,1.185,.193},{1.111,.889,2.064,1.157,.19},{1.616,.804,1.886,.545,.265},{1.667,.812,1.91,.56,.272},{1.706,.817,1.92,.574,.252},{1.767,.771,1.836,.524,.27},{1.793,.602,1.693,.38,.28},{1.804,.0001,.67,-.669,.32}};
   for(int i=0;i<14;i++){
    bool window=i==8,roof=i>=10;
    bool black=i<3||i==6||i==9;
    skin(hull[i],hull[i+1],window?tint:roof?bone:black?trim:paint,window?41:black?42:40);
   }
   slab(Y*.23,.81,.024,2.028,rubber);
   // rear hatch, recessed registration plate and lower apron
   slab(Y*.811-Z*2.15,.569,.239,.038,paint,40);
   slab(Y*.848-Z*2.19,.483,.022,.021,trim);
   slab(Y*.685-Z*2.199,.263,.083,.012,trim);
   slab(Y*.686-Z*2.214,.239,.067,.006,C(0x23474a));
   P badge=Y*.686-Z*2.224,bx=X*.227,by=Y*.056;
   quad(badge-bx+by,badge+bx+by,badge+bx-by,badge-bx-by,P{32,0,0},19,-Z);
   for(int s:{-1,1})disk(badge+X*(s*.208),-Z,.005,.003,silver,42);
   P crest=Y*.948-Z*2.206;
   arc(crest,X,Y,.044,.004,silver,42);
   for(int s:{-1,1}){
     bar(crest-X*(s*.031)-Y*.014,crest+Y*.022,.0045,bone,42);
     bar(crest+X*(s*.031)-Y*.014,crest-Y*.022,.003,silver,42);
     bar(Y*.362-Z*2.183+X*(s*.51),Y*.362-Z*2.183+X*(s*.7),.015,silver,42);
   }
   slab(Y*.321-Z*2.175,.51,.047,.03,silver);
   slab(Y*1.666-Z*1.949,.764,.046,.128,trim);
   slab(Y*1.638-Z*2.08,.295,.015,.008,suv.braking?C(0xff3522):C(0x9a2318),43);
   bar(Y*1.193-Z*2.062,Y*1.304-X*.44-Z*2.027,.014,rubber,42);
   bar(Y*1.21-X*.27-Z*2.066,Y*1.324-X*.62-Z*2.027,.009,trim,42);
   // Front grille and high-mounted running lights
   slab(Y*.702+Z*2.155,.758,.173,.027,trim);
   for(int i=-4;i<=4;i++)slab(Y*(.7+i*.033)+Z*2.188,.518,.008,.008,C(0x454947));
   slab(Y*.401+Z*2.193,.469,.074,.009,silver);
   for(int s:{-1,1}){
     P tail=Y*.793-Z*2.136+X*(s*.746);
     slab(tail,.141,.184,.051,trim);
     for(int k:{-1,1}){
       P l=tail+Y*(k*.073)-Z*.064;
       slab(l,.118,.053,.014,C(0x6d1512));
       for(int i=-1;i<=1;i++)slab(l+Y*(i*.024)-Z*.015,.105,.006,.007,suv.braking?C(0xff3820):C(0xc12118),43);
     }
     slab(tail-Z*.079,.091,.012,.006,suv.vel<-.1?bone:trim,43);
     slab(X*(s*.701)+Y*.407-Z*2.168,.101,.019,.019,C(0x9d180e),43);
     P lamp=X*(s*.667)+Y*.712+Z*2.172;
     disk(lamp,Z,.131,.035,silver,42);
     disk(lamp+Z*.038,Z,.108,.012,tint,41);
     arc(lamp+Z*.054,X,Y,.105,.012,bone,43);
     slab(lamp+Z*.051,.074,.016,.005,bone,43);
     slab(X*(s*.897)+Y*.288,.069,.032,.919,trim);
     for(float t:{-1.42f,-.5f,.966f}){
       P post=X*(s*.911)+Y*1.064+Z*t;
       bar(post,post-Y*.56,.006,trim,42);
       P b=X*(s*.813)+Y*1.661+Z*(t>.8?.476f:t);
       box((post+b)*.5,X*.021,(b-post)*.5,Z*.048,trim,42);
     }
     for(float z:{-.39f,-1.23f})slab(X*(s*.931)+Y*.941+Z*z,.021,.022,.087,trim);
     bar(X*(s*.891)+Y*1.119+Z*.861,X*(s*1.026)+Y*1.203+Z*.812,.027,trim,42);
     slab(X*(s*1.051)+Y*1.207+Z*.818,.108,.057,.068,paint,40);
     slab(X*(s*1.051)+Y*1.207+Z*.748,.098,.045,.009,tint,41);
     bar(X*(s*.644)+Y*1.806-Z*1.654,X*(s*.644)+Y*1.806+Z*.286,.027,silver,42);
     for(float t:{-1.55f,.192f})slab(X*(s*.644)+Y*1.769+Z*t,.041,.046,.123,trim);
     for(int k:{1,-1}){
       P hub=X*(.917*s)+Y*.354+Z*(k*1.342);
       disk(hub-X*s*.026,X*s,.409,.037,rubber,42);
       arc(hub+X*(s*.023),Z,Y,.425,.039,trim,42,0,PI,22);
     }
   }
   pose(start,true);
   for(int s:{-1,1})for(int k:{-1,1}){
     start=vertices.size();
     float a=angle(f)+suv.steer*(k==1);
     P out=lateral(facing(a))*s,fw=facing(a);
     P h=on(suv.at+facing(suv.yaw)*(1.342f*k)+r*(.875f*s))+Y*.354;
     tube(h-out*.111,h+out*.121,.349,.349,rubber,40,42);
     disk(h+out*.11,out,.344,.024,rubber,42);
     disk(h+out*.134,out,.233,.014,silver,42);
     disk(h+out*.151,out,.213,.008,trim,42);
     arc(h+out*.135,Y,fw,.298,.003,C(0x373837),42);
     for(int i=0;i<32;i++){
       float t=tau*i/32+suv.roll;P d=Y*cosf(t)+fw*sinf(t),g=fw*cosf(t)-Y*sinf(t);
       box(h+d*.346,out*.111,g*.017,d*.008,C(0x202123),42);
       if(!(i%4)){
         P q=h+out*.162+d*.128;
         box(q,d*.094,g*.024,out*.01,silver,42);
         box(q+g*.015+out*.012,d*.079,g*.006,out*.003,trim,42);
       }
     }
     disk(h+out*.165,out,.066,.013,silver,42);
     disk(h+out*.18,out,.043,.004,trim,42);
   }
 }else{
   // Driver's view. The windshield is open to the same live scene.
   slab(Y*.915+Z*1.542,.866,.067,.482,paint,40);
   slab(Y*1.021+Z*.953,.858,.096,.317,trim);
   slab(Y*1.035+Z*.673,.789,.054,.037,C(0x554837));
   for(int s:{-1,1}){
     P a=X*(s*.877)+Y*1.047+Z*1.154,b=X*(s*.796)+Y*1.699+Z*.514;
     bar(a,b,.055,trim,42);
     bar(a-Y*.082,a-Y*.082-Z*1.93,.074,trim,42);
     slab(X*(s*.861)+Y*.807+Z*.18,.066,.213,.97,trim);
     bar(a-Y*.035,a-Y*.035-Z*1.93,.027,trim,42);
     bar(a-Y*.085-X*(s*.083),a-Y*.085-X*(s*.083)-Z*1.93,.006,silver,42);
     P behind=b-Z*1.04;
     bar(behind,behind-Y*.719,.072,trim,42);
   }
   slab(Y*1.724-Z*.273,.846,.039,.924,C(0x4e4b42));
   slab(Y*1.615+Z*.666,.132,.041,.021,rubber);
   P mirror=Y*1.615+Z*.642,wide=X*.123,tall=Y*.036;
   quad(mirror-wide+tall,mirror+wide+tall,mirror+wide-tall,mirror-wide-tall,tint,44,-Z);
   bar(mirror+Y*.032+Z*.025,mirror+Y*.12+Z*.018,.011,rubber,42);
   // Upper dash seam, vents, indicator lights, demister and wiper arms.
   for(int s:{-1,1}){
     slab(X*(s*.617)+Y*1.112+Z*.836,.098,.007,.062,silver);
     for(int k=-3;k<=3;k++)slab(X*(s*.617)+Y*1.122+Z*(.836+k*.016),.096,.004,.005,rubber);
     P wiper=X*(s*.364)+Y*1.13+Z*1.235;
     bar(wiper-X*.084+Z*.107,wiper+X*.105,.007,rubber,42);
     bar(wiper-X*.197,wiper+X*.277,.008,trim,42);
   }
   for(float h:{1.039f,1.083f})bar(-X*.794+Y*h+Z*.63,X*.794+Y*h+Z*.63,.0042,silver,42);
   P panel=Y*1.132+Z*.782;
   slab(panel,.171,.089,.015,rubber);
   slab(panel-Z*.016,.161,.079,.003,C(0x10232a));
   auto digit=[&](P mid,int n){
     const int bits[]={63,6,91,79,102,109,125,7,127,111};
     int mask=bits[n];
     const float x[]={0,1,1,0,-1,-1,0},y[]={2,1,-1,-2,-1,1,0};
     for(int j=0;j<7;j++){
       P p=mid+X*(.009*x[j])+Y*(.009*y[j]);bool h=x[j]==0;
       slab(p,h?.0076:.0015,h?.0015:.0076,.0006,mask>>j&1?C(0xbde2da):C(0x183339),43);
     }
   };
   int vK=int(roundf(abs(suv.vel)*3.6f));
   for(int j=0;j<2;j++)digit(panel+X*(-.097f+.03f*j)+Y*.043-Z*.021,j?vK%10:vK/10);
   for(int i=0;i<19;++i){
     P p=panel+X*(-.119+.012*i)+Y*.005-Z*.022;
     slab(p,.004,.003,.001,i*4<vK?C(0x42c8b3):C(0x21413f),43);
   }
   for(int k=0;k<3;k++)slab(panel+X*(.058+k*.026)+Y*.047-Z*.022,.007,.005,.001,
     (suv.vel<-.1?0:suv.vel>.1?2:1)==k?C(0xe4c590):C(0x2d4d47),43);
   P c=-X*.376+Y*1.113+Z*.586;
   P v=unit(Y+Z*.44),axis=unit(Z-Y*.44);
   arc(c,X,v,.182,.019,rubber,42);
   for(int i=0;i<3;i++){
     float a=i*tau/3+1.52f-suv.steer*3.35f;
     bar(c,c+(X*sinf(a)+v*cosf(a))*.177,.018,silver,42);
   }
   disk(c+axis*.023,-axis,.081,.055,trim,42);
   for(int k:{-1,1}){
     P mid=c+X*(k*.079)+Z*.23+Y*.05;
     disk(mid,-Z,.071,.016,rubber,42);
     arc(mid-Z*.02,X,Y,.059,.002,silver,43);
     for(int tick=0;tick<=16;tick++){
       float phi=2.37-tick*.198;
       P d=X*cosf(phi)+Y*sinf(phi);
       bar(mid-Z*.022+d*.051,mid-Z*.022+d*(tick%4?.054:.057),.00084,tick<14?bone:C(0xd76b48),43);
     }
     float a=.83f*PI-abs(suv.vel)*(k==1?.132f:.096f);
     bar(mid-Z*.023,mid-Z*.023+(X*cosf(a)+Y*sinf(a))*.047,.0025,C(0xff7c45),43);
   }
   pose(start,true);
 }
}
