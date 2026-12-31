#pragma once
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
if(P==4){vC=vec4(vec3(A),2.);vL=uv;vU=vec2(uv.x,(e0.z+uv.y*.8)/6.);}
if(P==5){vC=vec4(vec3(A),2.);vU=vec2(uv.x,(e0.z+.82+uv.y*.08)/6.);}
if(P==6){vC=vec4(vec3(A),2.);vU=vec2(.5,(e0.z+.92+uv.y*.07)/6.);}
if(P==7){vC=vec4(e3.rgb*A,1.);vNum.y=1.;}
#endif
vec3 w=(SM*vec4(mp,1.)).xyz+cw;vN=N;vR=w-cam.xyz;gl_Position=VP*vec4(w,1.);})";
static const char *S_PF = R"(
uniform sampler2D skin,skinN,kit,dig,det,detN;in vec4 vC;in vec2 vU,vL,vD;in vec3 vNum,vN,vR;
vec3 bump(vec3 N,vec2 uv,vec2 m){vec3 q0=dFdx(vR),q1=dFdy(vR);vec2 a=dFdx(uv),b=dFdy(uv);vec3 p=cross(q1,N),q=cross(N,q0),t=p*a.x+q*b.x,s=p*a.y+q*b.y;float d=max(dot(t,t),dot(s,s)),k=d==0.?0.:inversesqrt(d);return normalize(t*(m.x*k)-s*(m.y*k)+N*sqrt(max(.05,1.-dot(m,m))));}
highp vec2 dU,dV;float two10(float n){return step(9.5,n)+1.;}
float dg(vec2 q,float n,vec2 s){n=floor(n+.5);/* بلا هذا يصل الرقم 10 أحياناً 9.9999 فيقلب البكسل إلى رقم آخر. خريطة مسافات: عرض الحافة بكسل واحد على الشاشة مهما كان البعد */vec2 px=vec2(two10(n)*188./s.x,256./s.y);float e=max(length(dU*px),length(dV*px));float two=step(9.5,n);q.x=two>.5?q.x*2.:q.x*2.-.5;if(q.x<0.||q.x>=(two>.5?2.:1.)||q.y<0.||q.y>1.)return 0.;float d=two>.5?(q.x<1.?floor(n/10.):mod(n,10.)):n;float r=textureLod(dig,vec2((d+.04+fract(q.x)*.92)*.1,q.y),clamp(log2(e)-.5,0.,4.)).r,w=clamp(e*.02,.012,.4);return smoothstep(.5-w,.5+w,r);}
void main(){vec3 N=normalize(vN);if(!gl_FrontFacing)N=-N;vec3 al,NM;
#ifdef HEAD
vec4 hh=texture(skin,vU);if(max(vC.a,hh.a)<.4)discard;if(vC.a<.5&&!gl_FrontFacing)N=-N;al=vC.rgb*hh.rgb;NM=texture(skinN,vD).rgb;N=bump(N,vD,(NM.xy*2.-1.)*.85);
#else
al=vC.rgb*pow(texture(det,vD).rgb*2.,vec3(1.6));if(vC.a>1.5)al*=texture(kit,vU).rgb;
dU=dFdx(vL);dV=dFdy(vL);if(vL.x>=0.&&vNum.x>.5){float n=dg((vL-vec2(.108,.27))/vec2(.142,.34),vNum.x,vec2(.142,.34));n=max(n,dg((vL-vec2(.61,.29))/vec2(.055,.13),vNum.x,vec2(.055,.13)));al=mix(al,texture(kit,vec2(.985,vU.y)).rgb*vC.rgb,n);}
NM=texture(detN,vD).rgb;N=bump(N,vD,(NM.xy*2.-1.)*.9);
#endif
vec3 w=vR+cam.xyz;/* ملامسة الأرض: نصال العشب أمام الحذاء، وظلمة خفيفة قربها */ if(w.y<.3){float u=(w.x*1.31+w.z*.93)*95.,i=floor(u),hh=fract(sin(i*12.9898)*43758.5),fw=fwidth(u),bl=(.014+.034*hh)*(1.-abs(fract(u)*2.-1.)*.8);bl=mix(bl,.016,smoothstep(.5,1.2,fw));al=mix(al,vec3(.036,.09,.016)*(.7+.8*hh),(1.-smoothstep(bl-.004,bl+.004,w.y))*.92);al*=mix(.62,1.,smoothstep(.0,.3,w.y));}float r=clamp(.86-NM.z*1.25,.34,.95);
#ifndef HEAD
r=mix(r,.3,vNum.y);/* حذاء لامع */
#endif
r*=1.-.35*opt.z;al*=1.-.18*opt.z;/* مبلل: أغمق وألمع */vec3 V=-normalize(vR);float nl=max(dot(N,sunD.xyz),0.),sh=nl>0.?shadow(w,normalize(vN)):1.;
vec3 c=al/PI*(sunC.rgb*nl*sh+filC.rgb*max(dot(N,filD.xyz),0.)+skyl(N));c+=sunC.rgb*nl*sh*ggx(sunD.xyz,V,N,vec3(.04),r);if(gfx.w>.5)c+=envc(reflect(-V,N),r)*envb(vec3(.04),r,max(dot(N,V),0.))*(.35+.4*clamp(N.y+.5,0.,1.));O=fin(c,w,1.,1.);O.a=0.;})";
static const char *S_PDV = R"(void main(){mat4 SM=skin4();gl_Position=SMat*vec4((SM*vec4(pos*psc,1.)).xyz,1.);})";
