// Relief lions framing the entrance. Front is local +X as in K03_218.
void guardian(P plinth,float flip){
 P red=C(0x995137),rust=C(0x733727),r=Z*flip;
 auto at=[&](float f,float y,float side=0.f){return plinth+X*f+Y*y+r*side;};
 box(at(0,.15),X*.42,Y*.22,Z*.392,rust,29);
 box(at(0,.417),X*.362,Y*.097,Z*.32,red,29);
 box(at(0,.53),X*.413,Y*.049,Z*.371,red,29);
 auto oval=[&](P center,P radius,P col,int seg=10){
  auto node=[&](int i,int j){
   float b=PI*(j/7.f-.5f);
   P v=dir(i*tau/seg)*cosf(b)+Y*sinf(b);
   return Vertex{center+radius*v,unit(v/radius),F{col.x,col.y,col.z,29}};
  };
  for(int j=0;j<7;j++)for(int i=0;i<seg;i++){
   auto a=node(i,j),b=node(i+1,j),c=node(i+1,j+1),d=node(i,j+1);
   vertices.insert(vertices.end(),{a,b,c,a,c,d});
  }
 };
 oval(at(-.095,.84),P{.294,.282,.242},rust);
 oval(at(0,1.022),P{.233,.392,.218},red,16);
 for(float s:{-1.f,1.f}){
  oval(at(-.106,.788,s*.173),P{.193,.213,.136},red);
  oval(at(.182,.84,s*.161),P{.082,.27,.078},red);
  oval(at(.227,.627,s*.161),P{.112,.072,.097},red);
  for(int i=-1;i<2;i++)oval(at(.319,.618,s*.161+.046*i),P{.038,.047,.03},rust,7);
 }
 oval(at(.1,1.405),P{.246,.253,.251},red,16);
 for(int i=0;i<17;i++){
   float b=tau*i/17;
   oval(at(-.006,1.427+.233*cosf(b),.239*sinf(b)),P{.112,.083,.086},rust*.89,9);
   oval(at(.074,1.427+.233*cosf(b),.239*sinf(b)),P{.064,.057,.058},red,8);
 }
 oval(at(.31,1.332),P{.085,.076,.157},rust*.42);
 oval(at(.305,1.277),P{.085,.043,.144},red);
 for(float s:{-1.f,1.f}){
  oval(at(.32,1.395,s*.079),P{.089,.066,.094},red);
  oval(at(.31,1.493,s*.103),P{.041,.039,.037},rust*.57);
  oval(at(.271,1.549,s*.12),P{.077,.039,.09},red);
  oval(at(.108,1.597,s*.183),P{.108,.088,.081},red);
  tube(at(.356,1.369,s*.094),at(.361,1.307,s*.094),.023,.008,red,7,29);
 }
 oval(at(.365,1.428),P{.056,.042,.075},rust*.78);
 oval(at(.247,.81),P{.115,.115,.115},rust);
}
