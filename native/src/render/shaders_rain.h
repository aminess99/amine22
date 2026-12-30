#pragma once
static const char *S_RV = R"(uniform vec3 rx;uniform float wd;out float a;
vec3 h3(float n){return fract(sin(vec3(n*12.9898,n*78.233+1.7,n*39.425+4.1))*vec3(43758.55,22578.15,19642.35));}
void main(){float e=float(gl_VertexID>>1),s=float(gl_VertexID&1)-.5;vec3 B=vec3(44.,20.,44.),o=cam.xyz,p=h3(float(gl_InstanceID)+1.)*B;p.y-=TIME*19.;p.x+=TIME*1.6;p=mod(p-o,B)-B*.5+o;p.y+=e*.62;p.x-=e*.052;float d=distance(p,o);p+=rx*s*max(.0045,wd*d);a=(1.-e*.8)*smoothstep(1.5,5.,d)*smoothstep(30.,12.,d);if(p.y<0.)a=0.;gl_Position=VP*vec4(p,1.);})";
static const char *S_RF = R"(in float a;out vec4 O;void main(){O=vec4(.86,.91,1.,a*.40);})";
static const char *S_DV = R"(uniform vec2 o;uniform float px;out float a;
void main(){float n=float(gl_VertexID)+1.;vec3 r=fract(sin(vec3(n*12.9898,n*78.233+1.7,n*39.425+4.1))*vec3(43758.55,22578.15,19642.35));float t=TIME*2.6+r.y*17.,f=fract(t),s=floor(t);vec2 p=fract(r.xz+vec2(s*.377,s*.619))*vec2(64.,44.)-vec2(32.,22.)+o;a=1.-f;gl_Position=VP*vec4(p.x,.05+f*.1,p.y,1.);gl_PointSize=clamp(70./gl_Position.w*(.5+f),1.,5.)*max(px,1.);})";
static const char *S_DF = R"(in float a;out vec4 O;void main(){float d=length(gl_PointCoord-.5);if(d>.5)discard;O=vec4(.8,.88,1.,a*.34);})";
