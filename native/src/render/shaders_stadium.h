#pragma once
/* ---------- العشب ---------- */
static const char *S_TV = R"(out vec2 vP;void main(){vec2 q=vec2(gl_VertexID&1,gl_VertexID>>1)*2.-1.;vP=q*vec2(60.,41.);gl_Position=VP*vec4(vP.x,0.,vP.y,1.);})";
static const char *S_TF = R"(in vec2 vP;uniform sampler2D gt,tn,gl2,plight;
float bx(vec2 p,vec2 b){vec2 d=abs(p)-b;return abs(length(max(d,0.))+min(max(d.x,d.y),0.));}
float lines(vec2 P){vec2 p=abs(P);float d=bx(P,vec2(52.5,34.));if(p.y<34.)d=min(d,p.x);d=min(d,abs(length(P)-9.15));d=min(d,bx(p-vec2(44.25,0.),vec2(8.25,20.16)));d=min(d,bx(p-vec2(49.75,0.),vec2(2.75,9.16)));float s=length(p-vec2(41.5,0.));if(p.x<36.)d=min(d,abs(s-9.15));d=min(d,min(s,length(P))-.06);if(p.x<52.5&&p.y<34.)d=min(d,abs(length(p-vec2(52.5,34.))-1.));return d;}
float ledge(vec2 P){return min(38.2-abs(P.y),58.-abs(P.x));}
float bnd(float q){float a=fwidth(q)*1.2+.02,f=fract(q),b=mod(floor(q),2.);b=mix(b,1.-b,smoothstep(1.-a,1.+a,f)*.5);return f<a?mix(.5,b,smoothstep(0.,a,f)):b;}
void main(){vec2 P=vP;vec3 V=cam.xyz-vec3(P.x,0.,P.y);float dv=length(V);V/=dv;vec3 gx=texture(gt,P*.72).rgb;float g1=gx.r,g2=texture(gt,P.yx*.115+.37).r;
float band=bnd((P.x+52.5)/5.25);if(opt.y>1.5)band=bnd(length(P)/5.25);else if(opt.y>.5){float k=bnd((P.y+34.)/5.667);band=band+k-2.*band*k;}vec2 ln2=opt.y>1.5?normalize(P+1e-4).yx*vec2(-1.,1.):vec2(0.,1.);
float g3=texture(gl2,P*.021).r,g4=texture(gl2,P*.13+.5).r,t=band*2.-1.;vec3 gc=mix(vec3(.0372,.0925,.0163),vec3(.0418,.1015,.0177),band)*(1.+t*dot(V.xz,ln2)*.13);
gc*=.40+.74*g1+.46*g2;gc*=.80+.40*g3;gc=mix(gc,gc*vec3(1.22,1.02,.8),g4*.22);gc=mix(gc,gc*mix(vec3(.72,1.06,.8),vec3(1.5,1.02,.72),gx.g),.55);
float f1=texture(gl2,P*vec2(.34,1.35)+.13).r,f2=texture(gl2,P*vec2(.83,2.7)+.61).r,/* نصال قريبة: قراءة واحدة مائلة تختفي مع البعد */ bl=texture(gt,vec2(P.x*2.1+P.y*1.3,P.y*2.1-P.x*1.3)).r,nr=1.-smoothstep(5.,26.,dv);gc*=mix(1.,.34+1.32*bl,nr*.8);gc*=.90+.20*g4;gc+=vec3(.016,.028,.004)*(smoothstep(.62,.95,f1*.5+f2*.55)*(.3+.8*g1));gc*=1.-.13*smoothstep(.55,.9,1.-(f1*.4+f2*.6));
vec2 q=abs(P)-vec2(49.6,0.);float w=exp(-dot(q*vec2(.42,.24),q*vec2(.42,.24)))*(.35+.65*g4);q=abs(P)-vec2(41.5,0.);w+=exp(-dot(q,q)*.5)*.5*g4;w+=exp(-dot(P,P)*.16)*.3*g4;w+=exp(-pow((abs(P.y)-35.1)*2.2,2.))*step(abs(P.x),53.)*.32*g3;gc=mix(gc,vec3(.105,.098,.034)*(.6+.7*g1),min(w,1.)*.42);if(abs(P.x)>54.5||abs(P.y)>36.)gc*=.82;
float ld=lines(P),aa=max(fwidth(P.x)+fwidth(P.y),.004)*.55;ld+=(g1-.5)*.013*(1.-smoothstep(.004,.02,aa));float ln=clamp((.062-ld)/aa+.5,0.,1.)*min(1.,.124/aa);gc=mix(gc,vec3(.74,.78,.72)*(.72+.42*g1),ln*.93);
gc=max(mix(vec3(dot(gc,vec3(.3,.59,.11))),gc,gfx.y)*gfx.x,vec3(0.));gc*=1.-.2*opt.z;
vec4 pl=texture(plight,vec2(P.x/120.+.5,P.y/82.+.5));float e=max(ledge(P),0.);gc*=mix(1.,.5+.5*pl.r,SHADE)*(.72+.28*pl.g);gc*=1.-.42*exp(-e*2.6);if(NIGHT>.5){vec2 k=(abs(P)-vec2(27.,17.))*vec2(.036,.05);gc*=.90+.24*exp(-dot(k,k));gc+=led.rgb*exp(-e*.85)*(.35+gc*4.);}
vec3 gN=texture(tn,P*.72).xyz;gc*=mix(1.,.42+.72*gN.b,.75);vec3 N=normalize(vec3((gN.x*2.-1.)*.75,1.,(gN.y*2.-1.)*.75)),W=vec3(P.x,0.,P.y);
float sh=shadow(W,vec3(0.,1.,0.)),nl=max(dot(N,sunD.xyz),0.);vec3 c=gc/PI*(sunC.rgb*nl*sh+filC.rgb*max(dot(N,filD.xyz),0.)+hemi(N));
vec3 H=normalize(sunD.xyz+V);float sp=pow(max(dot(N,H),0.),22.)*(.25+g1),gz=pow(1.-max(V.y,0.),3.);c+=sunC.rgb*vec3(.75,.92,.6)*(sp*.014+gz*.006*g1)*mix(1.,pl.r,SHADE)*mix(.35,1.,sh);
/* عشب مبلل: طبقة ماء رقيقة تعكس الملعب، وبقع ماء صغيرة تهزها دوائر القطرات */
if(opt.z>.5&&opt.w<.5){float pn=texture(gl2,P*.027+.7).r*.62+texture(gl2,P*.119+.2).r*.38,nz=texture(gt,P*.42).r,pu=smoothstep(0.,.16,pn-1.+wet.x*.8+(nz-.5)*.22)*.6;vec2 rp=vec2(0.);
if(pu>.01&&dv<45.)for(int i=0;i<2;i++){vec2 g=P*(1.9+float(i)*.7)+float(i)*3.7,ic=floor(g);vec3 h=fract(sin(dot(ic,vec2(12.99,78.23))+vec3(0.,1.7,4.1))*43758.5);float t=fract(TIME*1.3+h.z);vec2 q=fract(g)-.5-(h.xy-.5)*.5;float l=length(q)+1e-4;rp+=q/l*sin((l-t*.45)*48.)*exp(-abs(l-t*.45)*26.)*(1.-t)*.16;}
vec3 Nw=normalize(mix(vec3(N.x*.5,1.,N.z*.5),vec3(rp.x,1.,rp.y),pu));float r=mix(.52,.12,pu),fr=.02+.98*pow(1.-max(dot(V,Nw),0.),5.);vec3 R=reflect(-V,Nw);R.y=abs(R.y);
c=mix(c*(1.-.2*pu),envc(R,r)*mix(.55+.7*nz,1.,pu),min(1.,fr*mix(wet.y,1.,pu)));c+=sunC.rgb*pow(max(dot(R,sunD.xyz),0.),mix(18.,500.,pu))*mix(.018*nz,1.2,pu)*sh;}O=fin(c,W,1.,1.);})";
/* ---------- الملعب ---------- */
static const char *S_SV = R"(layout(location=0) in vec3 pos;layout(location=1) in vec2 uv;layout(location=2) in vec4 lit;uniform vec4 uvt;out vec2 vU;out vec2 vL;out vec3 vR;void main(){vU=uv*uvt.xy+uvt.zw;vL=vec2(dot(lit.rgb,sel.rgb),lit.a);vR=pos-cam.xyz;gl_Position=VP*vec4(pos,1.);})";
static const char *S_SF = R"(in vec2 vU,vL;in vec3 vR;uniform sampler2D map,dtl;uniform vec4 col,mat,dk;uniform float cut;/* mat: خشونة، معدنية، لمعة، ارتداد */
void main(){vec4 b=texture(map,vU);if(b.a<cut)discard;vec3 al=b.rgb*col.rgb,w=vR+cam.xyz;
#ifdef GLOW
O=fin(al*(opt.w>.5?mat.x:1.),w,1.,col.a);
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
static const char *S_CV = R"(layout(location=0) in vec3 at;layout(location=1) in vec4 ang;layout(location=2) in vec4 lit;layout(location=3) in vec4 tint;out vec2 vU,vL;out vec3 vT,vR;out vec3 vN;out vec3 vK;uniform vec3 fan[5];
void main(){vec2 q=vec2(gl_VertexID&1,gl_VertexID>>1);float s1=ang.z,joy=sel.w,pk=step(.9,fract(sin(dot(floor(at.xz/6.)+floor(at.y/4.),vec2(12.99,78.23))+floor(TIME*.22)*3.7)*43758.5)),js=max(joy,max(step(.95,s1)*.5,pk*.45)),tw=sin(TIME*(3.+s1*3.)+s1*50.),up=step(1.-js*1.25,fract(s1*7.3+floor(TIME*.6+s1*9.)*.37))*step(-.55,tw);float s2=fract(s1*91.7),s3=fract(s1*47.3);vU=vec2((ang.w+(s2<.5?1.-q.x:q.x))/8.,1.-(1.-up+q.y)*.5);
vec3 p=vec3((q.x-.5)*1.12,(q.y-.5)*1.68+.46,0.);p.y+=up*abs(sin(TIME*(5.+s1*3.)+s1*40.))*.22*js;p.x+=sin(TIME*(.7+s2)+s1*50.)*(.02+.03*s3)*(q.y+.2);p.y*=.93+.14*s2;p*=ang.y;float c=cos(ang.x),s=sin(ang.x);vec3 w=at+vec3(p.x*c,p.y,-p.x*s);vN=vec3(s,0.,c);vL=vec2(dot(lit.rgb,sel.rgb),lit.a);int fk=int(tint.a*5.1+.5);vT=tint.rgb*tint.rgb*(fk>0?fan[min(fk,4)]:vec3(1.));vK=(.74+.42*s3)*vec3(1.+.16*(s2-.5),1.,1.-.2*(s2-.5));vR=w-cam.xyz;gl_Position=VP*vec4(w,1.);})";
static const char *S_CF = R"(in vec2 vU,vL;in vec3 vT,vR,vN,vK;uniform sampler2D map;uniform float amb;void main(){vec4 b=texture(map,vU);if(b.a<.45)discard;vec3 al=b.rgb;float mx=max(al.r,max(al.g,al.b)),mn=min(al.r,min(al.g,al.b)),gy=(1.-smoothstep(.05,.16,(mx-mn)/(mx+.001)))*smoothstep(.12,.3,mx);al*=mix(vec3(1.),vT*1.25,gy)*1.15*amb*vK;vec3 N=normalize(vN);vec3 c=al/PI*((sunC.rgb*max(dot(N,sunD.xyz),0.)+filC.rgb*max(dot(N,filD.xyz),0.))*vL.x+hemi(N)*vL.y);O=fin(c,vR+cam.xyz,1.,1.);})";
/* ---------- القوائم والشباك والأعلام واللوحات والكرة ---------- */
static const char *S_OV = R"(layout(location=0) in vec3 pos;layout(location=1) in vec3 nor;layout(location=2) in vec2 uv;uniform mat4 M;uniform vec4 uvt;uniform float wav;uniform vec4 nh;uniform vec3 nd;out vec3 vN,vR;out vec2 vU;
void main(){vec3 p=pos;if(wav>0.){float f=(uv.x)*.45;p.z+=sin(f*11.-TIME*6.)*.06*f/.45;p.y+=sin(f*7.-TIME*4.)*.02*f/.45;}if(nh.w!=0.&&p.x*nh.x>0.){vec3 d=p-nh.xyz;d.x*=.6;float e=dot(d,d);p+=nd*(.72*exp(-e*.38)+.28*exp(-e*5.))*smoothstep(52.55,53.3,abs(p.x));}vec4 w=M*vec4(p,1.);vN=mat3(M)*nor;vR=w.xyz-cam.xyz;vU=uv*uvt.xy+uvt.zw;
#ifdef DEPTH
gl_Position=SMat*w;
#else
gl_Position=VP*w;
#endif
})";
static const char *S_OF = R"(in vec3 vN,vR;in vec2 vU;uniform sampler2D map,nmap;uniform vec4 col,mat;uniform int kind;/* 0 معدن، 1 شبكة، 2 علم، 3 لوحة، 4 كرة */
void main(){vec3 N=normalize(vN),V=-normalize(vR),w=vR+cam.xyz;if(!gl_FrontFacing)N=-N;vec4 b=texture(map,kind==3&&!gl_FrontFacing?vec2(1.-vU.x,vU.y):vU);vec3 al=col.rgb;float a=1.,r=mat.x,ex=1.;
if(kind==3){O=fin(b.rgb*col.rgb,w,1.,1.);return;}if(kind==1){a=b.a*col.a;if(a<.02)discard;al*=b.rgb;}
if(kind==4){al*=b.rgb;vec3 bn=texture(nmap,vU).xyz;r=bn.z;vec2 m=(bn.xy*2.-1.)*.85;vec3 q0=dFdx(vR),q1=dFdy(vR);vec2 A=dFdx(vU),B=dFdy(vU);vec3 p=cross(q1,N),q=cross(N,q0),t=p*A.x+q*B.x,s=p*A.y+q*B.y;float d=max(dot(t,t),dot(s,s)),k=d==0.?0.:inversesqrt(d);N=normalize(t*(m.x*k)-s*(m.y*k)+N*sqrt(max(.05,1.-dot(m,m))));ex=.55+.45*smoothstep(-.9,.5,N.y);}
if(kind==4&&w.y<.05){float u=(w.x*1.31+w.z*.93)*95.,h=fract(sin(floor(u)*12.9898)*43758.5),b2=(.01+.026*h)*(1.-abs(fract(u)*2.-1.)*.8);b2=mix(b2,.012,smoothstep(.5,1.2,fwidth(u)));al=mix(al,vec3(.036,.09,.016)*(.7+.8*h),(1.-smoothstep(b2-.004,b2+.004,w.y))*.92);}vec3 f0=mix(vec3(.04),al,mat.y);float nl=max(dot(N,sunD.xyz),0.),nv=max(dot(N,V),0.),sh=kind==1?1.:shadow(w,normalize(vN));vec3 c=al*(1.-mat.y)/PI*(sunC.rgb*nl*sh+filC.rgb*max(dot(N,filD.xyz),0.)+skyl(N));if(kind!=1)c+=sunC.rgb*nl*sh*ggx(sunD.xyz,V,N,f0,r)+envc(reflect(-V,N),r)*envb(f0,r,nv)*mat.z;O=fin(c*ex,w,a,1.);if(kind==4)O.a=0.;})";
/* ---------- السماء، وظلال التلامس والحلقات، وهالات الكشافات ---------- */
static const char *S_KV = R"(out vec2 vQ;void main(){vQ=vec2(gl_VertexID==1?3.:-1.,gl_VertexID==2?3.:-1.);gl_Position=vec4(vQ,1.,1.);})";
static const char *S_KF = R"(in vec2 vQ;uniform sampler2D map;uniform vec3 rx,ry,rz;uniform float sm;/* سماء حقيقية بمدى واسع: نصف الكرة العلوي، مقسوماً على sm */void main(){vec3 d=normalize(rx*vQ.x+ry*vQ.y-rz),o=cam.xyz;float b=dot(o,d);vec3 p=o+d*(-b+sqrt(b*b-dot(o,o)+102400.));p/=320.;vec3 c=textureLod(map,vec2(atan(p.z,p.x)*.1591549+.5,min(acos(clamp(p.y,-1.,1.))*.6366198,.998)),0.).rgb*sm;O=opt.w>.5?vec4(sqrt(c/16.),1.):vec4(srgb(aces(c)),1.);})";
static const char *S_BV = R"(layout(location=0) in vec4 at;layout(location=1) in vec4 col;out vec2 q;out vec4 vC;flat out float k;uniform vec3 rx,ry;void main(){q=vec2(gl_VertexID&1,gl_VertexID>>1)*2.-1.;vC=col;k=0.;vec3 w;if(at.w<0.){w=at.xyz+(rx*q.x-ry*-q.y)*-at.w*.5;k=1.;}else w=at.xyz+vec3(q.x,0.,q.y)*at.w;if(col.a>1.5)k=2.;gl_Position=VP*vec4(w,1.);})";
static const char *S_BF = R"(in vec2 q;in vec4 vC;flat in float k;void main(){float d=length(q);if(k>1.5){float r=smoothstep(.78,.82,d)*(1.-smoothstep(.96,1.,d));O=vec4(vC.rgb,r*(vC.a-2.));return;}if(k>.5){float a=max(0.,1.-d);float h=a*a*(.35+.65*smoothstep(.75,1.,a));O=vec4(vC.rgb*h*vC.a,0.);return;}float a=d<.5?mix(.7,.25,d*2.):mix(.25,0.,d*2.-1.);if(d>1.)a=0.;O=vec4(vC.rgb,a*vC.a);})";
