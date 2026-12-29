#pragma once
/* كل برامج بطاقة الرسوم. الإضاءة منقولة من لعبة المتصفح (three.js) حتى تخرج الألوان نفسها. */
static const char *S_HEAD = R"(#version 300 es
precision highp float;precision highp int;precision highp sampler2DShadow;
layout(std140) uniform Frame{mat4 VP;mat4 SMat;vec4 cam;vec4 sunD;vec4 sunC;vec4 hemS;vec4 hemG;vec4 filD;vec4 filC;vec4 fog;vec4 misc;vec4 sel;vec4 bnc;vec4 led;vec4 eS;vec4 eH;vec4 eG;vec4 opt;};
#define TIME misc.x
#define EXPO misc.y
#define NIGHT misc.z
#define SHADE misc.w
)";
/* النغمة النهائية: ACES كما في three.js، ثم ضباب الملعب */
static const char *S_FRAG = R"(
out vec4 O;uniform highp sampler2DShadow shm;
const float PI=3.14159265;
vec3 aces(vec3 c){c*=EXPO/.6;c=mat3(.59719,.076,.0284,.35458,.90834,.13383,.04823,.01566,.83777)*c;vec3 a=c*(c+.0245786)-.000090537,b=c*(.983729*c+.432951)+.238081;c=a/b;return clamp(mat3(1.60475,-.10208,-.00327,-.53108,1.10813,-.07276,-.07367,-.00605,1.07602)*c,0.,1.);}
vec3 srgb(vec3 c){return mix(c*12.92,1.055*pow(max(c,vec3(1e-5)),vec3(.41666))-.055,step(vec3(.0031308),c));}
vec4 fin(vec3 c,vec3 w,float a,float fg){float d=length(w-cam.xyz);c=mix(c,fog.rgb,smoothstep(150.,fog.w,d)*fg);return vec4(srgb(aces(c)),a);}
/* ظل ناعم: تسع قراءات، كل واحدة مخلوطة بين أربع نقاط */
float shadow(vec3 w,vec3 n){vec4 q=SMat*vec4(w+n*.035,1.);vec3 p=q.xyz*.5+.5;if(any(greaterThan(abs(q.xy),vec2(.985)))||p.z>1.)return 1.;p.z-=.0009;float s=0.,k=opt.x;for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++)s+=texture(shm,vec3(p.xy+vec2(i,j)*k,p.z));return s/9.;}
vec3 ggx(vec3 L,vec3 V,vec3 N,vec3 f0,float r){float a=r*r;vec3 H=normalize(L+V);float nl=clamp(dot(N,L),0.,1.),nv=clamp(dot(N,V),0.,1.),nh=clamp(dot(N,H),0.,1.),vh=clamp(dot(V,H),0.,1.),a2=a*a,gv=nl*sqrt(a2+(1.-a2)*nv*nv),gl=nv*sqrt(a2+(1.-a2)*nl*nl),d=nh*nh*(a2-1.)+1.;float D=a2/(PI*d*d);float fr=exp2((-5.55473*vh-6.98316)*vh);return (f0*(1.-fr)+fr)*(.5/max(gv+gl,1e-5)*D);}
vec3 hemi(vec3 N){return mix(hemG.rgb,hemS.rgb,.5*N.y+.5);}
/* ما يعكسه السطح اللامع: سماء ومدرج وعشب */
vec3 envc(vec3 d,float r){float k=.08+r*.5;vec3 c=mix(eH.rgb,eS.rgb,smoothstep(.22-k*.5,.45+k,d.y));c=mix(eG.rgb,c,smoothstep(-.02-k,.02+k,d.y));vec3 a=abs(normalize(d*vec3(1.,1.,1.2)));float l=eS.w*pow(max(0.,1.-length(vec2(a.x-.6,a.z-.55))*(2.2-r)),3.)*step(0.,d.y)*(1.-r*.7);return c+vec3(1.,.96,.88)*l;}
vec3 envb(vec3 f0,float r,float nv){vec4 q=r*vec4(-1.,-.0275,-.572,.022)+vec4(1.,.0425,1.04,-.04);float a=min(q.x*q.x,exp2(-9.28*nv))*q.x+q.y;vec2 b=vec2(-1.04,1.04)*a+q.zw;return f0*b.x+b.y;}
)";
/* ---------- اللاعب ---------- */
static const char *S_SKIN = R"(
layout(location=0) in vec3 pos;layout(location=1) in float part;layout(location=2) in vec3 nor;layout(location=3) in float ao;layout(location=4) in vec2 uv;layout(location=5) in vec4 skI;layout(location=6) in vec4 skW;layout(location=7) in vec2 u2;layout(location=8) in float mid;layout(location=9) in float cl;layout(location=10) in float pid;
uniform highp sampler2D bt;uniform float psc;
#define T(i) texelFetch(bt,ivec2(i,int(pid)),0)
mat4 bone(float b){int i=int(b+.5)*3;vec4 a=T(i),c=T(i+1),d=T(i+2);return mat4(a.x,c.x,d.x,0.,a.y,c.y,d.y,0.,a.z,c.z,d.z,0.,a.w,c.w,d.w,1.);}
mat4 skin4(){mat4 m=bone(skI.x)*skW.x;if(skW.y>0.)m+=bone(skI.y)*skW.y;if(skW.z>0.)m+=bone(skI.z)*skW.z;if(skW.w>0.)m+=bone(skI.w)*skW.w;return m;}
)";
static const char *S_PV = R"(
uniform highp sampler2D mt;uniform float fx,es[8];uniform vec3 HJ;uniform vec4 eye;uniform vec2 atlas;
out vec4 vC;out vec2 vU,vL,vD;out vec3 vNum,vN,vR;
void main(){vec3 position=pos*psc;mat4 SM=skin4();vec3 mp=position;vec3 cw=vec3(0.);vec3 N=mat3(SM)*nor;int P=int(part+.5);
vec4 e0=T(63),e1=T(64),e2=T(65),e3=T(66),e4=T(67),e5=T(68),e6=T(69),e7=T(70),e8=T(71);
#ifdef HEAD
float hw=dot(vec4(equal(skI,vec4(4.))),skW);mp=mix(mp,HJ+(mp-HJ)*e2.xyz,hw);
if(mid>.5&&fx>.5){ivec2 q=ivec2(int(mid+.5)-1,int(e0.x+.5)*8);vec3 d=vec3(0.);for(int i=0;i<4;i++){d+=(texelFetch(mt,q+ivec2(0,i),0).xyz*255.-128.)*es[i]*e6[i];d+=(texelFetch(mt,q+ivec2(0,i+4),0).xyz*255.-128.)*es[i+4]*e7[i];}mp+=d/127.;}
vC=vec4(vec3(e2.w*mix(.45,1.,ao)),P==10?0.:1.);vU=uv;vL=vec2(-1.);vNum=vec3(0.);
if(P==8){vec2 t=1./atlas,o=floor(uv/t)*t,a=o+t*(eye.xy+.003),b=o+t*(eye.xy+eye.zw-.003);vU=clamp(uv-t*vec2(sign(position.x)*e8.x*eye.z*.11,e8.y*eye.w*.1),a,b);vC.rgb=vec3(1.15*mix(.6,1.,ao));}
if(P==9)vC.rgb=vec3(mix(.25,1.,clamp((e6.y+e6.z+e6.w+e7.x*.3+e7.y+e7.w*.5-.05)*2.,0.,1.)));vD=vU;
#else
if(part<5.5)mp+=nor*e8.w;if(P==2&&e1.w>.5)mp+=nor*(.0035+.0025*uv.y);
if(cl>.01){vec3 sw=vec3(e5.x,0.,e5.y)*cl*cl;float d=dot(sw,N);if(d<0.)sw-=N*d*.85;float f=e5.w+position.y*31.+position.x*17.+position.z*13.;cw=sw+N*(cl*e5.z*(.55+.45*sin(f)));cw.y+=length(sw)*.22;N=normalize(N-vec3(.35,1.,.3)*(cl*e5.z*16.*cos(f)));}
float A=mix(.5,1.,ao);vC=vec4(e1.rgb*A,1.);vL=vec2(-1.);vNum=vec3(e0.w,0.,0.);vD=u2;vU=uv;
if(e1.w>.5&&P<3){if(P==1)vC.rgb=e4.rgb*A;else vC.rgb=mix(vec3(.9),e3.rgb,step(uv.x,.16)+step(uv.y,.42)*(1.-step(uv.x,.16)))*A;}
if(P==4){vC=vec4(vec3(A),2.);vL=uv;vU=vec2(uv.x,(e0.z+uv.y*.8)*.2);}
if(P==5){vC=vec4(vec3(A),2.);vU=vec2(uv.x,(e0.z+.82+uv.y*.08)*.2);}
if(P==6){vC=vec4(vec3(A),2.);vU=vec2(.5,(e0.z+.92+uv.y*.07)*.2);}
if(P==7)vC=vec4(e3.rgb*A,1.);
#endif
vec3 w=(SM*vec4(mp,1.)).xyz+cw;vN=N;vR=w-cam.xyz;gl_Position=VP*vec4(w,1.);})";
static const char *S_PF = R"(
uniform sampler2D skin,skinN,kit,dig,det,detN;in vec4 vC;in vec2 vU,vL,vD;in vec3 vNum,vN,vR;
vec3 bump(vec3 N,vec2 uv,vec2 m){vec3 q0=dFdx(vR),q1=dFdy(vR);vec2 a=dFdx(uv),b=dFdy(uv);vec3 p=cross(q1,N),q=cross(N,q0),t=p*a.x+q*b.x,s=p*a.y+q*b.y;float d=max(dot(t,t),dot(s,s)),k=d==0.?0.:inversesqrt(d);return normalize(t*(m.x*k)-s*(m.y*k)+N*sqrt(max(.05,1.-dot(m,m))));}
float dg(vec2 q,float n){float two=step(9.5,n);q.x=two>.5?q.x*2.:q.x*2.-.5;if(q.x<0.||q.x>=(two>.5?2.:1.)||q.y<0.||q.y>1.)return 0.;float d=two>.5?(q.x<1.?floor(n/10.):mod(n,10.)):n;return textureLod(dig,vec2((d+.04+fract(q.x)*.92)*.1,q.y),0.).r;}
void main(){vec3 N=normalize(vN);if(!gl_FrontFacing)N=-N;vec3 al,NM;
#ifdef HEAD
vec4 hh=texture(skin,vU);if(max(vC.a,hh.a)<.4)discard;if(vC.a<.5&&!gl_FrontFacing)N=-N;al=vC.rgb*hh.rgb;NM=texture(skinN,vD).rgb;N=bump(N,vD,(NM.xy*2.-1.)*.85);
#else
al=vC.rgb*pow(texture(det,vD).rgb*2.,vec3(1.6));if(vC.a>1.5)al*=texture(kit,vU).rgb;
if(vL.x>=0.&&vNum.x>.5){float n=dg((vL-vec2(.108,.27))/vec2(.142,.34),vNum.x);n=max(n,dg((vL-vec2(.61,.29))/vec2(.055,.13),vNum.x));al=mix(al,texture(kit,vec2(.985,vU.y)).rgb*vC.rgb,smoothstep(.35,.65,n));}
NM=texture(detN,vD).rgb;N=bump(N,vD,(NM.xy*2.-1.)*.9);
#endif
float r=clamp(.86-NM.z*1.25,.34,.95);vec3 w=vR+cam.xyz,V=-normalize(vR);float nl=max(dot(N,sunD.xyz),0.),sh=nl>0.?shadow(w,normalize(vN)):1.;
vec3 c=al/PI*(sunC.rgb*nl*sh+filC.rgb*max(dot(N,filD.xyz),0.)+hemi(N));c+=sunC.rgb*nl*sh*ggx(sunD.xyz,V,N,vec3(.04),r);O=fin(c,w,1.,1.);})";
static const char *S_PDV = R"(void main(){mat4 SM=skin4();gl_Position=SMat*vec4((SM*vec4(pos*psc,1.)).xyz,1.);})";
/* ---------- العشب ---------- */
static const char *S_TV = R"(out vec2 vP;void main(){vec2 q=vec2(gl_VertexID&1,gl_VertexID>>1)*2.-1.;vP=q*vec2(60.,41.);gl_Position=VP*vec4(vP.x,0.,vP.y,1.);})";
static const char *S_TF = R"(in vec2 vP;uniform sampler2D gt,tn,gl2,plight;
float bx(vec2 p,vec2 b){vec2 d=abs(p)-b;return abs(length(max(d,0.))+min(max(d.x,d.y),0.));}
float lines(vec2 P){vec2 p=abs(P);float d=bx(P,vec2(52.5,34.));if(p.y<34.)d=min(d,p.x);d=min(d,abs(length(P)-9.15));d=min(d,bx(p-vec2(44.25,0.),vec2(8.25,20.16)));d=min(d,bx(p-vec2(49.75,0.),vec2(2.75,9.16)));float s=length(p-vec2(41.5,0.));if(p.x<36.)d=min(d,abs(s-9.15));d=min(d,min(s,length(P))-.06);if(p.x<52.5&&p.y<34.)d=min(d,abs(length(p-vec2(52.5,34.))-1.));return d;}
float ledge(vec2 P){return min(38.2-abs(P.y),58.-abs(P.x));}
float bnd(float q){float a=fwidth(q)*1.2+.02,f=fract(q),b=mod(floor(q),2.);b=mix(b,1.-b,smoothstep(1.-a,1.+a,f)*.5);return f<a?mix(.5,b,smoothstep(0.,a,f)):b;}
void main(){vec2 P=vP;vec3 V=normalize(cam.xyz-vec3(P.x,0.,P.y));vec3 gx=texture(gt,P*.72).rgb;float g1=gx.r,g2=texture(gt,P.yx*.115+.37).r;
float band=bnd((P.x+52.5)/5.25);if(opt.y>1.5)band=bnd(length(P)/5.25);else if(opt.y>.5){float k=bnd((P.y+34.)/5.667);band=band+k-2.*band*k;}vec2 ln2=opt.y>1.5?normalize(P+1e-4).yx*vec2(-1.,1.):vec2(0.,1.);
float g3=texture(gl2,P*.021).r,g4=texture(gl2,P*.13+.5).r,t=band*2.-1.;vec3 gc=mix(vec3(.0372,.0925,.0163),vec3(.0418,.1015,.0177),band)*(1.+t*dot(V.xz,ln2)*.13);
gc*=.40+.74*g1+.46*g2;gc*=.80+.40*g3;gc=mix(gc,gc*vec3(1.22,1.02,.8),g4*.22);gc=mix(gc,gc*mix(vec3(.72,1.06,.8),vec3(1.5,1.02,.72),gx.g),.55);
float f1=texture(gl2,P*vec2(.34,1.35)+.13).r,f2=texture(gl2,P*vec2(.83,2.7)+.61).r,f3=texture(gl2,P.yx*vec2(.23,.31)+.29).r;gc*=.90+.20*f3;gc+=vec3(.016,.028,.004)*(smoothstep(.62,.95,f1*.5+f2*.55)*(.3+.8*g1));gc*=1.-.13*smoothstep(.55,.9,1.-(f1*.4+f2*.6));
vec2 q=abs(P)-vec2(49.6,0.);float w=exp(-dot(q*vec2(.42,.24),q*vec2(.42,.24)))*(.35+.65*g4);q=abs(P)-vec2(41.5,0.);w+=exp(-dot(q,q)*.5)*.5*g4;w+=exp(-dot(P,P)*.16)*.3*g4;w+=exp(-pow((abs(P.y)-35.1)*2.2,2.))*step(abs(P.x),53.)*.32*g3;gc=mix(gc,vec3(.105,.098,.034)*(.6+.7*g1),min(w,1.)*.42);if(abs(P.x)>54.5||abs(P.y)>36.)gc*=.82;
float ld=lines(P),aa=max(fwidth(P.x)+fwidth(P.y),.004)*.55;ld+=(g1-.5)*.013*(1.-smoothstep(.004,.02,aa));float ln=clamp((.062-ld)/aa+.5,0.,1.)*min(1.,.124/aa);gc=mix(gc,vec3(.74,.78,.72)*(.72+.42*g1),ln*.93);
vec4 pl=texture(plight,vec2(P.x/120.+.5,P.y/82.+.5));float e=max(ledge(P),0.);gc*=mix(1.,.5+.5*pl.r,SHADE)*(.72+.28*pl.g);gc*=1.-.42*exp(-e*2.6);if(NIGHT>.5){vec2 k=(abs(P)-vec2(27.,17.))*vec2(.036,.05);gc*=.90+.24*exp(-dot(k,k));gc+=led.rgb*exp(-e*.85)*(.35+gc*4.);}
vec3 gN=texture(tn,P*.72).xyz;gc*=mix(1.,.42+.72*gN.b,.75);vec3 N=normalize(vec3((gN.x*2.-1.)*.75,1.,(gN.y*2.-1.)*.75)),W=vec3(P.x,0.,P.y);
float sh=shadow(W,vec3(0.,1.,0.)),nl=max(dot(N,sunD.xyz),0.);vec3 c=gc/PI*(sunC.rgb*nl*sh+filC.rgb*max(dot(N,filD.xyz),0.)+hemi(N));
vec3 H=normalize(sunD.xyz+V);float sp=pow(max(dot(N,H),0.),22.)*(.25+g1),gz=pow(1.-max(V.y,0.),3.);c+=sunC.rgb*vec3(.75,.92,.6)*(sp*.014+gz*.006*g1)*mix(1.,pl.r,SHADE)*mix(.35,1.,sh);O=fin(c,W,1.,1.);})";
/* ---------- الملعب ---------- */
static const char *S_SV = R"(layout(location=0) in vec3 pos;layout(location=1) in vec2 uv;layout(location=2) in vec4 lit;uniform vec4 uvt;out vec2 vU;out vec2 vL;out vec3 vR;void main(){vU=uv*uvt.xy+uvt.zw;vL=vec2(dot(lit.rgb,sel.rgb),lit.a);vR=pos-cam.xyz;gl_Position=VP*vec4(pos,1.);})";
static const char *S_SF = R"(in vec2 vU,vL;in vec3 vR;uniform sampler2D map,dtl;uniform vec4 col,mat,dk;uniform float cut;/* mat: خشونة، معدنية، لمعة، ارتداد */
void main(){vec4 b=texture(map,vU);if(b.a<cut)discard;vec3 al=b.rgb*col.rgb,w=vR+cam.xyz;
#ifdef GLOW
O=fin(al,w,1.,col.a);
#else
vec3 fn=normalize(cross(dFdx(vR),dFdy(vR))),N=fn,V=-normalize(vR);float dR=1.;
if(dk.x>0.){vec3 aa=abs(fn),tx,ty;vec2 uv;if(aa.y>=aa.x&&aa.y>=aa.z){uv=w.xz;tx=vec3(1.,0.,0.);ty=vec3(0.,0.,1.);}else if(aa.x>aa.z){uv=w.zy;tx=vec3(0.,0.,1.);ty=vec3(0.,1.,0.);}else{uv=w.xy;tx=vec3(1.,0.,0.);ty=vec3(0.,1.,0.);}
vec3 d=texture(dtl,uv*dk.x).xyz;float nr=1.-smoothstep(30.,110.,length(vR));vec2 e=(d.xy*2.-1.)*dk.y*nr;N=normalize(N+tx*e.x+ty*e.y);dR=mix(1.,d.z*dk.z,nr);float g=texture(dtl,uv*.021+.3).z*.6+texture(dtl,vec2((uv.x+uv.y*(aa.y>.7?1.:0.))*.11,uv.y*.013)).z*.4;al*=1.+(g*dk.z-1.)*dk.w*2.2;}
float r=clamp(mat.x*dR,.05,1.);vec3 f0=mix(vec3(.04),al,mat.y),df=al*(1.-mat.y);float nl=max(dot(N,sunD.xyz),0.),nv=max(dot(N,V),0.);
vec3 c=df/PI*((sunC.rgb*nl+filC.rgb*max(dot(N,filD.xyz),0.))*vL.x+hemi(N)*vL.y)+al*bnc.rgb*(mat.w>1.?mat.w:vL.y);
c+=(sunC.rgb*nl*ggx(sunD.xyz,V,N,f0,r)*vL.x+envc(reflect(-V,N),r)*envb(f0,r,nv)*.5*vL.y)*mat.z;O=fin(c,w,col.a,1.);
#endif
})";
/* ---------- المتفرجون ---------- */
static const char *S_CV = R"(layout(location=0) in vec3 at;layout(location=1) in vec4 ang;layout(location=2) in vec4 lit;layout(location=3) in vec4 tint;out vec2 vU,vL;out vec3 vT,vR;out vec3 vN;
void main(){vec2 q=vec2(gl_VertexID&1,gl_VertexID>>1);float s1=ang.z,joy=sel.w,js=max(joy,step(.95,s1)*.5),tw=sin(TIME*(3.+s1*3.)+s1*50.),up=step(1.-js*1.25,fract(s1*7.3+floor(TIME*.6+s1*9.)*.37))*step(-.55,tw);vU=vec2((ang.w+q.x)/8.,1.-(1.-up+q.y)*.5);
vec3 p=vec3((q.x-.5)*1.12,(q.y-.5)*1.68+.46,0.);p.y+=up*abs(sin(TIME*(5.+s1*3.)+s1*40.))*.22*js;p.x+=sin(TIME*1.1+s1*50.)*.025;p*=ang.y;float c=cos(ang.x),s=sin(ang.x);vec3 w=at+vec3(p.x*c,p.y,-p.x*s);vN=vec3(s,0.,c);vL=vec2(dot(lit.rgb,sel.rgb),lit.a);vT=tint.rgb*tint.rgb;vR=w-cam.xyz;gl_Position=VP*vec4(w,1.);})";
static const char *S_CF = R"(in vec2 vU,vL;in vec3 vT,vR,vN;uniform sampler2D map;uniform float amb;void main(){vec4 b=texture(map,vU);if(b.a<.45)discard;vec3 al=b.rgb;float mx=max(al.r,max(al.g,al.b)),mn=min(al.r,min(al.g,al.b)),gy=(1.-smoothstep(.05,.16,(mx-mn)/(mx+.001)))*smoothstep(.12,.3,mx);al*=mix(vec3(1.),vT*1.25,gy)*1.15*amb;vec3 N=normalize(vN);vec3 c=al/PI*((sunC.rgb*max(dot(N,sunD.xyz),0.)+filC.rgb*max(dot(N,filD.xyz),0.))*vL.x+hemi(N)*vL.y);O=fin(c,vR+cam.xyz,1.,1.);})";
/* ---------- القوائم والشباك والأعلام واللوحات والكرة ---------- */
static const char *S_OV = R"(layout(location=0) in vec3 pos;layout(location=1) in vec3 nor;layout(location=2) in vec2 uv;uniform mat4 M;uniform vec4 uvt;uniform float wav;out vec3 vN,vR;out vec2 vU;
void main(){vec3 p=pos;if(wav>0.){float f=(uv.x)*.45;p.z+=sin(f*11.-TIME*6.)*.06*f/.45;p.y+=sin(f*7.-TIME*4.)*.02*f/.45;}vec4 w=M*vec4(p,1.);vN=mat3(M)*nor;vR=w.xyz-cam.xyz;vU=uv*uvt.xy+uvt.zw;
#ifdef DEPTH
gl_Position=SMat*w;
#else
gl_Position=VP*w;
#endif
})";
static const char *S_OF = R"(in vec3 vN,vR;in vec2 vU;uniform sampler2D map,nmap;uniform vec4 col,mat;uniform int kind;/* 0 معدن، 1 شبكة، 2 علم، 3 لوحة، 4 كرة */
void main(){vec3 N=normalize(vN),V=-normalize(vR),w=vR+cam.xyz;if(!gl_FrontFacing)N=-N;vec4 b=texture(map,vU);vec3 al=col.rgb;float a=1.,r=mat.x,ex=1.;
if(kind==3){O=fin(b.rgb*col.rgb,w,1.,1.);return;}if(kind==1){a=b.a*col.a;if(a<.02)discard;al*=b.rgb;}
if(kind==4){al*=b.rgb;vec3 bn=texture(nmap,vU).xyz;r=bn.z;vec2 m=(bn.xy*2.-1.)*.85;vec3 q0=dFdx(vR),q1=dFdy(vR);vec2 A=dFdx(vU),B=dFdy(vU);vec3 p=cross(q1,N),q=cross(N,q0),t=p*A.x+q*B.x,s=p*A.y+q*B.y;float d=max(dot(t,t),dot(s,s)),k=d==0.?0.:inversesqrt(d);N=normalize(t*(m.x*k)-s*(m.y*k)+N*sqrt(max(.05,1.-dot(m,m))));ex=.55+.45*smoothstep(-.9,.5,N.y);}
vec3 f0=mix(vec3(.04),al,mat.y);float nl=max(dot(N,sunD.xyz),0.),nv=max(dot(N,V),0.),sh=kind==1?1.:shadow(w,normalize(vN));vec3 c=al*(1.-mat.y)/PI*(sunC.rgb*nl*sh+filC.rgb*max(dot(N,filD.xyz),0.)+hemi(N));if(kind!=1)c+=sunC.rgb*nl*sh*ggx(sunD.xyz,V,N,f0,r)+envc(reflect(-V,N),r)*envb(f0,r,nv)*mat.z;O=fin(c*ex,w,a,1.);})";
/* ---------- السماء، وظلال التلامس والحلقات، وهالات الكشافات ---------- */
static const char *S_KV = R"(out vec2 vQ;void main(){vQ=vec2(gl_VertexID==1?3.:-1.,gl_VertexID==2?3.:-1.);gl_Position=vec4(vQ,1.,1.);})";
static const char *S_KF = R"(in vec2 vQ;uniform sampler2D map;uniform vec3 rx,ry,rz;void main(){vec3 d=normalize(rx*vQ.x+ry*vQ.y-rz),o=cam.xyz;float b=dot(o,d);vec3 p=o+d*(-b+sqrt(b*b-dot(o,o)+102400.));p/=320.;O=vec4(srgb(aces(textureLod(map,vec2(atan(p.z,p.x)*.1591549+.5,acos(clamp(p.y,-1.,1.))*.3183099),0.).rgb)),1.);})";
static const char *S_BV = R"(layout(location=0) in vec4 at;layout(location=1) in vec4 col;out vec2 q;out vec4 vC;flat out float k;uniform vec3 rx,ry;void main(){q=vec2(gl_VertexID&1,gl_VertexID>>1)*2.-1.;vC=col;k=0.;vec3 w;if(at.w<0.){w=at.xyz+(rx*q.x-ry*-q.y)*-at.w*.5;k=1.;}else w=at.xyz+vec3(q.x,0.,q.y)*at.w;if(col.a>1.5)k=2.;gl_Position=VP*vec4(w,1.);})";
static const char *S_BF = R"(in vec2 q;in vec4 vC;flat in float k;void main(){float d=length(q);if(k>1.5){float r=smoothstep(.78,.82,d)*(1.-smoothstep(.96,1.,d));O=vec4(vC.rgb,r*(vC.a-2.));return;}if(k>.5){float a=max(0.,1.-d);float h=a*a*(.35+.65*smoothstep(.75,1.,a));O=vec4(vC.rgb*h*vC.a,0.);return;}float a=d<.5?mix(.7,.25,d*2.):mix(.25,0.,d*2.-1.);if(d>1.)a=0.;O=vec4(vC.rgb,a*vC.a);})";
/* ---------- ما بعد الرسم: توهج، ثم الصورة النهائية ---------- */
static const char *S_QV = R"(#version 300 es
out vec2 vU;void main(){vec2 q=vec2(gl_VertexID==1?3.:-1.,gl_VertexID==2?3.:-1.);vU=q*.5+.5;gl_Position=vec4(q,0.,1.);})";
static const char *S_PICK = R"(#version 300 es
precision mediump float;in vec2 vU;out vec4 O;uniform sampler2D src;uniform vec2 px;void main(){vec3 c=vec3(0.);for(int i=0;i<4;i++){vec3 s=texture(src,vU+px*(vec2(i&1,i>>1)*2.-1.)).rgb;c+=s*smoothstep(.80,1.,max(s.r,max(s.g,s.b)));}O=vec4(c*.25,1.);})";
static const char *S_BLUR = R"(#version 300 es
precision mediump float;in vec2 vU;out vec4 O;uniform sampler2D src;uniform vec2 px;void main(){vec3 c=texture(src,vU).rgb*.227;c+=(texture(src,vU+px*1.385).rgb+texture(src,vU-px*1.385).rgb)*.316;c+=(texture(src,vU+px*3.231).rgb+texture(src,vU-px*3.231).rgb)*.0703;O=vec4(c,1.);})";
static const char *S_LAST = R"(#version 300 es
precision highp float;in vec2 vU;out vec4 O;uniform sampler2D src,blo;uniform float amt;uniform vec2 px;void main(){vec3 c=texture(src,vU).rgb;vec3 n=texture(src,vU+vec2(px.x,0.)).rgb+texture(src,vU-vec2(px.x,0.)).rgb+texture(src,vU+vec2(0.,px.y)).rgb+texture(src,vU-vec2(0.,px.y)).rgb;c=clamp(c+(c-n*.25)*.22,0.,1.);vec2 q=vU-.5;c=c*(1.-.2*smoothstep(.16,.62,dot(q,q)*1.25))+texture(blo,vU).rgb*amt;c+=(fract(52.9829189*fract(dot(gl_FragCoord.xy,vec2(.06711056,.00583715))))-.5)/255.;O=vec4(c,1.);})";
/* ---------- الواجهة ---------- */
static const char *S_UV = R"(#version 300 es
layout(location=0) in vec2 p;layout(location=1) in vec2 t;layout(location=2) in vec4 c;layout(location=3) in vec4 b;uniform vec2 scr;out vec2 vT;out vec4 vC;out vec4 vB;void main(){vT=t;vC=c;vB=b;gl_Position=vec4(p/scr*2.-1.,0.,1.);gl_Position.y*=-1.;})";
static const char *S_UF = R"(#version 300 es
precision highp float;in vec2 vT;in vec4 vC,vB;out vec4 O;uniform sampler2D ui;void main(){float a;if(vB.w>.5){vec2 d=abs(vT)-vB.xy+vB.z;a=clamp(.5-(length(max(d,0.))+min(max(d.x,d.y),0.)-vB.z),0.,1.);}else a=texture(ui,vT).a;O=vec4(vC.rgb,vC.a*a);})";
