#pragma once
/* ---------- ما بعد الرسم: توهج، ثم الصورة النهائية ---------- */
static const char *S_QV = R"(#version 300 es
out vec2 vU;void main(){vec2 q=vec2(gl_VertexID==1?3.:-1.,gl_VertexID==2?3.:-1.);vU=q*.5+.5;gl_Position=vec4(q,0.,1.);})";
static const char *S_PICK = R"(#version 300 es
precision mediump float;in vec2 vU;out vec4 O;uniform sampler2D src;uniform vec2 px;void main(){vec3 c=vec3(0.);for(int i=0;i<4;i++){vec3 s=texture(src,vU+px*(vec2(i&1,i>>1)*2.-1.)).rgb;c+=s*smoothstep(.80,1.,max(s.r,max(s.g,s.b)));}O=vec4(c*.25,1.);})";
static const char *S_BLUR = R"(#version 300 es
precision mediump float;in vec2 vU;out vec4 O;uniform sampler2D src;uniform vec2 px;void main(){vec3 c=texture(src,vU).rgb*.227;c+=(texture(src,vU+px*1.385).rgb+texture(src,vU-px*1.385).rgb)*.316;c+=(texture(src,vU+px*3.231).rgb+texture(src,vU-px*3.231).rgb)*.0703;O=vec4(c,1.);})";
/* اللمسة الأخيرة: تمويه حركة الكاميرا (مشاهد فقط)، ثم الحدة، ثم ألوان البث، ثم التوهج. gr: تباين، تشبع، تعتيم الأطراف، حدة */
static const char *S_LAST = R"(#version 300 es
precision highp float;in vec2 vU;out vec4 O;uniform sampler2D src,blo;uniform float amt,mb;uniform vec2 px;uniform vec4 gr;uniform vec3 gain,lift,rx,ry,rz,cp;uniform mat4 pv;
void main(){vec4 s=texture(src,vU);vec3 c=s.rgb,n=texture(src,vU+vec2(px.x,0.)).rgb+texture(src,vU-vec2(px.x,0.)).rgb+texture(src,vU+vec2(0.,px.y)).rgb+texture(src,vU-vec2(0.,px.y)).rgb;c=clamp(c+(c-n*.25)*gr.w,0.,1.);vec2 q=vU-.5;
if(mb>0.&&s.a>.02){vec2 k=q*2.;vec3 d=normalize(rx*k.x+ry*k.y-rz);float t=d.y<-.01?min(-cp.y/d.y,75.):75.;vec4 w=pv*vec4(cp+d*t,1.);vec2 v=(vU-(w.xy/w.w*.5+.5))*mb;float l=length(v);if(w.w>0.&&l>px.x*1.5){v*=min(1.,.012/l);vec3 a=vec3(0.);float b=0.,j=fract(52.9829189*fract(dot(gl_FragCoord.xy,vec2(.06711056,.00583715))));for(int i=0;i<8;i++){vec4 e=texture(src,vU-v*((float(i)+j)/8.-.5));a+=e.rgb*e.a;b+=e.a;}c=mix(c,a/max(b,.01),s.a*min(1.,b));}}
c=c*gain+lift*(1.-c);c=mix(c,c*c*(3.-2.*c),gr.x);c=max(mix(vec3(dot(c,vec3(.2126,.7152,.0722))),c,gr.y),0.);
c=c*(1.-gr.z*smoothstep(.16,.62,dot(q,q)*1.25))+texture(blo,vU).rgb*amt;c+=(fract(52.9829189*fract(dot(gl_FragCoord.xy,vec2(.06711056,.00583715))))-.5)/255.;O=vec4(c,1.);})";
