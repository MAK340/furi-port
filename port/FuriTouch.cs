using System; using System.Collections.Generic; using InControl; using UnityEngine;
// On-screen pad for phones and tablets: left thumb moves, right thumb aims and shoots, labelled buttons match the prompts Furi shows.
public class FuriPadDevice : InputDevice {
 public FuriPadDevice() : base("Furi Touch"){ Meta="on-screen pad"; DeviceClass=InputDeviceClass.Controller; DeviceStyle=InputDeviceStyle.XboxOne;
  foreach(var c in new[]{InputControlType.LeftStickLeft,InputControlType.LeftStickRight,InputControlType.LeftStickUp,InputControlType.LeftStickDown,InputControlType.RightStickLeft,InputControlType.RightStickRight,InputControlType.RightStickUp,InputControlType.RightStickDown}) AddControl(c,c.ToString(),0.15f,0.95f);
  foreach(var c in new[]{InputControlType.Action1,InputControlType.Action2,InputControlType.Action3,InputControlType.Action4,InputControlType.LeftTrigger,InputControlType.RightTrigger,InputControlType.LeftBumper,InputControlType.RightBumper,InputControlType.Start}) AddControl(c,c.ToString()); }
 public override void Update(ulong tick,float dt){ var u=FuriTouch.I; if(u==null) return; u.Poll(); UpdateLeftStickWithValue(u.move,tick,dt); UpdateRightStickWithValue(u.aim,tick,dt); foreach(var b in u.B) UpdateWithState(b.c,b.down,tick,dt); }
}
public class FuriTouch : MonoBehaviour {
 public class Btn{ public InputControlType c; public string t; public Vector2 p; public float r; public bool down; public Color k; public int f=-1; public bool right=true; }
 public static FuriTouch I; public Vector2 move,aim; public List<Btn> B=new List<Btn>(); public static bool visible; static FuriPadDevice dev; public static InputDevice Dev{ get{ return dev; } } public static float lastTouch=-99f; static public bool force;
 int fm=-1,fa=-1,polled=-1; Vector2 om,oa,pm,pa; float U; Rect S; float Y0; Texture2D disc,ring; GUIStyle st; int lw,lh; Rect ls;
 public static void Make(GameObject g){ I=g.AddComponent<FuriTouch>(); }
 void Start(){ disc=Circle(128,0f); ring=Circle(128,0.88f); Add(InputControlType.Action1,"A",new Color(.45f,.85f,.4f)); Add(InputControlType.Action2,"B",new Color(.95f,.4f,.35f)); Add(InputControlType.Action3,"X",new Color(.4f,.65f,1f)); Add(InputControlType.Action4,"Y",new Color(1f,.85f,.35f)); Add(InputControlType.RightTrigger,"RT",Color.white); Add(InputControlType.LeftTrigger,"LT",Color.white); Add(InputControlType.Start,"II",Color.white); }
 void Add(InputControlType c,string t,Color k){ B.Add(new Btn{c=c,t=t,k=k}); }
 static Texture2D Circle(int n,float inner){ var t=new Texture2D(n,n,TextureFormat.RGBA32,false); var p=new Color32[n*n]; float h=n*.5f; for(int y=0;y<n;y++) for(int x=0;x<n;x++){ float d=Mathf.Sqrt((x+.5f-h)*(x+.5f-h)+(y+.5f-h)*(y+.5f-h)); float a=Mathf.Clamp01(h-1f-d); if(inner>0f) a*=Mathf.Clamp01(d-(h-1f)*inner); p[y*n+x]=new Color32(255,255,255,(byte)(a*255f)); } t.SetPixels32(p); t.Apply(false,true); t.wrapMode=TextureWrapMode.Clamp; return t; }
 // sizes follow the thumb (dpi), limited by the screen; notches are avoided through the safe area
 void Layout(){ S=Screen.safeArea; if(S.width<10f) S=new Rect(0,0,Screen.width,Screen.height); if(lw==Screen.width&&lh==Screen.height&&ls==S) return; lw=Screen.width; lh=Screen.height; ls=S; float dpi=Screen.dpi<60f?300f:Screen.dpi; float m=Mathf.Min(S.width*.62f,S.height); U=Mathf.Clamp(dpi*.36f,m*.13f,m*.19f);
  // subtitles run along the bottom; on square and tablet screens they would sit under the buttons, so lift the controls above them
  Y0=S.yMin+(S.width<S.height*1.5f?S.height*.125f:0f); float cx=S.xMax-U*2.05f, cy=Y0+U*2.0f, g=U*1.08f; Set("A",cx,cy-g,.5f); Set("B",cx+g,cy,.5f); Set("X",cx-g,cy,.5f); Set("Y",cx,cy+g,.5f); Set("RT",S.xMax-U*.8f,cy+g*1.75f,.5f); Set("LT",S.xMin+U*.8f,Y0+U*3.75f,.42f); Set("II",S.center.x,S.yMax-U*.45f,.32f); }
 void Set(string t,float x,float y,float r){ foreach(var b in B) if(b.t==t){ b.p=new Vector2(x,y); b.r=r*U; } }
 public void Poll(){ if(polled==Time.frameCount) return; polled=Time.frameCount; if(B.Count<7) return; Layout(); if(Input.touchCount>0){ lastTouch=Time.realtimeSinceStartup; visible=true; } else if(!FuriPort.RealPad()) visible=true; 
  bool sm=false,sa=false; foreach(var b in B) b.down=false;
  for(int i=0;i<Input.touchCount;i++){ var t=Input.GetTouch(i); bool end=t.phase==TouchPhase.Ended||t.phase==TouchPhase.Canceled; int id=t.fingerId;
   if(t.phase==TouchPhase.Began){ foreach(var b in B) if(b.f==id) b.f=-1; if(fm==id) fm=-1; if(fa==id) fa=-1; Btn hit=null; float best=1.25f; foreach(var b in B){ float d=Vector2.Distance(t.position,b.p)/b.r; if(d<best){ best=d; hit=b; } }
    if(hit!=null) hit.f=id; else if(t.position.x<S.center.x){ if(fm<0){ fm=id; om=t.position; } } else if(fa<0){ fa=id; oa=t.position; } }
   if(fm==id){ sm=!end; pm=t.position; } else if(fa==id){ sa=!end; pa=t.position; } else foreach(var b in B) if(b.f==id){ if(end) b.f=-1; else b.down=true; } }
  if(Input.touchCount==0) foreach(var b in B) b.f=-1;
  if(!sm){ fm=-1; move=Vector2.zero; } else move=Stick(ref om,pm); if(!sa){ fa=-1; aim=Vector2.zero; } else aim=Stick(ref oa,pa); }
 Vector2 Stick(ref Vector2 o,Vector2 p){ float r=U*.75f; var d=p-o; if(d.magnitude>r*1.5f){ o=p-d.normalized*r*1.5f; d=p-o; } return Vector2.ClampMagnitude(d/r,1f); }
 int rw,rh; void Follow(){ if(rw==Screen.width&&rh==Screen.height) return; bool first=rw==0; rw=Screen.width; rh=Screen.height; if(first) return; var B9=System.Reflection.BindingFlags.Static|System.Reflection.BindingFlags.Instance|System.Reflection.BindingFlags.Public|System.Reflection.BindingFlags.NonPublic; var o=FindObjectOfType<RenderTextureManager>(); if(o==null) return; float q=SettingsManager.Instance.Data._graphicsSettings.ResolutionQuality; typeof(RenderTextureManager).GetMethod("UpdatePCCustomResolution",B9).Invoke(o,new object[]{Screen.currentResolution,q}); Debug.Log("FTOUCH screen "+rw+"x"+rh); }
 void Update(){ Follow(); if(dev==null&&InputManager.IsSetup){ dev=new FuriPadDevice(); InputManager.AttachDevice(dev); Screen.sleepTimeout=SleepTimeout.NeverSleep; } if(FuriPort.RealPadUsed()) visible=false; }
 void OnGUI(){ if(!visible||Event.current.type!=EventType.Repaint||B.Count<7) return; Layout(); if(st==null){ st=new GUIStyle(GUI.skin.label); st.alignment=TextAnchor.MiddleCenter; st.fontStyle=FontStyle.Bold; }
  Pad(fm>=0?om:new Vector2(S.xMin+U*1.7f,Y0+U*1.7f),fm>=0,move); if(fa>=0) Pad(oa,true,aim);
  foreach(var b in B){ var k=b.k; k.a=b.down?.75f:.30f; Dot(disc,b.p,b.r,b.down?k:new Color(0,0,0,.28f)); Dot(ring,b.p,b.r,new Color(b.k.r,b.k.g,b.k.b,b.down?.95f:.6f)); st.fontSize=(int)(b.r*(b.t.Length>1?.62f:.85f)); GUI.color=b.down?Color.white:new Color(b.k.r,b.k.g,b.k.b,.85f); GUI.Label(R(b.p,b.r),b.t,st); } GUI.color=Color.white; }
 Rect R(Vector2 p,float r){ return new Rect(p.x-r,Screen.height-p.y-r,2f*r,2f*r); }
 void Dot(Texture2D t,Vector2 p,float r,Color c){ GUI.color=c; GUI.DrawTexture(R(p,r),t); }
 void Pad(Vector2 o,bool on,Vector2 v){ Dot(ring,o,U*.95f,new Color(1,1,1,on?.5f:.25f)); Dot(disc,o+v*U*.55f,U*.42f,new Color(1,1,1,on?.5f:.2f)); }
}
public static class FuriView {
 // Furi is framed for 16:9. On narrower screens (4:3, foldables, square) pull the view back; 16:9 and wider stay untouched.
 public const float Wide=16f/9f; public static float amount=.6f; static HashSet<Camera> mine=new HashSet<Camera>();
 public static float Fov(Camera c){ float f=c.fieldOfView,a=c.aspect; if(c.orthographic||a>=Wide-.01f||amount<=0f) return f; return 2f*Mathf.Rad2Deg*Mathf.Atan(Mathf.Tan(f*.5f*Mathf.Deg2Rad)*Mathf.Pow(Wide/a,amount)); }
 static bool Screenish(Camera c){ return Mathf.Abs(c.aspect-(float)Screen.width/Screen.height)<.02f; }
 public static void Pre(Camera c){ if(!c.enabled||c.orthographic||c.cameraType!=CameraType.Game) return; if(c.aspect>=Wide-.01f||amount<=0f||!Screenish(c)){ if(mine.Remove(c)) c.ResetProjectionMatrix(); return; } c.projectionMatrix=Matrix4x4.Perspective(Fov(c),c.aspect,c.nearClipPlane,c.farClipPlane); mine.Add(c); }
}
