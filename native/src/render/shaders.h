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
