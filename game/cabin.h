void cabin(P anchor,float tm,int red){
 P iron=C(0x302d28),glass=C(0x335259),trim=C(red?0xa82318:0xe9a931);
 P floor=anchor-Y*3.94+across*(.033*sin(tm));
 auto point=[&](float x,float z,float y){return floor+across*x+rail*z+Y*y;};
 auto part=[&](P mid,float x,float y,float z,P col){box(mid,across*x,Y*y,rail*z,col);};
 // Rounded eight-panel body. Open view through the windows.
 float levels[]={0,.115,.26,.705,.775,1.04,1.95,2.025,2.14,2.22};
 float sizes[]={.69,.75,.817,.91,.92,.946,.861,.858,.815,.696};
 P colors[]={iron,trim,trim,iron,glass,glass,iron,trim,trim};
 auto rim=[&](int i,int j){
   float a=tau*i/32, x=cos(a),y=sin(a),r=sizes[j];
   auto q=[](float v){return copysignf(powf(abs(v),.52),v);};
   return point(q(x)*r,q(y)*r,levels[j]);
 };
 for(int i=0;i<32;i++){
   for(int j:{0,1,2,3,6,7,8}){
    quad(rim(i,j),rim(i,j+1),rim(i+1,j+1),rim(i+1,j),colors[j]);
   }
   for(int j:{4,5}){
    if(i%8==4||i%16==0)bar(rim(i,j),rim(i,j+1),i%8==4?.064:.023,i%8==4?trim:iron);
   }
   for(int j:{4,5,6})bar(rim(i,j),rim(i+1,j),j==5?.019:.028,iron);
 }
 part(floor+Y*.018,.616,.055,.616,iron);
 part(floor+Y*2.16,.65,.063,.65,iron);
 for(int i:{-1,1}){
   part(point(0,.622*i,.45),.582,.069,.17,glass);
   part(point(.881*i,0,.54),.014,.016,.43,C(0xffedb5));
   for(int k:{-1,1})bar(point(.915*i,.44*k,.765),point(.829*i,.408*k,1.96),.014,iron);
 }
 part(floor+Y*2.22,.55,.033,.55,iron);
 bar(floor+Y*2.25,anchor-across*.4-Y*.87,.069,iron);
 bar(anchor-across*.4-Y*.87,anchor-Y*.08,.069,iron);
 part(anchor,.118,.10,.26,iron);
 for(int i:{-1,1})tube(anchor+rail*(.204*i)-across*.084,anchor+rail*(.204*i)+across*.084,.139,.139,iron,14);
}
