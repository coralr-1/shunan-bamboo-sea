const {createCanvas}=require('@napi-rs/canvas'),fs=require('fs');
const c=createCanvas(1024,1024),g=c.getContext('2d');
const gradient=g.createLinearGradient(0,0,350,930);gradient.addColorStop(0,'#1d7771');gradient.addColorStop(.64,'#bee9ae');gradient.addColorStop(1,'#064141');
g.beginPath();g.roundRect(44,44,936,936,217);g.clip();g.fillStyle=gradient;g.fillRect(0,0,1024,1024);
g.fillStyle='#ffdc8a';g.beginPath();g.arc(616,424,230,0,Math.PI*2);g.fill();
for(let i=0;i<4;i++){g.fillStyle=['#7eb18a','#438679','#185c56','#083e3d'][i];g.beginPath();g.moveTo(-2,1024);for(let x=0;x<=1032;x+=4)g.lineTo(x,556+i*96+65*Math.sin(x*.006+i*2.7)+17*Math.cos(x*.023+i*.95)+4*Math.cos(x*7));g.lineTo(1025,1025);g.fill()}
g.fillStyle='#113c37';g.fillRect(610,246,12,105);
g.beginPath();g.moveTo(615,308);g.quadraticCurveTo(538,394,467,368);g.quadraticCurveTo(505,411,615,410);g.quadraticCurveTo(733,411,763,368);g.quadraticCurveTo(697,394,615,308);g.fill();
for(let i=0;i<7;i++){
 const y=397+i*43,w=97+3*i;
 g.fillRect(616-w,y,2*w,46);
 g.fillStyle='#f3c374';for(let j=-2;j<3;j++)g.fillRect(616+j*(w/2.65)-10,y+9,20,20);
 g.fillStyle='#113c37';g.fillRect(596-w,y+34,2*w+40,11);
}
g.fillStyle='#0a3835';g.rotate(-.16);
for(let j=-1;j<5;j++)g.fillRect(99,154*j,52,145);
g.rotate(.16);
function line(x,y,r,width,l){g.save();g.translate(x,y);g.rotate(r);g.beginPath();g.moveTo(0,0);g.quadraticCurveTo(l*.48,-width,l,30);g.quadraticCurveTo(l*.45,width,0,0);g.fill();g.restore()}
for(let [x,y,a,l] of [[121,272,-.54,243],[221,217,-.18,205],[209,234,.27,193],[202,235,.81,272],[170,270,1.27,248],[332,213,.62,177],[844,759,-.35,203],[854,751,-.08,211],[874,743,-1.23,234],[843,747,-2.61,150],[850,744,-1.78,171]])line(x,y,a,34,l)
fs.mkdirSync("Icon.iconset",{recursive:true});
for(let n of [16,32,128,256,512])for(let s of [1,2]){
 let out=createCanvas(n*s,n*s);let ctx=out.getContext('2d');ctx.imageSmoothingQuality='high';ctx.drawImage(c,0,0,n*s,n*s);
 fs.writeFileSync('Icon.iconset/icon_'+n+'x'+n+(s==2?'@2x':'')+'.png',out.toBuffer('image/png'));
}
