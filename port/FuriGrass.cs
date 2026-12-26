using System; using System.Collections.Generic; using System.Reflection; using UnityEngine; using UnityEngine.Rendering;
// Furi's compute-shader grass, for GPUs without compute / storage buffers in the vertex stage.
// The game's own triangle lists are kept; visible triangles are picked here and the blades are grown in the vertex shader.
public class FuriGrass { const BindingFlags BF=BindingFlags.Instance|BindingFlags.Public|BindingFlags.NonPublic;
 struct Cell { public int a,n; public float x,y,z,r; }
 class F { public Cell[] cells; public Vector3[] p; public float[] cx,cy,cz; public int n; public Texture2D tri,list,patch; public float[] ls; public MaterialPropertyBlock[] pb=new MaterialPropertyBlock[64]; public FieldInfo cam,ver; public int T; public object src; public int blades,vis; }
 static Dictionary<int,F> all=new Dictionary<int,F>(); static Vector4[] patchArr; static Mesh m4,m8; const int B4=8192,B8=4096;
 public static ComputeBuffer NewBuffer(int n,int s){ return null; }
 public static void SetData(ComputeBuffer b,Array a,int x,int y,int c){}
 public static void SetBufferCS(ComputeShader c,int k,int id,ComputeBuffer b){}
 public static void SetBufferM(Material m,int id,ComputeBuffer b){}
 public static int FindKernel(ComputeShader c,string s){ return 0; }
 public static void SetInt(ComputeShader c,int id,int v){} public static void SetFloat(ComputeShader c,int id,float v){} public static void SetVector(ComputeShader c,int id,Vector4 v){}
 public static void SetVectorArray(ComputeShader c,int id,Vector4[] v){ patchArr=v; }
 public static void Dispatch(ComputeShader c,int k,int x,int y,int z){}
 static object G(object o,string n){ return o.GetType().GetField(n,BF).GetValue(o); }
 static Mesh Grid(int blades,int vs){ var v=new Vector3[blades*vs]; var ix=new int[blades*(vs/2-1)*6]; int q=0; for(int b=0;b<blades;b++){ for(int j=0;j<vs;j++) v[b*vs+j]=new Vector3(b,j,0); for(int s=0;s<vs/2-1;s++){ int o=b*vs+s*2; ix[q++]=o; ix[q++]=o+1; ix[q++]=o+2; ix[q++]=o+2; ix[q++]=o+1; ix[q++]=o+3; } }
  var m=new Mesh{name="FuriGrassGrid"}; m.vertices=v; m.SetIndices(ix,MeshTopology.Triangles,0,false); m.UploadMeshData(true); UnityEngine.Object.DontDestroyOnLoad(m); return m; }
 static F Build(object g,Material mat){ var ix=(int[])G(g,"indices"); var v=(Vector3[])G(g,"vertices"); var c=(uint[])G(g,"colors"); int nv=v.Length/2; var ids=new List<int>(); for(int i=0;i+2<ix.Length;i+=3) if(ix[i]!=nv-1&&ix[i+1]!=nv-1&&ix[i+2]!=nv-1) ids.Add(i);
  Func<int,int> key=i=>{ var q=(v[ix[i]]+v[ix[i+1]]+v[ix[i+2]])/3f; return (Mathf.FloorToInt(q.x/8f)+4096)*8192+Mathf.FloorToInt(q.z/8f)+4096; }; { var ka=new int[ids.Count]; for(int i=0;i<ka.Length;i++) ka[i]=key(ids[i]); var ia=ids.ToArray(); Array.Sort(ka,ia); ids.Clear(); ids.AddRange(ia); }
  var f=new F{n=ids.Count,src=g}; int n=f.n; f.p=new Vector3[n*3]; f.cx=new float[n]; f.cy=new float[n]; f.cz=new float[n]; int h=Mathf.Max(1,(n*6+1019)/1020); var d=new Color[1020*h];
  for(int t=0;t<n;t++){ Vector3 s=Vector3.zero; for(int k=0;k<3;k++){ int q=ix[ids[t]+k]; var P=v[q]; f.p[t*3+k]=P; s+=P; uint col=c[q]; d[t*6+k]=new Color(P.x,P.y,P.z,(float)(col&0xFFFFFF)); var N=v[q+nv]; d[t*6+3+k]=new Color(N.x,N.y,N.z,(col>>24)/255f); } f.cx[t]=s.x/3f; f.cy[t]=s.y/3f; f.cz[t]=s.z/3f; }
  var cl=new List<Cell>(); for(int t=0;t<n;){ int e=t+1,kk=key(ids[t]); while(e<n&&key(ids[e])==kk) e++; var bb=new Bounds(f.p[t*3],Vector3.zero); for(int q=t*3;q<e*3;q++) bb.Encapsulate(f.p[q]); cl.Add(new Cell{a=t,n=e-t,x=bb.center.x,y=bb.center.y,z=bb.center.z,r=bb.extents.magnitude}); t=e; } f.cells=cl.ToArray();
  Func<int,int,TextureFormat,Texture2D> mk=(w,hh,fm)=>{ var x=new Texture2D(w,hh,fm,false,true); x.filterMode=FilterMode.Point; x.wrapMode=TextureWrapMode.Clamp; return x; };
  f.tri=mk(1020,h,TextureFormat.RGBAFloat); f.tri.SetPixels(d); f.tri.Apply(false,true); int lh=Mathf.Max(1,(n+127)/128); f.list=mk(128,lh,TextureFormat.RFloat); f.ls=new float[128*lh];
  f.patch=mk(512,1,TextureFormat.RGBAFloat); var pc=new Color[512]; for(int i=0;i<512&&patchArr!=null&&i<patchArr.Length;i++) pc[i]=patchArr[i]; f.patch.SetPixels(pc); f.patch.Apply(false,true);
  if(m4==null){ m4=Grid(B4,4); m8=Grid(B8,8); } Debug.Log("FDBG grass field "+((Component)g).name+" triangles="+n+" cells="+f.cells.Length+" T="+G(g,"Tesselation")+" dist="+G(g,"cameraDistance")+" lod1="+G(g,"lod1")+" lod2="+G(g,"lod2")+" low="+mat.IsKeywordEnabled("GRASS_LOW_QUALITY")+" shader="+mat.shader.name+" sup="+mat.shader.isSupported+" rgbaf="+SystemInfo.SupportsTextureFormat(TextureFormat.RGBAFloat)); return f; }
 static int idTri=Shader.PropertyToID("_GTri"),idList=Shader.PropertyToID("_GList"),idPatch=Shader.PropertyToID("_GPatch"),idDraw=Shader.PropertyToID("_GDraw"),idLod=Shader.PropertyToID("_GLod");
 static int[][] bin=new int[6][]; static int[] bn=new int[6]; public static string stat=""; public static bool off; static System.Diagnostics.Stopwatch sw=new System.Diagnostics.Stopwatch(); static int frames;
 public static void Forget(object g){ var l=new List<int>(); foreach(var k in all) if(ReferenceEquals(k.Value.src,g)){ l.Add(k.Key); UnityEngine.Object.Destroy(k.Value.tri); UnityEngine.Object.Destroy(k.Value.list); UnityEngine.Object.Destroy(k.Value.patch); } foreach(var i in l) all.Remove(i); }
 public static void Draw(Mesh mesh,Matrix4x4 mx,Material mat,int layer,Camera cam,int sub,MaterialPropertyBlock mpb,ShadowCastingMode sc,bool rec,MonoBehaviour g){ if(off) return; sw.Start(); try{ Draw2(mesh,mx,mat,layer,cam,sub,sc,rec,g); } finally { sw.Stop(); frames++; } }
 static void Draw2(Mesh mesh,Matrix4x4 mx,Material mat,int layer,Camera cam,int sub,ShadowCastingMode sc,bool rec,MonoBehaviour g){ F f; int id=mat.GetInstanceID(); if(!all.TryGetValue(id,out f)){ all[id]=f=Build(g,mat); f.cam=g.GetType().GetField("cameraRender",BF); }
  var c=(Camera)f.cam.GetValue(g); if(c==null||f.n==0) return; float D=(float)G(g,"cameraDistance"),l1=(float)G(g,"lod1"),l2=(float)G(g,"lod2"),t2=(float)G(g,"lod2Tess"),t3=(float)G(g,"lod3Tess"); int T=(int)G(g,"Tesselation");
  var tr=c.transform; Vector3 cp=tr.position,fw=tr.forward; float cw=Mathf.Cos(c.fieldOfView*Mathf.Deg2Rad)/c.aspect*0.5f, K=1.766045f-cw, e1=D*l2, e0=e1*l1, ne=mat.IsKeywordEnabled("GRASS_LOW_QUALITY")?5f:9f, far=D/K;
  for(int i=0;i<6;i++){ if(bin[i]==null||bin[i].Length<f.n) bin[i]=new int[f.n]; bn[i]=0; }
  float px=cp.x,py=cp.y,pz=cp.z,fx=fw.x,fy=fw.y,fz=fw.z; var P=f.p; var X=f.cx; var Y=f.cy; var Z=f.cz;
  float ang=Mathf.Acos(Mathf.Clamp(cw,-1f,1f)), ca=Mathf.Cos(ang), sa=Mathf.Sin(ang); foreach(var ce in f.cells){ float ux=ce.x-px,uy=ce.y-py,uz=ce.z-pz,uq=ux*ux+uy*uy+uz*uz; if(uq>(far+ce.r)*(far+ce.r)) continue; if(uq>(ce.r+3f)*(ce.r+3f)){ float al=ux*fx+uy*fy+uz*fz, pe=(float)Math.Sqrt(Math.Max(0f,uq-al*al)); if(al*sa-pe*ca<-ce.r) continue; }
  for(int t=ce.a,te=ce.a+ce.n;t<te;t++){ float x=X[t]-px,y=Y[t]-py,z=Z[t]-pz,q=x*x+y*y+z*z; if(q>=far*far) continue; float d=(float)Math.Sqrt(q);
   if(d>=3f){ float w=d*cw; bool ok=false; for(int k=0;k<3&&!ok;k++){ var v=P[t*3+k]; ok=(v.x-px)*fx+(v.y-py)*fy+(v.z-pz)*fz>=w; } if(!ok) continue; }
   float s=d*K; int b=(s<e0?0:s<e1?2:4)+(d<ne?0:1); bin[b][bn[b]++]=t; } }
  int off=0; for(int b=0;b<6;b++){ var a=bin[b]; for(int i=0;i<bn[b];i++) f.ls[off++]=a[i]; } if(off==0) return; f.list.SetPixelData(f.ls,0); f.list.Apply(false,false);
  var bd=new Bounds(cp,new Vector3(D,D,D)); m4.bounds=bd; m8.bounds=bd; int start=0,used=0; f.blades=0; f.vis=off;
  for(int b=0;b<6;b++){ if(bn[b]==0) continue; int L=b/2; int lo=L==0?(int)(T*t2):L==1?(int)(T*t3):0, hi=L==0?T:L==1?(int)(T*t2):(int)(T*t3); float end=L==0?e0:L==1?e1:D; bool nr=b%2==0; int per=nr?B8:B4, tot=bn[b]*hi; f.blades+=tot;
   for(int o=0;o<tot&&used<f.pb.Length;o+=per){ var p=f.pb[used]; if(p==null) p=f.pb[used]=new MaterialPropertyBlock(); used++; p.SetTexture(idTri,f.tri); p.SetTexture(idList,f.list); p.SetTexture(idPatch,f.patch); p.SetVector(idDraw,new Vector4(start,hi,o,bn[b])); p.SetVector(idLod,new Vector4(lo,hi,end,K));
    Graphics.DrawMesh(nr?m8:m4,mx,mat,layer,cam,sub,p,sc,rec); } start+=bn[b]; }
  stat=((Component)g).name+" ms/call="+(sw.Elapsed.TotalMilliseconds/Math.Max(1,frames)).ToString("F2")+" vis="+off+"/"+f.n+" blades="+f.blades+" draws="+used; }
}
