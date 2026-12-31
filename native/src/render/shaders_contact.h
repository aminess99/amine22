#pragma once
/* ---------- ظلال التلامس (AO) وظلال الكشافات: محسوبة من مفاصل اللاعب نفسها، فتتبع كل حركة ----------
   ar: رقم اللاعب، ثم النوع: ‎-1 ظلمة التلامس، 0..2 ظل كشاف من جهة أخرى */
static const char *S_AV = R"(layout(location=0) in vec2 ar;uniform highp sampler2D bt;uniform vec4 J[11];uniform vec3 ld[3];out vec2 q;flat out vec4 S[11];flat out float kind;
vec3 joint(int i){int b=int(J[i].w+.5)*3,p=int(ar.x+.5);vec4 h=vec4(J[i].xyz,1.);return vec3(dot(texelFetch(bt,ivec2(b,p),0),h),dot(texelFetch(bt,ivec2(b+1,p),0),h),dot(texelFetch(bt,ivec2(b+2,p),0),h));}
void main(){vec3 P[11];vec2 c=vec2(0.);for(int i=0;i<11;i++){P[i]=joint(i);if(i<6)c+=P[i].xz/6.;}vec2 cr=vec2(gl_VertexID&1,gl_VertexID>>1)*2.-1.,at;kind=ar.y;
if(ar.y<0.){for(int i=0;i<11;i++)S[i]=vec4(P[i].x-c.x,P[i].y,P[i].z-c.y,0.);q=cr*1.15;at=c+q;}
else{vec3 L=ld[int(ar.y+.5)];vec2 u=normalize(L.xz),v=vec2(-u.y,u.x),lo=vec2(9.),hi=vec2(-9.);for(int i=0;i<11;i++){vec2 g=P[i].xz-L.xz/L.y*P[i].y-c,e=vec2(dot(g,u),dot(g,v));float r=.2+P[i].y*.09;lo=min(lo,e-r);hi=max(hi,e+r);S[i]=vec4(e.x,P[i].y,e.y,0.);}q=mix(lo,hi,cr*.5+.5);at=c+u*q.x+v*q.y;}
gl_Position=VP*vec4(at.x,.016,at.y,1.);})";
static const char *S_AF = R"(in vec2 q;flat in vec4 S[11];flat in float kind;uniform float amt;
const float R[11]=float[11](.085,.085,.15,.085,.085,.19,.12,.06,.05,.06,.05);
float seg(int a,int b){vec2 A=S[a].xz,B=S[b].xz-A,p=q-A;float h=clamp(dot(p,B)/(dot(B,B)+1e-5),0.,1.),y=mix(S[a].y,S[b].y,h),r=mix(R[a],R[b],h),w=.02+y*.075;return (1.-smoothstep(r-w*.6,r+w,length(p-B*h)))*r/(r+w*.35);}
void main(){if(kind<0.){float o=1.;for(int i=0;i<7;i++){vec3 d=vec3(S[i].x-q.x,max(S[i].y,R[i]*.7),S[i].z-q.y);float l=dot(d,d);o*=1.-min(.8,R[i]*R[i]*d.y/(l*sqrt(l))*(i==0||i==3?1.5:1.05));}
O=vec4(0.,0.,0.,(1.-o)*.68*smoothstep(1.15,.7,length(q)));return;}
float a=seg(0,1);a=max(a,seg(1,2));a=max(a,seg(3,4));a=max(a,seg(4,2));a=max(a,seg(2,5));a=max(a,seg(5,6));a=max(a,seg(5,7));a=max(a,seg(7,8));a=max(a,seg(5,9));a=max(a,seg(9,10));O=vec4(0.,0.,0.,a*amt);})";
