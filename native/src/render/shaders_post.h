#pragma once
/* ---------- ما بعد الرسم: توهج، ثم الصورة النهائية ---------- */
static const char *S_QV = R"(#version 300 es
out vec2 vU;void main(){vec2 q=vec2(gl_VertexID==1?3.:-1.,gl_VertexID==2?3.:-1.);vU=q*.5+.5;gl_Position=vec4(q,0.,1.);})";
static const char *S_PICK = R"(#version 300 es
precision mediump float;in vec2 vU;out vec4 O;uniform sampler2D src;uniform vec2 px;void main(){vec3 c=vec3(0.);for(int i=0;i<4;i++){vec3 s=texture(src,vU+px*(vec2(i&1,i>>1)*2.-1.)).rgb;c+=s*smoothstep(.80,1.,max(s.r,max(s.g,s.b)));}O=vec4(c*.25,1.);})";
static const char *S_BLUR = R"(#version 300 es
precision mediump float;in vec2 vU;out vec4 O;uniform sampler2D src;uniform vec2 px;void main(){vec3 c=texture(src,vU).rgb*.227;c+=(texture(src,vU+px*1.385).rgb+texture(src,vU-px*1.385).rgb)*.316;c+=(texture(src,vU+px*3.231).rgb+texture(src,vU-px*3.231).rgb)*.0703;O=vec4(c,1.);})";
static const char *S_LAST = R"(#version 300 es
precision highp float;in vec2 vU;out vec4 O;uniform sampler2D src,blo;uniform float amt;uniform vec2 px;void main(){vec3 c=texture(src,vU).rgb;vec3 n=texture(src,vU+vec2(px.x,0.)).rgb+texture(src,vU-vec2(px.x,0.)).rgb+texture(src,vU+vec2(0.,px.y)).rgb+texture(src,vU-vec2(0.,px.y)).rgb;c=clamp(c+(c-n*.25)*.22,0.,1.);vec2 q=vU-.5;c=c*(1.-.2*smoothstep(.16,.62,dot(q,q)*1.25))+texture(blo,vU).rgb*amt;c+=(fract(52.9829189*fract(dot(gl_FragCoord.xy,vec2(.06711056,.00583715))))-.5)/255.;O=vec4(c,1.);})";
