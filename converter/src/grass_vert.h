// Not covered by this repository's MIT licence: closely follows the grass shader in the original game.
#pragma once
static const char kGrassVert[]=R"GV(in highp vec4 in_POSITION0;
uniform highp sampler2D _GTri; uniform highp sampler2D _GList; uniform highp sampler2D _GPatch;
uniform highp sampler2D _BlendMap; uniform highp sampler2D _GrassRemoveTex;
uniform highp vec4 _GDraw;
uniform highp vec4 _GLod;
uniform highp vec4 _Time; uniform highp vec3 _WorldSpaceCameraPos; uniform highp mat4 unity_MatrixVP;
uniform highp vec4 _BlendMapCoords; uniform highp vec4 _GrassRemoveCoords; uniform highp vec4 _WindParams;
uniform highp float _WindRotation; uniform highp float _Disorder; uniform highp float _Softness; uniform highp float _MinHeight; uniform highp float _MaxHeight;
uniform highp float _TriangleEnding; uniform highp float _Width;
#ifdef FWD
uniform highp vec4 _ProjectionParams; uniform highp vec4 _WorldSpaceLightPos0;
uniform highp vec4 unity_4LightPosX0; uniform highp vec4 unity_4LightPosY0; uniform highp vec4 unity_4LightPosZ0; uniform highp vec4 unity_4LightAtten0;
uniform highp vec3 unity_LightColor0; uniform highp vec3 unity_LightColor1; uniform highp vec3 unity_LightColor2; uniform highp vec3 unity_LightColor3;
uniform highp vec3 _Layer0ColorA; uniform highp vec3 _Layer1ColorA; uniform highp vec3 _Layer2ColorA; uniform highp vec3 _Layer3ColorA;
uniform highp vec3 _Layer0ColorB; uniform highp vec3 _Layer1ColorB; uniform highp vec3 _Layer2ColorB; uniform highp vec3 _Layer3ColorB;
uniform highp vec3 _Layer0BottomColor; uniform highp vec3 _Layer1BottomColor; uniform highp vec3 _Layer2BottomColor; uniform highp vec3 _Layer3BottomColor;
out highp vec4 vs_R1; out highp vec4 vs_R2; out highp vec4 vs_R3; out highp vec4 vs_R4;
#ifdef LOWQ
uniform highp vec4 _LightColor0;
#else
uniform highp float _RandomNormals;
out highp vec4 vs_R5;
#endif
#endif
float h12(vec2 p){ p=fract(p*0.1031); float d=dot(p.xyx,p.yxx+19.19); p+=d; return fract((p.x+p.y)*p.x); }
float ripple(vec2 q,vec2 t){ return sin(q.x*100.0+t.y*3.0+q.y)*cos(q.x*10.0+t.y*2.0+q.y*0.5); }
vec2 wind(vec2 p){ vec2 t=_WindParams.yw*_Time.y;
  float g=_Time.w*_WindParams.y+p.x+5.0*cos(p.y*0.01+t.x*0.2)+4.0*sin(p.y*0.05-t.x*0.15)+4.0*sin(p.y*0.2+t.x*0.2)+2.0*cos(p.y*0.6-t.x*0.4);
  float k=sin(g*0.7)*_WindParams.x*cos(g*0.15);
  float a=ripple(p+vec2(452.0,987.0),t)*_WindParams.z+k, b=ripple(p,t)*_WindParams.z+k, s=sin(_WindRotation), c=cos(_WindRotation);
  return vec2(b*c-a*s,a*c+b*s); }
vec4 tri(int k,int i){ int n=k*6+i; return texelFetch(_GTri,ivec2(n%1020,n/1020),0); }
vec3 rgb(float v){ return vec3(floor(v/65536.0),mod(floor(v/256.0),256.0),mod(v,256.0)); }
void main()
{
  gl_Position=vec4(2.0,2.0,2.0,1.0);
#ifdef FWD
  vs_R1=vec4(0.0); vs_R2=vec4(0.0); vs_R3=vec4(0.0); vs_R4=vec4(0.0);
#ifndef LOWQ
  vs_R5=vec4(0.0);
#endif
#endif
  int cap=int(_GDraw.y), b=int(in_POSITION0.x)+int(_GDraw.z), e=b/cap, i=b-e*cap;
  if(e>=int(_GDraw.w)) return;
  e+=int(_GDraw.x); int k=int(texelFetch(_GList,ivec2(e%128,e/128),0).x);
  vec4 a0=tri(k,0),b0=tri(k,1),c0=tri(k,2),a1=tri(k,3),b1=tri(k,4),c1=tri(k,5);
  vec3 A=a0.xyz,B=b0.xyz,C=c0.xyz; float area=length(cross(A-B,A-C));
  if(i>=int(_GLod.y*area)) return;
  bool base=i<min(int(_GLod.x),int(_GLod.x*area));
  float fi=float(i);
  float u=h12(A.xy+fi*B.xy), v=h12(fi*A.xy+C.xy); if(u+v>1.0){ u=1.0-u; v=1.0-v; } float w=1.0-(u+v);
  vec3 P=A*u+B*v+C*w; float dist=length(_WorldSpaceCameraPos-P);
  float f=base?1.0:clamp((_GLod.z-dist*_GLod.w)*2.0/_GLod.z,0.0,1.0);
  vec3 ca=rgb(a0.w),cb=rgb(b0.w),cc=rgb(c0.w); float patchf=0.0;
  if(cc.y+cc.z<0.5){ int g=int(cc.x)*2; vec4 g0=texelFetch(_GPatch,ivec2(g,0),0),g1=texelFetch(_GPatch,ivec2(g+1,0),0);
    vec2 q=vec2(dot(g0.xyz,P)+g0.w,dot(g1.xyz,P)+g1.w); if(dot(q,q)>1.0) f=0.0; ca=cb=cc=vec3(255.0); patchf=1.0; }
  if(f<=0.0) return;
  vec4 blend=_BlendMapCoords.z==0.0?textureLod(_BlendMap,vec2(0.0),0.0):textureLod(_BlendMap,(P.xz-_BlendMapCoords.xy)/_BlendMapCoords.zw,0.0);
  blend=mix(blend,vec4(1.0,0.0,0.0,1.0),patchf);
  if(blend.w<=0.01) return;
  float rem=clamp((_GrassRemoveCoords.z==0.0?textureLod(_GrassRemoveTex,vec2(0.0),0.0):textureLod(_GrassRemoveTex,(P.xz-_GrassRemoveCoords.xy)/_GrassRemoveCoords.zw,0.0)).z,0.0,1.0);
  if(rem>=0.999) return;
  float nearf=dist<1.0?dist*dist*dist*dist*dist:1.0, s=clamp((dist-0.25)*0.8,0.0,1.0); s=s*s*(3.0-2.0*s);
  float height=pow(f,h12(P.xz+vec2(1247.0,-1247.0))*1.5+0.01)*nearf*s*mix(_MinHeight,_MaxHeight,h12(P.xz))*f*(a1.w*u+b1.w*v+c1.w*w);
  vec3 N=a1.xyz*u+b1.xyz*v+c1.xyz*w;
  vec2 W=wind(P.xz), D=vec2(h12(P.xz+1000.0),h12(P.xz-1000.0))*2.0-1.0;
  vec3 bend=vec3((W.x+D.x*_Disorder)*_Softness,-0.5*length(W)*_Softness,(W.y+D.y*_Disorder)*_Softness)*height;
  dist=length(_WorldSpaceCameraPos-P); if(dist>100.0) return;
#if defined(LOWQ) && defined(FWD)
  float seg=dist>3.0?1.0:(dist>2.0?2.0:3.0);
#else
  float seg=dist>7.0?1.0:(dist>3.0?2.0:3.0);
#endif
#ifdef FWD
  float te=_TriangleEnding-rem*0.5, hs=(1.0-rem)*blend.w;
#else
  float te=_TriangleEnding-rem, hs=rem<0.1?(1.0-10.0*rem)*blend.w:0.0;
#endif
  vec3 S=normalize(cross(N,normalize(P-_WorldSpaceCameraPos)));
  float j=min(in_POSITION0.y,seg*2.0+1.0), t=floor(j*0.5)/seg, t2=t*t, side=mod(j,2.0)>0.5?_Width:-_Width;
  vec3 wp=vec3(S.x*side*0.5*(1.0-te*t2),hs*t*height,S.z*side*0.5*(1.0-te*t2))+bend*t2*hs+P;
  vec4 cp=unity_MatrixVP*vec4(wp,1.0); gl_Position=cp;
#ifdef FWD
  float burn=clamp(rem*10.0,0.0,1.0);
  vec3 bot=mix(mix(mix(_Layer0BottomColor,_Layer1BottomColor,blend.x),_Layer2BottomColor,blend.y),_Layer3BottomColor,blend.z); bot=mix(bot,vec3(0.3),burn);
  vec3 top=mix(mix(mix(mix(_Layer0ColorA,_Layer0ColorB,patchf),mix(_Layer1ColorA,_Layer1ColorB,patchf),blend.x),mix(_Layer2ColorA,_Layer2ColorB,patchf),blend.y),mix(_Layer3ColorA,_Layer3ColorB,patchf),blend.z);
  top=mix(top,(patchf*0.2+0.3)*vec3(0.7,0.8,1.0),burn);
  vec3 col=mix(bot,top,t2);
  vec4 lx=unity_4LightPosX0-P.x, ly=unity_4LightPosY0-P.y, lz=unity_4LightPosZ0-P.z, d2=max(lx*lx+ly*ly+lz*lz,vec4(0.000001));
  vec4 at=max((lx*N.x+ly*N.y+lz*N.z)*inversesqrt(d2),vec4(0.0))/(d2*unity_4LightAtten0+1.0);
  vec3 vl=unity_LightColor0*at.x+unity_LightColor1*at.y+unity_LightColor2*at.z+unity_LightColor3*at.w;
  vs_R1=vec4(cp.x*0.5+cp.w*0.5,cp.y*_ProjectionParams.x*0.5+cp.w*0.5,cp.zw);
#ifdef LOWQ
  vs_R2=vec4(wp,0.0); vs_R3=vec4(_LightColor0.xyz*clamp(dot(N,_WorldSpaceLightPos0.xyz),0.0,1.0)+vl,0.0); vs_R4=vec4(col,0.0);
#else
  vec3 vc=floor(ca*u+cb*v+cc*w)/255.0, L=_WorldSpaceLightPos0.xyz, K=vec3(L.z,0.0,-L.x), n=N;
  float r1=h12(P.xz+vec2(9999.0,-9999.0)), r2=h12(P.xz+vec2(1000.0,-1000.0)), up=max(0.0,0.5-abs(L.y)); vec3 rs=(2.0*r1-1.0)*S;
  for(int q=0;q<=int(j);q++){ float qt=floor(float(q)*0.5)/seg, qq=qt*qt; vec3 V=normalize(vec3(bend.x*qq*hs,n.y*0.1,bend.z*qq*hs)), X=cross(V,K);
    vec3 m=cross(X,V); m=mix(n,m*inversesqrt(max(dot(m,m),1e-12)),up)+mix(rs,n,r2)*_RandomNormals; n=mix(n,m,qt); }
  vs_R2=vec4(wp,rem); vs_R3=vec4(n,0.0); vs_R4=vec4(col*vc,t2*vc.x); vs_R5=vec4(vl,0.0);
#endif
#endif
}
)GV";
