const {createCanvas}=require('@napi-rs/canvas'),fs=require('fs');
let n=7824;function r(a,b){n=(Math.imul(n,1664525)+1013904223)>>>0;return a+(b-a)*n/4294967296}
let c=createCanvas(1024,1024),g=c.getContext('2d')
function color(v){v=Math.min(255,Math.max(1,v|0));return 'rgb('+[v,v,v].join(',')+')'}
function leaf(x,y,a,l,w,v){
 g.save();g.translate(x,y);g.rotate(a);let b=r(-.1,.37)*l;
 let h=g.createLinearGradient(0,0,l,b);h.addColorStop(0,color(.58*v));h.addColorStop(.42,color(1.05*v));h.addColorStop(1,color(v*.85))
 g.beginPath();g.moveTo(0,0);g.bezierCurveTo(.26*l,-w*1.41,.7*l,.42*b-w*.48,l,b);g.bezierCurveTo(.73*l,b*.44+w,.27*l,w*1.22,0,0);
 g.fillStyle=h;g.fill();if(l>36){g.beginPath();g.moveTo(0,0);g.bezierCurveTo(.38*l,0,.68*l,b*.32,l,b);g.lineWidth=Math.max(.6,w*.12);g.strokeStyle=color(v*1.35);g.stroke()}g.restore()
}
function spray(x,y,a,L,w,k,v,curve){
 let ox=x,oy=y;
 for(let j=1;j<=10;j++){
 let t=j/10,phi=a+curve*t;
 let nx=ox+Math.cos(phi)*L*.1,ny=oy+Math.sin(phi)*L*.1
 g.beginPath();g.moveTo(ox,oy);g.lineTo(nx,ny);g.lineWidth=w*(1-.83*t);g.strokeStyle=color(v*.58);g.stroke()
 if(j>=2){
 let side=j%2==0?1:-1;
 if(k>0) spray(nx,ny,phi+side*r(.27,1.14),L*r(.27,.5)*(1-t*.37),w*.42,k-1,v*r(.75,1.21),r(.09,.82))
 else {let l=r(.51,1.13)*L;leaf(nx,ny,phi+r(.16,.88)*side,l,l*r(.061,.108),v*r(.76,1.26))}
 }ox=nx;oy=ny}
}
spray(13,700,-.84,696,8,2,223,.98)
spray(48,669,-.19,526,6,2,189,.43)
fs.writeFileSync('assets/bough.png',c.toBuffer('image/png'))
g.clearRect(0,0,1024,1024)
// Numerous bent branchlets with different leaders, grouped by the height of the spray.
for(let j=0;j<57;j++){
 let side=j%2?1:-1, t=j/57;
 let a=-1.57+side*r(.38,1.34)*(1-t*.4);
 let d=r(160,414)*(1-t*.32);
 let x=485+Math.cos(a)*d+r(-35,35),y=788-t*463+Math.sin(a)*d+r(-48,44)
 let v=92+113*t+r(-29,28);
 for(let i=0;i<16;i++){
   let x1=x+r(-65,65),y1=y+r(-72,58)
   let base=v*r(.78,1.21)
   for(let z=0;z<11;z++){
    let ang=a+r(-1.73,1.73),len=r(29,109)
    leaf(x1,y1,ang,len,r(.08,.174)*len,base*r(.81,1.23))
   }
 }
}
fs.writeFileSync('assets/crown.png',c.toBuffer('image/png'))
