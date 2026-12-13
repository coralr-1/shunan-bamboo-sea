#include <metal_stdlib>
using namespace metal;
typedef float3 P;typedef float2 V;typedef float4 F;
struct U{P eye,f,r,h,sun,sc,sx,sy,man;F opts;F other;F view;F focus;};
struct Vert{P p,n;F c;V uv,pad;};
struct Raster{F pos[[position]];P p,n;F c;V uv,pad;};
constexpr sampler tex(filter::linear,mip_filter::linear,address::repeat, max_anisotropy(4));
constexpr sampler tap(filter::linear,address::clamp_to_edge);
constexpr sampler cmp(coord::normalized,filter::linear,address::clamp_to_edge,compare_func::less_equal);
float hash(V p){float3 p3=fract(p.xyx*.1031);p3+=dot(p3,p3.yzx+33.33);return fract((p3.x+p3.y)*p3.z);}
float noise(V p){V a=floor(p),b=fract(p);b=b*b*(3.-2.*b);
 return mix(mix(hash(a),hash(a+V(1,0)),b.x),mix(hash(a+V(0,1)),hash(a+1.),b.x),b.y);}
float fbm(V p){return .5*noise(p)+.28*noise(p*2.08)+.14*noise(p*4.3)+.08*noise(p*9.1);}
P shadowPos(P p,constant U &u){P d=p-u.sc;return P(dot(d,u.sx),dot(d,u.sy),.52-dot(d,u.sun)*.006);}
P movePoint(Vert v,float t){
 P p=v.p;
 if(v.c.w==35){p.x+=v.uv.y*.046*sin(p.z*1.52+t*3.47);p.y+=v.uv.y*.028*cos(p.x*3.38+t*3.04);}
 if(v.c.w==15){float phase=fract(t*1.87+hash(floor(p.xz*4.)));p.y+=.21*phase*(1.-phase)*4.;p.z+=.13*phase;}
 if(v.c.w==2||v.c.w==6||v.c.w==4||v.c.w==48){
 float tip=v.c.w==2?smoothstep(0.,.94,v.uv.x):v.c.w==4?.14:.82;
 p.x+=tip*.113*sin(t*1.77+p.z*.4+p.x*.39+p.y*.57);
 p.z+=tip*.053*sin(t*1.27+p.z*.25+p.x*.21+p.y*.73);
 p.y+=.045*sin(t*2.5+p.x*1.33+p.z*.71)*v.uv.x;}return p;}
vertex Raster shadow(uint i[[vertex_id]],device const Vert *buf[[buffer(0)]],constant U &u[[buffer(1)]]){
 Vert v=buf[i];P p=movePoint(v,u.opts.x);
 return {F(shadowPos(p,u),1.),p,v.n,v.c,v.uv,v.pad};}
fragment void shadeDepth(constant U &u[[buffer(1)]],Raster a[[stage_in]],texture2d<float> branch[[texture(0)]],texture2d<float> crown[[texture(1)]]){
 if(a.c.w==2&&branch.sample(tex,a.uv).a<.45)discard_fragment();
 if(a.c.w==48&&crown.sample(tex,a.uv).a<.4)discard_fragment();
 if(a.c.w==6&&((u.opts.y!=2&&distance(a.p,u.eye)<60.)||crown.sample(tex,a.uv).a<.4))discard_fragment();}
vertex Raster world(uint i[[vertex_id]],device const Vert *buf[[buffer(0)]],constant U &u[[buffer(1)]]){
 Vert v=buf[i];P p=movePoint(v,u.opts.x),d=p-u.eye;
 float z=dot(d,u.f);
 return {F(dot(u.r,d),dot(u.h,d),z-.055,z),p,v.n,v.c,v.uv,v.pad};}
float shadowAt(depth2d<float> sh,P p,constant U &u,float bias){
 P q=shadowPos(p,u);
 float fall=smoothstep(.87,.998,max(abs(q.x),abs(q.y)));
 if(fall>=1.)return u.opts.y==0?.23:1.;
 V uv=q.xy*V(.5,-.5)+.5;
 float value=sh.sample_compare(cmp,uv,q.z-bias);
 if(distance(p,u.eye)<18.){
   float r=.00048;
   value=(value+sh.sample_compare(cmp,uv+V(r,0.),q.z-bias)+sh.sample_compare(cmp,uv-V(r,0.),q.z-bias)+sh.sample_compare(cmp,uv+V(0.,r),q.z-bias)+sh.sample_compare(cmp,uv-V(0.,r),q.z-bias))*.2;
 }
 return mix(value,u.opts.y==0?.23:1.,fall);
}
P sky(P D,constant U &u,texture2d<float> dome){
 float s=saturate(dot(D,u.sun)), y=saturate(D.y);
 float az=atan2(D.z,D.x)-atan2(u.sun.z,u.sun.x);
 float height=asin(y)*.31831;
 V uv=V(.593+az*.159155,.5-height+(.31831*asin(u.sun.y)-.192)*smoothstep(0.,.20,height));
 P cloud=dome.sample(tap,V(fract(uv.x),max(.003,uv.y))).rgb;
 P blue=P(.33,.605,.83)*(1.07-.43*y);
 P sky=mix(blue,pow(cloud,P(1.29))*P(.98,1.01,1.07),smoothstep(.27,.82,cloud.g));
 P white=mix(P(.696,.822,.903),P(.984,.835,.704),pow(s,3.));
 sky=mix(white,sky,smoothstep(-.05,.36,y));
 if(u.view.z>.5)return mix(P(.79,.88,.913),cloud*.62+.237,.54);
 return sky+P(1.,.845,.545)*(.106*pow(s,22.)+.49*pow(s,267.)+5.*pow(s,2200.));}
vertex F screen(uint i[[vertex_id]]){return F(i==1?3.:-1.,i==2?3.:-1.,.999999,1.);}
P ray(V uv,constant U &u){return u.f+u.r*(uv.x*2-1)/dot(u.r,u.r)+u.h*(1-uv.y*2)/dot(u.h,u.h);}
fragment half4 background(texture2d<float> dome[[texture(22)]],F p[[position]],constant U &u[[buffer(1)]]){return half4(half3(sky(normalize(ray(p.xy/u.opts.zw,u)),u,dome)),1);}
// Consistent colour across geometry, crowns, satellite coverage and the outer DEM.
P woodlands(P p,P n,P D,float dist,constant U &u,texture2d<float> satellite,texture2d<float> inner,texture2d<float> outer){
 float rim=min(min(p.x,15890.-p.x),min(p.z,10390.-p.z));
 V uv=clamp(p.xz/V(15900.,10400.),.002,.998);
 P satCol=pow(satellite.sample(tex,uv).rgb,P(.79))*P(1.05,1.34,.99);
 float large=fbm(p.xz*.011);
 float grove=fbm(p.xz*.108+large*2.);
 P upland=mix(P(.061,.155,.095),P(.316,.43,.164),large);
 P ground=mix(upland,satCol,smoothstep(0.,260.,rim)*.84);
 // Broken tree shadow, cool valleys and a separate bank of moving low cloud.
 F visibility=mix(outer.sample(tap,(p.xz+16032.)/V(48064.,42432.)),inner.sample(tap,(p.xz+5.)/V(15900.,10400.)),smoothstep(5.,235.,rim));
 float lit=u.sun.x<0.?visibility.b:u.sun.y>.8?visibility.a:visibility.g;
 V axis=normalize(u.sun.xz);
 float canopy=fbm(p.xz*.24+grove*1.7);
 float detail=grove*.61+.39*canopy;
 float slope=fbm(p.xz*.108+large*2.+axis*.36)-grove;
 float sun=saturate(dot(n,u.sun)-slope*.93)*lit;
 ground=mix(ground,P(.105,.229,.101)*(.68+large*.89),.174);
 ground*=(.47+.88*sun)*(.38+1.23*detail)*(.67+.62*large)*(.57+.51*visibility.r);
 // Overlapping windward tips and shaded pockets on each slope
 float neighbor=noise(p.xz*.243+axis*.42+grove*1.7);
 float breakUp=smoothstep(.22,.74,canopy+1.23*(canopy-neighbor));
 ground*=mix(P(.61,.74,.77),P(1.19,1.14,.91),breakUp);
 ground+=P(.126,.128,.027)*smoothstep(.43,.88,canopy)*sun*breakUp;
 ground*=mix(P(.84,.94,1.08),P(1.11,1.02,.95),smoothstep(.24,.79,large));
 ground+=P(.018,.04,.055)*(1.-lit*visibility.r);
 float side=pow(saturate(dot(D,u.sun)),4.);
 P air=mix(P(.447,.642,.769),P(.93,.815,.704),side*.72);
 float cloud=fbm(p.xz*.0023+V(u.opts.x*.009,0.));
 float depth=smoothstep(45.,319.,u.eye.y-p.y);
 float bank=smoothstep(.28,.86,cloud)*depth*smoothstep(110.,907.,dist);
 float ridge=smoothstep(.22,.81,visibility.r);
 float terrace=fbm(p.xz*.021+V(p.y*.025,p.y*.061));
 ground*=mix(P(.69,.817,.86),P(1.158,1.144,1.),.26*ridge+.74*terrace);
 // Sunlit edges above channels in the crown layer. Preserve the underlying surveyed relief.
 V crownUV=p.xz*V(.125,.093)+p.y*V(.021,.017)+large*.7;
 float top=noise(crownUV),shelter=noise(crownUV+axis*.41);
 float edgeLight=clamp((top-shelter)*1.68,-.58,.57)*lit;
 ground*=mix(P(.71,.81,.94),P(1.11,1.08,.91),smoothstep(.15,.83,top+.53*edgeLight));
 ground+=P(.122,.153,.043)*max(0.,edgeLight)*sun;
 float scatter=1.-exp(-dist*(.000116+.000085*(1.-ridge)));
 P result=mix(ground,air,scatter);
 result=mix(result,mix(P(.651,.787,.822),P(.993,.87,.738),side),bank*.49);
 P skyLine=mix(P(.696,.822,.903),P(.984,.835,.704),pow(saturate(dot(D,u.sun)),3.));
 result=mix(result,skyLine,smoothstep(4870.,17200.,dist)*.97);
 if(u.view.z>.5)result=mix(result,P(.723,.815,.83),1.-exp(-dist*.0035));
 return result;
}
fragment half4 paint(Raster a[[stage_in]],constant U &u[[buffer(1)]],
 texture2d<float> branch[[texture(0)]],texture2d<float> crown[[texture(1)]],
 texture2d<float> tile[[texture(2)]],texture2d<float> norm[[texture(3)]],
 texture2d<float> soil[[texture(4)]],depth2d<float> sh[[texture(5)]],texture2d<float> reflection[[texture(6)]],texture2d<float> satellite[[texture(7)]],texture2d<float> bank[[texture(8)]],texture2d<float> plates[[texture(9)]],
 texture2d<float> cloth[[texture(10)]],
 texture2d<float> clothN[[texture(11)]],
 texture2d<float> asphaltMap[[texture(12)]],
 texture2d<float> asphaltN[[texture(13)]],
 texture2d<float> moss[[texture(14)]],
 texture2d<float> mossN[[texture(15)]],
 texture2d<float> rock[[texture(16)]],
 texture2d<float> rockN[[texture(17)]],
 texture2d<float> mulch[[texture(18)]],
 texture2d<float> mulchN[[texture(19)]],
 texture2d<float> wood[[texture(20)]],
 texture2d<float> woodN[[texture(21)]],
 texture2d<float> dome[[texture(22)]],
 texture2d<float> slate[[texture(23)]], texture2d<float> slateN[[texture(24)]],
 texture2d<float> lime[[texture(25)]], texture2d<float> limeN[[texture(26)]],
 texture2d<float> plank[[texture(27)]], texture2d<float> plankN[[texture(28)]],
 texture2d<float> bodyA[[texture(29)]],texture2d<float> bodyR[[texture(30)]],texture2d<float> bodyN[[texture(31)]],texture2d<float> bagA[[texture(32)]],texture2d<float> bagR[[texture(33)]],texture2d<float> bagN[[texture(34)]],texture2d<float> inner[[texture(35)]],texture2d<float> outer[[texture(36)]],texture2d<float> faceA[[texture(37)]],texture2d<float> faceR[[texture(38)]],texture2d<float> faceN[[texture(39)]],texture2d<float> rear[[texture(40)]]){
 P c=a.c.xyz,p=a.p,n=normalize(a.n),D=p-u.eye;float dist=length(D);D/=dist;
 float t=u.opts.x,sc=u.opts.y==4?0.:u.opts.y;int m=int(a.c.w+.5);
 if(m==11||(m==16&&dist>510.))return half4(half3(woodlands(p,n,D,dist,u,satellite,inner,outer)),1);
 if(m==44){
   P view=rear.sample(tap,V(1.-a.uv.x,a.uv.y)).rgb;
   return half4(half3(view*P(.78,.89,.93)+P(.006,.014,.017)),1);
 }
 if(m==43)return half4(half3(c*1.29),1);
 if(m==40||m==41||m==42){
   P ray=reflect(D,n);
   P horizon=sky(ray,u,dome);
   float level=smoothstep(-.14,.19,ray.y);
   float leaf=fbm(ray.xz*4.4+p.xz*.052+ray.y*1.97);
   float open=smoothstep(.02,.6,ray.y+.86*(leaf-.54));
   P env=mix(P(.096,.128,.088)*(.45+.8*leaf),horizon,open)*(.51+.49*level);
   float edge=pow(1.-saturate(abs(dot(D,n))),3.);
   float lit=shadowAt(sh,p,u,.00018);
   float glint=pow(saturate(dot(ray,u.sun)),m==42?24.:112.)*lit;
   float lambert=saturate(dot(n,u.sun));
   P diffuse=c*(P(.52,.63,.694)*(.87+.16*n.y)+P(1.05,.94,.748)*lambert*lit);
   P finish=m==41?mix(c*.58,env,.33+.5*edge):diffuse+env*(m==40?.136+.42*edge:.022+.07*edge);
   finish+=P(1.,.88,.75)*glint*(m==42?.136:.94);
   return half4(half3(finish),1);
 }
 if(m==25){
   float fres=pow(1.-saturate(abs(dot(D,n))),2.);
   P reflected=sky(reflect(D,n),u,dome);
   c=mix(P(.043,.112,.105),reflected,.29+.57*fres);
   c*=.81+.21*noise(p.xz*.522+p.y*.47);
   return half4(half3(c),1);
 }
 if(m==19){
  float g=plates.sample(tap,V(a.uv.x,(c.x+a.uv.y)/35.)).r;
  if(c.x>32.5)return half4(half3(mix(P(.063,.056,.049),P(1.47,.118,.043),g)),1);
  if(c.x==32.)return half4(half3(mix(P(.024,.081,.099),P(.76,.883,.78),g)),1);
  P base=c.y==6?P(.167,.129,.100):c.y==5?P(.168,.237,.241):c.y==4?P(.659,.782,.82):c.y==3?P(.022,.194,.524):c.y==1?P(.48,.685,.705):P(.063,.101,.092);
  P letters=c.y==6?P(.32,.844,.596):c.y==5?P(.716,.745,.66):c.y==4?P(.69,.339,.088):c.y==1?P(.55,.231,.074):c.y==2?P(.34,.712,.442):P(1.,.809,.44);
  V frame=min(a.uv,1.-a.uv)*V(4.2,1.);
  float edge=min(frame.x,frame.y);
  float chip=noise(V(p.x+p.z,p.y)*92.);
  float field=.92+.10*chip+.07*noise(V(p.x+p.z,p.y)*5.);
  float line=1.-smoothstep(.006,.011,abs(edge-.044));
  P gild=mix(P(.44,.185,.049),P(.984,.747,.36),chip);
  if(c.y==3||c.y==4||c.y==2)base=mix(base,gild,.72*line);
  float shade=.86+.14*shadowAt(sh,p,u,.00048);
  return half4(half3(mix(base*field,letters*(.89+.21*chip),g)*shade),1);
 }
 if(m==18){
  if(fract(a.pos.x*.5)+fract(a.pos.y*.5)<.97)discard_fragment();
  return half4(.376,.55,.586,1.);
 }
 if(m==17){
   float fres=pow(1.-saturate(abs(D.y)),3.);
   P env=sky(reflect(D,P(0,1,0)),u,dome);
   float depth=fbm(p.xz*.47);
   float grunge=noise(p.xz*113.);
   P tint=mix(P(.065,.19,.102),P(.283,.446,.223),depth);
   P reflected=mix(env,P(.169,.294,.136)*(.75+.67*depth),.24*noise(p.xz*.87));
   c=mix(tint*P(.52,1.17,1.36),reflected,.23+.47*fres);
   c+=P(.146,.204,.218)*grunge*.31;
   c*=.93+.073*shadowAt(sh,p,u,.00038);
   c*=1.-.56*exp(-dot((p-u.man).xz,(p-u.man).xz)*5.);
   c+=noise(p.xz*.87)*.041;
   return half4(half3(c),1);
 }
 if(m==12){
   float q=fbm(p.xz*V(2.,6.)-t);
   c=mix(P(.109,.251,.21),P(.81,.914,.839),pow(q,3.))+P(.32,.33,.31)*smoothstep(.76,.815,q);
   n=P(0,1,0);
 }
 if(m==13){
   // t along the ribbon is proportional to time of flight, not height.
   float age=a.uv.y,flow=age*c.y-t;
   float x=(a.uv.x-.5)*c.x+c.z;
   float sway=(noise(V(x*5.8,flow*2.7))-.5)*(.026+.147*age);
   float streakCoord=x+sway,along=flow*6.4;
   float large=fbm(V(streakCoord*9.,along));
   float vein=fbm(V(streakCoord*34.,along*2.7));
   float gossamer=noise(V(streakCoord*91.,along*4.6));
   float smoke=fbm(V(streakCoord*15.+.92*age,along*6.3));
   float hdg=1.-abs(a.uv.x*2.-1.);
   float lace=.49*vein+.36*large+.15*gossamer;
   float broken=smoothstep(.15,.83,age);
   float breakup=1.-smoothstep(.0,.45,hdg);
   float thin=.269+.265*broken+.13*breakup+.056*cos(61.*c.z)-.047*smoke;
   if(lace+.074*smoke<thin||hdg<.116*large)discard_fragment();
   float film=smoothstep(.19,.698,lace+.087*age+.074*smoke-.123*breakup);
   float light=.77+.126*shadowAt(sh,p,u,.00018)+.069*sin(c.z*97.)+.063*smoke;
   float spray=smoothstep(.62,1.,age)*smoothstep(.27,.75,smoke);
   P color=mix(P(.061,.155,.14),P(.784,.841,.798),film);
   color=mix(color,P(.89,.94,.935),spray*.68)+P(.118,.108,.089)*smoothstep(.69,.86,gossamer)*large;
   return half4(half3(color*light),1);
 }
 if(m==15){
   if(length(a.uv-.5)>.49)discard_fragment();
   return half4(.77,.85,.85,1);
 }
 if(m==46){
   V q=a.uv;float x=q.x,z=q.y;
   float d=length(V(max(abs(x+1.42)-2.69,0.),z+1.94+.5*sin(x*1.98)));
   float age=d*5.-3.3*t;
   float wave=sin(age+1.7*noise(q*3.1+t*.13));
   V rip=V(noise(q*V(2.4,7.)+t*.55),noise(q*V(7.,19.)-t*.74))-.5;
   P normal=normalize(P(.1*rip.x,1.,.17*rip.y+.024*wave));
   float fres=pow(1.-saturate(dot(-D,normal)),3.);
   float churn=fbm(q*V(2.1,3.8)+rip*.79+wave*.16);
   float foam=smoothstep(.62,1.39,2.38*churn+.25*wave-.208*d);
   float shine=pow(saturate(dot(reflect(D,normal),u.sun)),96.);
   P tint=mix(P(.028,.102,.094),P(.092,.278,.223),churn);
   P watery=mix(tint,sky(reflect(D,normal),u,dome)*.51,.57*fres);
   watery+=shine*P(.525,.471,.417)+.062*wave*churn;
   watery=mix(watery,P(.7,.82,.795),foam*.94);
   return half4(half3(watery*(.8+.26*shadowAt(sh,p,u,.0002))),1);
 }
 if(m==47){
   V q=V((p.x+p.z)*.18,p.y*.31);
   float lines=fbm(q*V(2.7,14.)+noise(q)*.65);
   float damp=fbm(q*V(13.,2.11)+lines*.24);
   float tufts=smoothstep(.54,.77,damp+.1*lines);
   P rockFace=rock.sample(tex,q+lines*.031).rgb*c*P(1.37,1.32,1.22);
   P darkMoss=moss.sample(tex,q*1.37).rgb*P(.28,.62,.34);
   float direct=shadowAt(sh,p,u,.00021);
   P mineral=mix(rockFace,darkMoss,tufts)*(.26+.78*lines+.38*direct);
   mineral+=P(.13,.17,.18)*smoothstep(.61,.8,lines)*damp;
   return half4(half3(mineral),1);
 }
 if(m==14){
  // Blend the three rock faces using the unperturbed geometric normal.
  P wt=pow(abs(n),P(5.));wt/=max(.001,wt.x+wt.y+wt.z);
  V x=p.zy*.194,z=p.xy*.194,y=p.xz*.281;
  P A=rock.sample(tex,x).rgb*wt.x+rock.sample(tex,z).rgb*wt.z+moss.sample(tex,y).rgb*wt.y;
  P dx=rockN.sample(tex,x).rgb*2.-1., dz=rockN.sample(tex,z).rgb*2.-1.,dy=mossN.sample(tex,y).rgb*2.-1.;
  float stain=fbm(p.xz*.42+p.y*.112);
  float strata=fbm(V(p.x+p.z,p.y*5.7+stain));
  float green=smoothstep(.525,.78,stain+.135*n.y-.08*strata);
  c=mix(A*mix(P(.99,1.,.91),c*P(2.46,2.52,2.28),.72),moss.sample(tex,(p.xy+p.zy)*.22).rgb*P(.64,1.07,.57),green);
  float seep=fbm(V(p.x+p.z,p.y)*V(6.7,.71)+strata*.23);
  float veil=smoothstep(.59,.87,seep+.085*stain);
  c*=mix(P(1.),P(.58,.688,.61),veil);
  c*=.93+.26*strata-.31*smoothstep(.71,.81,strata);
  n=normalize(n+.88*(wt.x*P(0,-dx.y,dx.x)+wt.z*P(dz.x,-dz.y,0)+wt.y*P(dy.x,0,-dy.y)));
 }
 if(m==29||m==30){
   V stone=abs(n.y)>.62?p.xz:V(abs(n.x)>.59?p.z:p.x,p.y);
   V uv=stone*(m==30?V(.284,.36):V(.786,.781));
   P bump=norm.sample(tex,uv).rgb*2.-1.;
   float pores=noise(stone*126.),age=fbm(stone*1.66);
   c=m==30?tile.sample(tex,uv).rgb*P(1.13,.91,.86):c*(.39+1.27*tile.sample(tex,uv).r);
   c*=.64+.39*age+.23*pores;
   n=normalize(n+P(bump.x,0,-bump.y)*.71);
 }
 if(m==0||m==21||m==22||m==23){
  V grain=V(abs(n.x)>.65?p.z:p.x,p.y);
  if(abs(n.y)>.65)grain=p.xz;
  float age=fbm(p.xz*.74+p.y*.381);
  P bump;
  if(m==21){
   V uv=a.uv;
   P g=slate.sample(tex,uv).rgb;
   c*=.39+1.68*g.g+.19*age;
   bump=slateN.sample(tex,uv).xyz-.5;
  }else if(m==22){
   grain*=.28;
   P g=lime.sample(tex,grain).rgb;
   float wet=smoothstep(.52,.8,fbm(grain*V(9.,1.4)));
   c*=(.75+.7*g.r)*(.89+.17*age-.21*wet);
   bump=limeN.sample(tex,grain).xyz-.5;
  }else{
   grain=grain*.34;
   P fibres=plank.sample(tex,grain).rgb;
   c*=(.53+fibres.r+.18*age)*mix(P(1.),P(.73,.82,.71),smoothstep(.59,.8,age));
   bump=plankN.sample(tex,grain).xyz-.5;
  }
  P offset=abs(n.y)>.65?P(bump.x,0,-bump.y):abs(n.x)>.65?P(0,-bump.y,bump.x):P(bump.x,-bump.y,0);
  n=normalize(n+offset*(m==21?1.31:m==22?.67:.41));
 }
 if(m==20||m==10){
  V coord=m==20?a.uv:V(a.uv.x,a.uv.y*.046);
  P fibre=cloth.sample(tex,coord).rgb;
  P weave=clothN.sample(tex,coord).rgb*2.-1.;
  c*=.76+.41*fibre.g;
  n=normalize(n+P(weave.xy,0.)*.21);
 }
 if(u.other.z>0&&(m==8||p.y<u.other.y-.12))discard_fragment();
 float sun=shadowAt(sh,p,u,sc==0?.000115:.00048),ao=1.,spec=0.,light=0.;
 if(m==38){
   V uv=a.uv;
   V warp=uv*V(8.76,4.2);
   P yarn=cloth.sample(tex,warp).rgb;
   V weave=clothN.sample(tex,warp).xy*2.-1.;
   V grid=uv*V(178.,84.);
   V weaveAA=(1.-smoothstep(.17,.55,fwidth(grid)))*(1.-smoothstep(.02,.127,abs(fract(grid)-.5)));
   c*=.632+.707*yarn.r+.076*(weaveAA.x+weaveAA.y)+.122*(noise(uv*V(2354.,1120.))-.5);
   float x=abs(uv.x),y=uv.y;
   float central=1.-smoothstep(.003,.005,x);
   float front=1.-smoothstep(.222,.24,x);
   float pocket=abs(x-.112+.133*(y-.295));
   float weld=abs(y-.733+.43*x);
   float cord=abs(y-.04);
   float foot=1.-smoothstep(.018,.021,y);
   float patch=abs(uv.x-.063);
   float sleeve=1.-smoothstep(.0022,.004,abs(x-.211));
   float chest=1.-smoothstep(.002,.004,patch);
   float pocketZone=smoothstep(.143,.15,y)*(1.-smoothstep(.398,.405,y));
   float pzip=1.-smoothstep(.0027,.0053,pocket);
   float zip=saturate(chest*smoothstep(.54,.55,y)*(1.-smoothstep(.743,.75,y))+pzip*pocketZone);
   float seam=min(min(weld,cord),abs(x-.011)*2.);
   float seamMask=1.-smoothstep(.0008,.0032,seam);
   float lace=step(.49,fract(uv.y*178.))*(1.-smoothstep(.0004,.0014,abs(x-.0073)));
   c*=1.-.32*front*seamMask-.21*sleeve-.18*foot-.11*central+.15*lace;
   c=mix(c,P(.115,.155,.16),.86*zip);
   c+=P(.43,.197,.061)*step(patch,.0027)*step(abs(y-.724),.018);
   c*=mix(P(.71,.797,.808),P(1.),smoothstep(.031,.041,y));
   c*=mix(P(1.),P(.814,.868,.88),front*smoothstep(.73,.739,y+.43*x));
   n=normalize(n+P(weave.x,weave.y,0.)*.076);
   spec+=.077*pow(1.-saturate(abs(dot(n,D))),2.)+.059*sun*pow(saturate(dot(n,normalize(u.sun-D))),15.);
   ao*=.89+.101*n.y;
 }
 if(m==33||m==37){
   V coord=a.uv;
   // Ripstop yarns aligned with sleeve seams, resolved only when larger than a pixel.
   V clothUV=coord*V(2.4,3.8);
   P weave=cloth.sample(tex,clothUV).rgb;
   V g=coord*V(52.,82.);
   V band=abs(fract(g)-.5);
   V filter=1.-smoothstep(.15,.55,fwidth(g));
   float grid=dot(filter,1.-smoothstep(.012,.074,band));
   float yarnDetail=noise(coord*V(612.,815.));
   float sheen=pow(1.-saturate(abs(dot(n,D))),2.);
   c*=.64+weave.r*.65+.12*(yarnDetail-.5)+.086*grid;
   if(m==33){
     c*=P(.887,.917,.898);
     float along=abs(fract(coord.x-.125+.5)-.5);
     float reverse=abs(coord.x-.6875);
     float seam=min(along,reverse);
     float seamDepth=(1.-smoothstep(.002,.016,seam))*(1.-smoothstep(.005,.04,fwidth(seam)));
     c*=1.-.32*seamDepth;
     c+=.079*(1.-smoothstep(.001,.003,abs(seam-.008)))*step(.18,fract(coord.y*112.));
     c*=mix(P(1.),P(.48,.57,.60),smoothstep(.84,.898,coord.y));
   }
   spec+=.071*sheen;
   ao*=.89+.10*n.y;
 }
 if(m==36){
   float rim=pow(1.-saturate(abs(dot(n,D))),2.);
   c*=.68+.21*a.uv.x;
   spec+=.038*rim+.053*sun*pow(saturate(dot(n,normalize(u.sun-D))),15.);
 }
 if(m==34){
  float fres=pow(1.-saturate(abs(dot(n,D))),2.);
  c+=sky(reflect(D,n),u,dome)*P(.06,.091,.13)*(.5+fres);
 }
 if(m==31||m==32||m==39){
   P local=c;
   float lamb=saturate(dot(n,u.sun)*.62+.38);
   float grazing=pow(1.-saturate(abs(dot(n,D))),3.);
   float rough=.64;
   float nail=0.,skin=1.;
   if(m==31){
    V uv=a.uv;
    c=faceA.sample(tex,uv).rgb;
    rough=clamp(faceR.sample(tex,uv).g,.22,.93);
    P bump=faceN.sample(tex,uv).xyz*2.-1.;
    P tx=dfdx(p),ty=dfdy(p),sx=cross(ty,n),sy=cross(n,tx);
    V ux=dfdx(uv),uy=dfdy(uv);
    P T=sx*ux.x+sy*uy.x,B=sx*ux.y+sy*uy.y;
    n=normalize(n+(T*bump.x-B*bump.y)*rsqrt(max(1.e-16,max(dot(T,T),dot(B,B))))*.82);
    float x=abs(local.x),y=local.y;
    skin=smoothstep(.138,.52,c.r);
    float front=smoothstep(.225,.45,local.z);
    float pores=noise(uv*1973.)-.5;
    float warmth=fbm(uv*268.);
    float cheek=exp(-19.*pow(abs(x-.27),2.)-33.*pow(abs(y+.035),2.))*front;
    float jawMask=smoothstep(.14,.41,-y)*front;
    float shadow=exp(-145.*pow(abs(y-.18),2.)-52.*pow(abs(x-.206),2.))*front;
    c*=mix(P(1.16,1.16,1.12),P(1.03,.96,.904),skin);
    c*=1.+pores*.097+.096*(warmth-.52)-.113*shadow;
    c+=skin*(cheek*P(.032,-.005,-.009)-jawMask*P(.108,.076,.045)*(.45+.96*warmth));
    float beard=step(.73,noise(uv*1213.))*jawMask;
    c*=1.-beard*.18;
    float pupilSide=local.x>0.?1.:-1.;
    float eyeY=.165+.0035*pupilSide;
    V cornea=V(x-(.195-.003*pupilSide),y-eyeY);
    float flash=length(cornea-V(-.010*pupilSide,.007));
    float lashes=smoothstep(.114,.162,x)*(1.-smoothstep(.251,.304,x));
    float upper=.186+.004*pupilSide-2.9*pow(abs(x-.201),2.);
    float lower=.143+.001*pupilSide+1.8*pow(abs(x-.198),2.);
    float wet=exp(-pow(abs(y-lower)*317.,2.))*front*lashes;
    float lid=exp(-pow(abs(y-upper)*219.,2.))*front*lashes;
    float eyeOpen=smoothstep(lower-.002,lower+.004,y)*(1.-smoothstep(upper-.004,upper+.002,y))*front*lashes;
    float sclera=smoothstep(.24,.69,c.r)*eyeOpen;
    c=mix(c,P(.75,.718,.682)+P(.044,.045,.054)*saturate(n.y),sclera*.46);
    c*=1.-lid*.22;
    c+=P(.068,.056,.046)*wet;
    float orbit=exp(-116.*pow(abs(x-.201),2.)-885.*pow(abs(y-.153),2.))*front;
    float iris=(1.-smoothstep(.16,.36,c.r))*orbit;
    c+=iris*P(.062,.04,.021)*smoothstep(.145,.186,.31-y);
    float cheekPore=fbm(uv*464.);
    float ridge=exp(-200.*pow(abs(x-.064),2.)-65.*pow(abs(y+.102),2.))*front;
    float lips=exp(-54.*x*x-721.*pow(abs(y+.264+.016*cos(x*18.)),2.))*front;
    float naso=exp(-1600.*pow(abs(x-.094+.615*(y+.123)),2.)-49.*pow(abs(y+.194),2.))*front;
    c*=1.-.073*naso*(.45+a.pad.y)-.07*ridge;
    c+=P(.035,-.007,-.009)*skin*(cheekPore+.2)*(ridge+cheek);
    c*=1.+skin*.145*(cheekPore-.52);
    c+=lips*P(.012,-.011,-.019);
    c+=lips*.084*pow(saturate(dot(n,normalize(.59*u.sun-D))),9.);
    float radius=length(cornea);
    float rings=noise(V(atan2(cornea.y,cornea.x)*19.,radius*107.));
    float irisArea=eyeOpen*(1.-smoothstep(.028,.036,radius));
    float pupil=1.-smoothstep(.011,.016,radius);
    P hazel=mix(P(.117,.065,.04),P(.251,.147,.079),rings);
    hazel*=.48+.65*smoothstep(-.006,.017,-cornea.y);
    hazel=mix(hazel,P(.026,.017,.013),pupil);
    c=mix(c,hazel,.61*irisArea);
    spec+=iris*.019+.043*wet;
    c+=P(.088,.115,.127)*irisArea*smoothstep(.004,.018,cornea.y);
    c+=P(.24,.225,.188)*irisArea*exp(-pow(length(cornea-V(.014*pupilSide,-.009))*207.,2.));
    float soft=pow(saturate(dot(n,normalize(P(.36,.8,-.4)-D))),13.);
    spec+=soft*skin*(cheek*.047+ridge*.059)*(.62+.52*cheekPore);
    float peach=pow(1.-abs(dot(n,D)),2.);
    c+=P(.072,.037,.021)*peach*skin;
    c*=mix(P(.71,.55,.49),P(1.),a.pad.x);
    c*=1.-.15*exp(-168.*pow(abs(y+.517),2.))*front;
    
    c+=P(.75,.842,.884)*(1.-smoothstep(.0012,.0082,flash))*eyeOpen;
    ao=1.082-.39*smoothstep(.47,.80,-y)-.135*shadow;
    // Break the uniform highlight on the hair mass.
    float strand=sin((local.x+.62*y+.23*local.z+.17*local.x*y)*316.+noise(uv*177.)*7.);
    c*=1.+(.136*strand+.24*pores)*(1.-skin);
    spec+=.075*(1.-skin)*grazing;
   }else{
    if(m==39){
      float fingertip=1.-smoothstep(.006,.021,local.x);
      float dorsal=smoothstep(.002,.0067,local.z);
      float palm=1.-smoothstep(-.006,.002,local.z);
      float bend=saturate(a.pad.y);
      V nailuv=V((local.x-.0095)*115.,local.y*166.);
      float edge=length(nailuv);
      float edgeAA=clamp(fwidth(edge),.055,.33);
      nail=(1.-smoothstep(.945-edgeAA,.945+edgeAA,edge))*dorsal;
      float cuticle=(1.-smoothstep(.028,.16+edgeAA,abs(edge-1.04)))*dorsal;
      float whiteTip=(1.-smoothstep(.0024,.0042,local.x))*nail;
      float ridges=length(V(local.y*.89,local.x-.0095));
      float relief=sin(11002.*ridges+.54*sin(410.*local.y))*(1.-smoothstep(.00013,.00048,fwidth(ridges)));
      float fleck=noise(local.xy*1837.+local.z*421.);
      float grain=fbm(local.xy*395.+local.z*141.);
      P flesh=mix(P(.779,.57,.493),P(.866,.598,.517),palm);
      flesh+=P(.048,-.007,-.009)*fingertip+P(.044,-.026,-.028)*a.uv.y;
      flesh*=.921+.092*grain+.064*fleck+.031*relief*palm*fingertip;
      flesh*=1.-bend*(.116+.084*palm)-.14*cuticle;
      P plate=mix(P(.909,.637,.59),P(.978,.863,.749),whiteTip);
      c=mix(flesh,plate,nail*.84)*mix(P(.71,.476,.39),P(1.02,1.04,1.02),a.pad.x);
      spec+=nail*(.061+.117*pow(saturate(dot(n,normalize(u.sun-D))),24.));
      ao=1.-.031*bend;
    }else{
    nail=a.uv.x;
    float folds=a.uv.y;
    float pores=noise(local.yz*1072.+local.x*114.)-.5;
    float grain=fbm(local.xy*214.+local.z*97.);
    c=mix(P(.833,.614,.518),P(.817,.531,.441),folds);
    float crease=saturate(a.pad.y);
    float palm=smoothstep(.003,.018,-local.x);
    float wristShade=smoothstep(-.052,.005,local.y);
    float life=sin(local.z*114.+local.y*35.);
    float line=abs(local.y+.071+.31*local.z+.002*life);
    float arc=abs(local.y+.089-.21*local.z+.002*life);
    float palmLine=(1.-smoothstep(.00024,.00155,min(line,arc)))*palm;
    float pad=exp(-abs(local.x+.024)*104.)*palm;
    float pore=smoothstep(.35,.77,noise(local.zy*351.+.12*sin(local.y*31.)));
    float arch=abs(length((local.yz-V(-.027,-.05))*V(.8,1.))-.059);
    palmLine+=.84*pad*(1.-smoothstep(.0002,.0017,arch));
    c+=P(.053,.028,.022)*pad*(.45+.53*pore);
    c*=mix(P(.68,.42,.33),P(1.02,1.04,1.02),a.pad.x);
    c*=1.-.154*crease-.16*palmLine-.12*wristShade;
    c+=P(.035,.005,-.002)*(palm+folds)*grain;
    c=mix(c,P(.945,.714,.632)*(.49+.51*a.pad.x),nail*.83);
    c*=.948+.104*grain+.093*pores;
    ao=.994-.19*smoothstep(-.046,.009,local.y)-folds*.045;
    }
   }
   float peak=saturate(dot(n,normalize(u.sun-D)));
   spec+=mix(.108,.029,rough)*pow(peak,23.+47.*(1.-rough))*sun+.024*grazing+.042*nail;
   c+=P(.106,.038,.019)*skin*sun*saturate(dot(-n,u.sun))*.83;
   light=lamb*.89;
 }
 if(m==26||m==27){
   float2 uv=a.uv; P rest=c;
   c=m==26?bodyA.sample(tex,uv).rgb:bagA.sample(tex,uv).rgb;
   float rough=m==26?bodyR.sample(tex,uv).g:bagR.sample(tex,uv).g;
   P bump=(m==26?bodyN.sample(tex,uv).xyz:bagN.sample(tex,uv).xyz)*2.-1.;
   P tx=dfdx(p),ty=dfdy(p),sx=cross(ty,n),sy=cross(n,tx);
   float2 ux=dfdx(uv),uy=dfdy(uv);
   P tangent=sx*ux.x+sy*uy.x,bitangent=sx*ux.y+sy*uy.y;
   float scale=rsqrt(max(1.e-16,max(dot(tangent,tangent),dot(bitangent,bitangent))));
   n=normalize(n+(tangent*bump.x-bitangent*bump.y)*scale*.72);
   float height=p.y-u.man.y;
   if(m==26){
    float skin=smoothstep(.024,.121,c.r-c.b);
    c=mix(c*P(.941,.96,.96),c*P(1.16,1.01,.94)+P(.047,.021,.009),skin);
    c*=1.-.21*smoothstep(.63,.95,c.g);
    float jacket=(1.-skin)*smoothstep(.14,.46,c.g);
    P fabric=cloth.sample(tex,uv*31.).rgb;
    c*=mix(P(1.),P(.78,.88,.86)*(.51+fabric.r*1.14),jacket);
    c*=.945+.11*noise(uv*1972.);
    c+=skin*P(.051,.031,.01)*saturate(-dot(n,u.sun));
    ao*=.89+.15*max(0.,n.y)+.08*skin;
    float x=abs(rest.x),y=rest.y;
    if(y>.989){
     // Horizontal load creases at the belt and diagonal folds below each armhole.
     float bridge=smoothstep(.997,1.055,y);
     float fold=sin(y*57.+x*14.+2.*sin(y*10.+rest.x*15.))*.46+sin(y*97.-x*25.+2.6*sin(rest.x*24.+rest.z*6.))*.28;
     float pinch=exp(-19.*abs(x-.137))*.49+exp(-12.*abs(y-1.11))*.58;
     float dark=exp(-750.*pow(abs(x-.145),2.))*smoothstep(1.167,1.38,y);
     V loom=V(rest.x,y)*124.;
     float threads=dot(1.-smoothstep(.19,.62,fwidth(loom)),1.-smoothstep(.024,.105,abs(fract(loom)-.5)));
     float weave=cloth.sample(tex,rest.xy*V(6.,6.87)).r;
     float fuzz=noise(rest.xy*1043.);
     P dye=P(.38,.487,.552)*(.63+.73*weave+.17*(fuzz-.5)+.092*threads);
     dye*=1.+fold*(.098+.26*pinch)-.25*dark;
     dye*=mix(P(.64,.70,.70),P(1.),smoothstep(1.023,1.063,y));
     c=mix(c,dye,bridge*.78);
     n=normalize(n+P(0,fold*(.24+.42*pinch),0));
    }
    if(rest.z<-.031&&y>1.003&&y<1.567){
     float line=x+.0018*sin(33.*y);
     float width=clamp(fwidth(line),.0004,.018);
     float zip=1.-smoothstep(.004-width,.007+width,line);
     float seams=1.-smoothstep(.0008,.0027+width,abs(line-.015));
     float pocket=1.-smoothstep(.004,.006+width,abs(x-.115-.32*(y-1.153)));
     pocket*=smoothstep(1.071,1.083,y)*(1.-smoothstep(1.228,1.234,y));

     float yoke=1.-smoothstep(.0007,.002+width,abs(y-1.393+.139*x));
     float stitch=(1.-smoothstep(.0006,.0015+width,abs(line-.011)))*step(.3,fract(y*189.));
     c*=1.-.36*seams-.27*yoke+.17*stitch;
     float chestZip=(1.-smoothstep(.0022,.005+width,abs(rest.x-.08)))*smoothstep(1.30,1.31,y)*(1.-smoothstep(1.454,1.459,y));
     c*=1.-.55*chestZip;
     c+=P(.52,.198,.038)*step(abs(rest.x-.080),.004)*step(abs(y-1.437),.016);
     c*=1.-.32*smoothstep(1.474,1.57,y);
     c=mix(c,P(.122,.129,.125)+.068*step(.5,fract(y*244.)),max(zip*.87,pocket*.75));

    }
    if(y<.17){
      // Local axes of each splayed foot, in bind space. Height rolls up at the toe.
      float toe=-rest.z,side=x-.147-.29*toe,off=abs(side);
      float cap=smoothstep(.105,.18,toe);
      float tread=smoothstep(.33,.56,abs(sin(toe*163.+side*47.)));
      float border=.031+.022*cap+.006*abs(sin(toe*43.));
      float shoe=1.-smoothstep(.112,.13,y);
      float grain=noise(rest.xz*306.+y*49.);
      P upper=mix(P(.17,.14,.116),P(.402,.299,.194),.42+.5*grain);
      upper*=1.-.39*smoothstep(.031,.055,off)-.37*smoothstep(.118,.15,toe);
      upper*=.72+.28*smoothstep(.001,.006,abs(off-.035+.008*cos(toe*61.)));
      float phase=(toe+.005)*39.;
      float cord=min(abs(fract(phase+side*17.)-.5),abs(fract(phase-side*17.)-.5));
      float aa=clamp(fwidth(phase)*.36,.018,.25);
      float laces=(1.-smoothstep(.045,.126+aa,cord))*(1.-smoothstep(.022,.031,off))*smoothstep(.004,.033,toe)*(1.-smoothstep(.096,.109,toe))*smoothstep(.042,.061,y);
      upper=mix(upper,P(.81,.683,.448),laces);
      float rubber=1.-smoothstep(border-.003,border+.002,y);
      P outsole=mix(P(.091,.077,.064)*(.76+.36*tread),P(.52,.477,.393),smoothstep(.013,.018,y)*(1.-cap));
      upper=mix(upper,outsole,rubber);
      c=mix(c,upper,shoe);
      rough=mix(rough,.82,shoe);
    }
    c*=mix(1.,.948+.104*noise(uv*1650.),smoothstep(.19,.62,c.g));
   }
   ao*=.98-.24*exp(-abs(height-1.47)*25.)-.29*exp(-abs(height)*8.);
   spec+=pow(saturate(dot(n,normalize(u.sun-D))),mix(61.,12.,rough))*sun*(.14-.09*rough);
   spec+=.063*pow(1.-saturate(abs(dot(n,D))),3.);
 }
 if(m==21||m==22||m==23){
  float wet=fbm(p.xz*.85+p.y*.21);
  spec+=sun*pow(saturate(dot(reflect(D,n),u.sun)),23.)*(m==21?.42:m==22?.025:.11);
  ao=.8+.16*wet+.078*n.y;
  float stains=fbm(V(p.x*3.3+p.z*2.7,p.y*.43));
  c*=mix(P(1.04,1.02,1.),P(.59,.62,.56),.81*smoothstep(.43,.88,stains+wet*.167));
  if(m==23)c+=P(.054,.027,.014)*noise(p.xz*36.+p.y*2.);
  if(m==21)c+=P(.041,.052,.017)*smoothstep(.54,.84,wet);
 }else if(m==16){
  float edge=c.x,k=round(c.y),water=c.z;
  if(u.other.z==0&&water<0&&p.y<u.other.y-.3&&u.other.y>0&&dist<380.)discard_fragment();
  float gran=noise(p.xz*73.);
  float wear=fbm(p.xz*.59);
  float mask=1.-smoothstep(-.074,.095,edge+.07*(gran-.5));
  V gnd=p.xz*.306;
  float litter=smoothstep(.29,.64,wear);
  P earth=mix(soil.sample(tex,p.xz*.39).rgb*P(.73,.84,.64),mulch.sample(tex,gnd).rgb*P(.83,.88,.67),litter);
  P g=mulchN.sample(tex,gnd).rgb*2.-1.;
  n=normalize(n+(1.-mask)*P(g.x,0.,-g.y)*.86);
  P road=tile.sample(tex,p.xz*V(.36,.456)).rgb;
  V uv=p.xz*V(.36,.456);
  P tn=norm.sample(tex,uv).rgb*2.-1.;
  n=normalize(n+P(tn.x,0,-tn.y)*.86*mask*(k==1.?0.:1.));
  if(k==1.){
    float rim=1.-smoothstep(.046,.089,abs(edge+.36));
    float line=(1.-smoothstep(.044,.094,abs(edge+3.095)))*step(.45,fract((p.x+p.z)*.118));
    P asphalt=asphaltMap.sample(tex,p.xz*.169).rgb*P(.81,.8,.767)*(.82+.21*gran+.18*wear);
    P an=asphaltN.sample(tex,p.xz*.169).rgb*2.-1.;
    n=normalize(n+P(an.x,0.,-an.y)*.68*mask);
    road=mix(asphalt,P(.87,.86,.752),rim*.91);
    road=mix(road,P(.98,.67,.28),line*.74);
  }else if(k==4.){
    float v=fract((p.z+.28*p.x)*3.2);
    road=mix(P(.29,.176,.107),P(.547,.35,.216),smoothstep(.02,.066,v));
    road*=.92+.19*noise(V(p.x*3.,p.z*86.));
  }else if(k==5.)road*=P(1.43,.97,.76);
  else if(k==3.)road*=P(.92,.97,.94);
  else road*=P(1.26,.953,.884);
  float wet=smoothstep(.22,.62,wear);
  road*=.8+.26*wet;
  float film=smoothstep(.38,.7,fbm(p.xz*.34+.53*wear)+.18*u.view.z);
  road*=1.-.27*film;
  road+=P(.11,.138,.147)*film*pow(saturate(1.-abs(n.y*D.y)),3.);
  float mulchEdge=smoothstep(-1.32,-.02,edge+.72*(wear-.46));
  road=mix(road,earth,smoothstep(.48,.8,gran*.35+wear*.65)*mulchEdge*.76);
  if(edge> -1.65 && k!=1. && k!=4.){
    float islands=fbm(p.xz*4.68+wear)*.62+gran*.19+wear*.26;
    float moss=smoothstep(.39,.64,islands)*smoothstep(-.91,.042,edge+islands-.65);
    road=mix(road,P(.199,.262,.111)*(.47+1.18*gran),moss*.87);
  }
  float sheen=pow(saturate(dot(reflect(D,n),u.sun)),24.);
  spec=(sheen*sun*.67+(.17-.093*wet+.38*film)*pow(1.-abs(dot(n,D)),3.))*mask;
  earth*=P(.89,1.05,.95)*(.72+.56*wear);
  c=mix(earth,road,mask);
  V delta=p.xz-V(4035.2,6357.7);
  if(dot(delta,delta)<1700.){
    float along=dot(delta,normalize(V(7.9,2.7)));
    float across=abs(dot(delta,normalize(V(-2.7,7.9))));
    float weight=(1.-smoothstep(17.,20.,across))*smoothstep(-30.,-23.,along)*(1.-smoothstep(8.,12.,along));
    P court=asphaltMap.sample(tex,p.xz*.19).rgb*P(1.371,1.317,1.251)*(.84+.21*gran+.18*wear);
    c=mix(c,court,weight*smoothstep(2.42,3.56,across));
    ao=mix(ao,.92,weight);
  }
  // stone aprons at the base of the reconstructed temple and museum
  float temple=length(p.xz-V(7480.,4180.));
  if(temple<47.){
    float plinth=1.-smoothstep(29.,45.,temple);
    V stoneUV=(p.xz-V(7480.,4180.))*V(.47,.59);
    float grit=tile.sample(tex,stoneUV).r;
    float stain=fbm(p.xz*.692);
    P paving=P(.55,.53,.486)*(.38+grit*1.31)*(.65+.48*stain);
    c=mix(c,paving,plinth);
    n=normalize(n+plinth*.68*(norm.sample(tex,stoneUV).xzy*2.-1.)*P(1,0,-1));
    ao=mix(ao,1.,plinth);
  }
  c*=1.-.19*exp(-abs(edge)*1.51);
  c=mix(c,P(.126,.19,.092)*(.88+.56*wear),smoothstep(.44,1.64,edge)*.45*smoothstep(29.,45.,temple));
  c=mix(c,satellite.sample(tex,p.xz/V(15900.,10400.)).rgb*P(1.35,1.7,1.37),smoothstep(168.,622.,dist));
  ao=(.81+.19*mask)*(1.-.52*exp(-dot((p-u.man).xz,(p-u.man).xz)*5.));
  if(edge>0)ao*=.76+.24*wear;
  if(dist>100.)sun=mix(sun,.65,smoothstep(100.,310.,dist));
 }else if(m==2||m==6||m==48){
 if((m==6&&dist<mix(60.,6.,smoothstep(10.,34.,u.view.y)))||(m==2&&dist<(u.view.w==2?2.36:.62)))discard_fragment();
 if(m==48)m=6;
 F b=m==2?branch.sample(tex,a.uv):crown.sample(tex,a.uv);
 if(b.a<(m==2?.27:.36))discard_fragment();
 float l=b.r/max(.16,b.a);
 if(m==2){
 float maturity=smoothstep(.06,.91,noise(p.xz*.81+p.y*.37));
 c*=l*(.55+.58*saturate((p.y-u.man.y)*.102))*mix(P(.62,.85,.98),P(1.21,1.09,.73),maturity);
 c*=.81+.26*a.uv.x+.14*sin(p.x*3.+p.z*1.7);
 light=.36+.51*abs(dot(n,u.sun));ao=.78+.22*saturate((p.y-u.man.y)*.15);
 }else{
 V q=(a.uv-.5)*2.;
 float bend=noise(p.xz*.233+p.y*.021);
 n=normalize(P(q.x*.46+(bend-.5)*.81,1.04-q.y,q.y*.36+.44*(l-.47)));
 light=.22+.8*saturate(dot(n,u.sun));
 V wind=normalize(u.sun.xz);
 float tip=noise(p.xz*.275+V(.117,.044)*p.y);
 float lower=noise(p.xz*.275+V(.117,.044)*p.y+wind*.53);
 float rimLight=saturate((tip-lower)*1.51+.42);
 light*=.82+.32*rimLight;
 c*=mix(P(.65,.79,.87),P(1.21,1.149,.93),rimLight);
 float wave=fbm(p.xz*.047);
 float cloud=fbm(p.xz*.19+p.y*.034);
 c*=(.22+.65*l)*(1.12-.46*a.uv.y)*mix(P(.64,.8,.82),P(.93,.956,.88),wave)*(.56+.77*cloud);ao=.70;
 c*=mix(P(.74,.87,1.02),P(1.19,1.066,.87),smoothstep(.24,.7,wave));
 }
 }else if(m==3){
 V uv=p.xz*V(.306,.467);
 P tn=norm.sample(tex,uv).xyz*2.-1.;
 n=normalize(P(tn.x,1.4,-tn.y));
 c=tile.sample(tex,uv).rgb*P(1.57,1.12,1.09);
 float wet=smoothstep(.22,.62,fbm(p.xz*1.5));
 c*=.81+.22*wet;
 float glint=pow(saturate(dot(reflect(D,n),u.sun)),24.);
 spec=glint*sun*.62+(.28-.18*wet)*pow(1.-abs(dot(n,D)),3.);
 ao=(1.-.63*smoothstep(1.83,2.52,abs(p.x)))*(1.-.65*exp(-dot((p-u.man).xz,(p-u.man).xz)*5.));
 }else if(m==5){c=soil.sample(tex,p.xz*.44).rgb*P(.85,.89,.73);ao=.61;}
 else if(m==1){
 float h=a.uv.y, f=fract(h),b=abs(f-.5);
 // m1 also labels wooden raft poles which retain their longitudinal texture.
 float width=max(.001,fwidth(h));
 float patina=fbm(a.uv*V(6.,.31));
 float line=noise(a.uv*V(163.,1.34));
 float mask=noise(a.uv*V(41.,12.));
 float wax=smoothstep(.35,.72,patina+.093*mask);
 float collar=smoothstep(.462-width*.4,.495+width*.4,b)*(1.-smoothstep(.08,.51,width));
 float dark=smoothstep(.014,.028,f)*(1.-smoothstep(.03,.065,f))*(1.-smoothstep(.04,.23,width));
 c*=P(.686,.897,.808)*(.52+.39*patina+.18*line+.13*mask);
 c=mix(c,c*P(1.39,1.15,.84),wax*.79);
 c=mix(c,P(.648,.651,.406),(.41+.17*mask)*collar);
 c*=1.-.53*dark;
 float mottling=fbm(a.uv*V(12.,4.7));
 float moss=(1.-smoothstep(.71,6.3,h))*smoothstep(.49,.74,.66*mottling+.22*patina+.12*mask+.16*collar);
 c=mix(c,P(.193,.253,.098)*(.66+mask*.65),moss*.77);
 wax*=1.-.78*moss;
 c+=.07*P(.61,.74,.58)*smoothstep(.74,.87,mask)*wax;
 n=normalize(n+P(line-.5,0,mask-.5)*.084);
 spec=(.114+.19*wax)*pow(saturate(dot(reflect(D,n),u.sun)),17.)*sun;
 spec+=.034*pow(1.-saturate(abs(dot(n,D))),2.);
 ao=sc==0?.72+.28*saturate((p.y-u.man.y)*.25):1.;
 }else if(m==4){light=.64;ao=.78;}
 else if(m==7){
 float f=fbm(p.xz*.087);
 c*=.72+.69*f;
 n=normalize(n+P(f-.5,0,noise(p.xz*.14)-.5));ao=.72;}
 else if(m==8){
 if(bank.sample(tap,(p.xz+.5*10.)/V(15900.,10400.)).r>.55)discard_fragment();
 V q=p.xz;V rel=q-u.man.xz;rel=V(rel.x*cos(u.other.x)-rel.y*sin(u.other.x),rel.x*sin(u.other.x)+rel.y*cos(u.other.x));
 float wake=u.other.w*exp(-abs(abs(rel.x)-.77-max(0.,rel.y)*.188)*4.)*smoothstep(-2.,1.,rel.y)*exp(-abs(rel.y)*.21);
 float h=noise(q*V(1.,6.)+t*.86)+.54*noise(q*V(4,17)-t*1.34)-.77;
 float h2=noise(q*V(3.,4.)+t*.57)-.5;
 h+=wake*sin(length(rel)*18.-t*9.);
 V uv=a.pos.xy/u.opts.zw;uv.y=1.-uv.y;uv+=V(h2*.023,h*.052)*(.44+.56*saturate(30./dist));
 P refl=abs(p.y-u.other.y)<.8?reflection.sample(tap,uv).rgb:mix(P(.108,.32,.187),P(.6,.81,.91),.55+.45*h);
 float fresnel=.27+.70*pow(saturate(1.+D.y),4.);
 c=mix(P(.051,.31,.241)+h*.052,refl*P(.83,.96,.89),fresnel);
 c+=P(1.,.82,.54)*pow(saturate(dot(reflect(D,normalize(P(h2*.14,1.,h*.21))),u.sun)),340.)*1.74;
 c+=wake*max(0.,h)*.48;
 c*=1.-.47*exp(-dot(rel*V(.76,.4),rel*V(.76,.4)));
 }else if(m==9){
   V weave=a.uv*V(174.,62.);
   c*=.81+.16*sin(weave.y*6.283)+.22*abs(cos(weave.x*3.14159+floor(weave.y)*1.57));
   spec+=.11*sun*pow(saturate(dot(reflect(D,n),u.sun)),9.);
 }else if(m==24){
   c*=.96+.057*noise(p.xy*351.);
   light=.24+.76*saturate(dot(n,u.sun));
   spec=.063*pow(saturate(dot(reflect(D,n),u.sun)),16.);
 }
 if(u.view.z>.5){
   sun*=.075;
   if(m==16&&c.x>0.){
    float pool=smoothstep(.35,.76,fbm(p.xz*.529));
    c*=.77;
    spec+=.21*pool*pow(1.-saturate(dot(n,-D)),2.);
    spec+=.15*pow(saturate(dot(reflect(D,n),u.sun)),6.);
   }
 }
 if(m!=8){
 if(sc==0){
   float xf=smoothstep(.29,.64,fbm(p.xz*.78+p.y*.23));
   sun=mix(sun,.71*xf,smoothstep(1.7,7.,p.y-u.man.y)*.71);
   if(m==2)ao+=.2; if(m==16||m==1||m==2) sun=max(sun,.29*xf);
   if(m==1){
     ao*=.7+.51*xf;
     float speck=fbm(V(p.x*1.5+p.z*1.337,p.y*.65));
     c=mix(c,P(.298,.324,.127)*(.7+.6*xf),.44*smoothstep(.53,.73,speck));
     c+=P(.047,.079,.017)*smoothstep(.47,.67,xf)*speck;
   }
   if(m==2) c+=P(.13,.21,.035)*pow(saturate(dot(D,u.sun)),4.)*sun;
   if(m==16&&dist>10.)ao*=.83+.18*xf;
 }
 if(sc==1&&m==6){
   sun=.23+.68*sun;
   ao=.67+.11*n.y;
 }
 if(m==6){
   F occ=inner.sample(tap,(p.xz+5.)/V(15900.,10400.));
   float sunvis=u.sun.x<0.?occ.b:u.sun.y>.8?occ.a:occ.g;
   float mask=fbm(p.xz*.167+p.y*.021);
   c*=mix(P(.69,.78,.81),P(1.01,1.065,.824),mask)*(.64+.36*occ.r)*(.51+.49*sunvis);
 }
 if(sc==2&&m==6){
   sun=.47+.53*sun;
   ao=clamp(.61+.53*(1.-a.uv.y)+.12*sin(p.x*.095+p.z*.14),.41,1.08);
 }
 
 float ndl=max(light,saturate(dot(n,u.sun)));
 float rim=pow(1.-abs(dot(n,D)),3.);
 P ambient=sc==0?P(.546,.658,.788):P(.56,.623,.68);
 ambient*=.84+.16*n.y;
 if(m==31||m==32||m==39){
    P key=normalize(P(.62,.67,-.39));
    float skySide=saturate(.49+.51*dot(n,key));
    ambient+=P(.085,.041,.018)+skySide*P(.154,.100,.053)-.052;
    ambient+=.057*(1.-abs(dot(n,D)));
   }
 if(m==20||m==10||m==9||m==24||m>=26)ambient+=.078+P(.124,.116,.103)*n.y+.046*n.x;
 if(m==10)ndl=.75;
 if(m==20||m==10||m==9){
   float h=p.y-u.man.y;
   float occ=.97-.22*exp(-abs(h-1.42)*12.)-.23*exp(-abs(h-1.06)*11.);
   if(sc!=2)ao*=occ;
   c*=.956+.084*noise(p.xy*396.);
   if(m==20){
    c*=1.082;
    float peak=saturate(dot(n,normalize(u.sun-D)));
    spec+=.076*pow(peak,14.)*sun;
    ao*=.97-.16*exp(-abs(h-1.54)*18.)-.087*exp(-abs(h-.95)*12.);
   }
   spec+=.077*pow(1.-abs(dot(n,D)),3.)+.029*max(0.,n.y);
 }
 c=c*(ambient*ao+P(.997,.956,.74)*sun*(ndl*.81+.215))+P(1.,.915,.76)*(spec+.078*rim*sun);
 }
 float fog=1.-exp(-dist*(sc==0?.00195:sc==1?.00156:.00092));
 P haze=sc==0?P(.545,.736,.766):sc==1?P(.724,.863,.84):P(.78,.831,.80);
 if(sc==2){
 float mist=fbm(p.xz*.005+t*.012)*.51+.45;
 fog=1.-(1.-fog)*(1.-smoothstep(25.,190.,u.eye.y-p.y)*mist*.60*smoothstep(12.,165.,dist));
 haze=mix(P(.456,.689,.805),P(.898,.808,.714),.64*pow(max(dot(D,u.sun),0.),4.));}
 if(sc==0){
   float grove=smoothstep(10.,70.,dist);
   float valley=fbm(p.xz*.035+t*.025)*.52+.22;
   fog=1.-(1.-fog)*(1.-grove*valley*.54);
 }
 haze+=P(.142,.116,.063)*pow(saturate(dot(D,u.sun)),6.);
 P result=mix(c,haze,fog);
 if(m==2||m==6){
   float far=smoothstep(83.,474.,dist);
   result=mix(result,dot(result,P(.28,.62,.1))*P(.93,1.,.98),.14*far);
 }
 if(m==6&&dist>135.){
    P deep=woodlands(p,P(0,1,0),D,dist,u,satellite,inner,outer);
    result=mix(result,deep,smoothstep(135.,934.,dist)*.97);
 }
 if(m==16&&dist>212.){
   result=mix(result,woodlands(p,n,D,dist,u,satellite,inner,outer),smoothstep(212.,510.,dist));
 }
 if(u.view.z>.5){
   float cloud=fbm(p.xz*.011+u.opts.x*.012);
   float valley=1.-exp(-dist*(.0029+.011*cloud));
   result=mix(result*P(.903,.96,1.025),P(.694,.799,.814),valley);
 }
 return half4(half3(result),1);}
fragment half4 grade(F p[[position]],constant U &u[[buffer(1)]],texture2d<float> src[[texture(0)]],depth2d<float> dep[[texture(1)]],depth2d<float> sh[[texture(5)]]){
 V uv=p.xy/u.opts.zw;P c=src.sample(tap,uv).rgb;
 P d=ray(uv,u);
 float z=.055/max(1e-6,1.-dep.read(uint2(p.xy)));
 float jitter=hash(p.xy);
 // Depth aware contact shading. Fade distant taps and ignore depth discontinuities.
 V pixel=1./u.opts.zw;
 P lum=P(.26,.64,.1);
 P left=src.sample(tap,uv-V(pixel.x,0)).rgb,right=src.sample(tap,uv+V(pixel.x,0)).rgb;
 P above=src.sample(tap,uv-V(0,pixel.y)).rgb,below=src.sample(tap,uv+V(0,pixel.y)).rgb;
 V grad=V(dot(left-right,lum),dot(above-below,lum));
 float edge=smoothstep(.088,.44,length(grad));
 c=mix(c,(above+below+left+right)*.25,.285*edge);
 if(z<43.){
  float occ=0.;
  float span=clamp(.15*u.opts.w/z,4.,34.);
  constexpr sampler pick(filter::nearest,address::clamp_to_edge);
  for(int j=0;j<7;j++){
   float a=2.4*j+.52*jitter;
   V dv=V(cos(a),sin(a))*pixel*(1.5+span*(.073+.131*j));
   float r=2.1*z*length(dv);
   float A=z-.055/max(1e-6,1.-dep.sample(pick,uv+dv));
   float B=z-.055/max(1e-6,1.-dep.sample(pick,uv-dv));
   float sa=A*rsqrt(A*A+r*r),sb=B*rsqrt(B*B+r*r);
   occ+=saturate((sa+sb-.13)*.71)*(1.-smoothstep(.31,.86,max(abs(A),abs(B))));
  }
  c*=1.-min(.41,occ*.098)*(1.-smoothstep(16.,43.,z));
 }
 if((u.opts.y==0||u.opts.y==4)&&u.view.z<.5){
 float l=min(36.,z),v=0.;
 // One comparison per stratified volume sample. The five-tap contact
 // kernel is reserved for surfaces. Keep the integrated beam energy.
 for(int i=0;i<12;i++){
   P q=shadowPos(u.eye+d*(l*(i+jitter)/12.),u);
   float fall=smoothstep(.87,.998,max(abs(q.x),abs(q.y)));
   float visible=sh.sample_compare(cmp,q.xy*V(.5,-.5)+.5,q.z-.0001);
   v+=mix(visible,.23,fall);
 }
 v*=20./12.;
 c+=P(1.,.919,.56)*v*l*.00064*(.45+1.6*pow(saturate(dot(normalize(d),u.sun)),3.));
 }
 if(u.focus.y>.0){
   float radius=u.focus.y*min(1.,abs(z-u.focus.x)/max(.4,z)-.069)*u.opts.w*.009;
   if(radius>.74){
    constexpr sampler nearestDepth(filter::nearest,address::clamp_to_edge);
    float total=1.;P circle=c;
    int samples=u.opts.w>2000.?64:40;
    for(int k=0;k<samples;k++){
      float a=float(k)*2.39996;V pos=uv+V(cos(a),sin(a))*pixel*(radius*sqrt((float(k)+.4)/float(samples)));
      float testZ=.055/max(1e-6,1.-dep.sample(nearestDepth,pos));
      float weight=smoothstep(.061,.175,abs(testZ-u.focus.x)/max(.4,testZ));
      P sampleColor=src.sample(tap,pos).rgb;
      weight*=1.+2.*smoothstep(.61,.96,dot(sampleColor,lum));
      circle+=weight*sampleColor;total+=weight;
    }
    c=mix(c,circle/total,smoothstep(.73,2.,radius));
   }
 }
 P glow=0.;
 for(int i=0;i<12;i++){
 float a=i*2.4;V delta=V(cos(a),sin(a))*(2.+i*1.56)/u.opts.zw;
 glow+=max(src.sample(tap,uv+delta).rgb-.69,0.);
 }
 if((u.opts.y==0||u.opts.y==4)&&u.view.z<.5){
   float shaft=0;
   for(int i=0;i<10;i++){
     P point=u.eye+d*min(28.,z)*(i+jitter)*.1;
     V q=point.xz-u.sun.xz/u.sun.y*point.y;
     shaft+=smoothstep(.616,.84,noise(q*.46)*.655+noise(q*1.95)*.345);
   }
   c+=P(1.,.88,.389)*shaft*.000882*min(27.,z)*(1.-.8*smoothstep(128.,540.,z));
 }
 c+=glow*.014*(1.-.7*saturate(u.focus.y));
 // Retain cloud detail at grazing angles in the backlit glass walk.
 float backlit=smoothstep(.37,.95,dot(normalize(d),u.sun));
 float distant=smoothstep(40.,280.,z);
 c*=1.-distant*(.036+.126*backlit);
 c=mix(c,c*P(.91,.952,1.015),distant*backlit);
 c*=exp2(.59*u.focus.z);
 c=mix(c,c*P(1.09,.995,.903)+P(.03,0.,0.),smoothstep(.0,.54,.69-u.sun.y));
 c=(c-.35)*1.071+.363+P(-.007,.001,.012);
 c=mix(P(dot(c,P(.25,.65,.1))),c,1.028);
 c*=1.-.284*pow(length(uv-.5),2.);
 c=min(c,.75)+.25*(1.-exp(-max(0.,c-.75)*4.));
 if(u.view.z>.5&&u.view.y<66.){
   float streak=0.;
   for(int j=0;j<3;j++){
    float q=float(j);
    V a=p.xy*V(.087+.031*q,.009+.003*q);
    a.x+=a.y*.96;
    a.y-=u.opts.x*(14.+q*6.);
    V g=fract(a);
    float lane=hash(floor(a));
    streak+=smoothstep(.88,.97,lane)*(1.-smoothstep(.0,.069,abs(g.x-lane*.71)))*smoothstep(.25,.65,g.y)*(1.-smoothstep(.65,.97,g.y))*smoothstep(.94,2.78+q*4.,z);
   }
   c+=P(.137,.154,.184)*streak;
 }
 c+=(jitter-.5)*.007;
 return half4(half3(c),1);
}
