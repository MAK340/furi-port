#if TEST
using System; using System.IO; using System.Linq; using System.Collections; using System.Collections.Generic; using UnityEngine;
// test tour: loads each level, jumps to the arena, lets the boss attack, skips phases; writes tour/log.txt + jpgs
public class FuriTour : MonoBehaviour { static string dir; static Dictionary<string,int> err=new Dictionary<string,int>(); static StreamWriter w;
 public static void Begin(string levels,int phases){ dir=Application.persistentDataPath+"/tour"; Directory.CreateDirectory(dir); w=new StreamWriter(dir+"/log.txt",true){AutoFlush=true}; var g=new GameObject("FuriTour"); DontDestroyOnLoad(g); Application.logMessageReceived+=(m,s,t)=>{ if(t==LogType.Error||t==LogType.Exception||t==LogType.Assert){ var k=(m.Length>170?m.Substring(0,170):m).Replace("\n"," ")+(t==LogType.Exception&&s!=null?" @ "+s.Split('\n').FirstOrDefault():""); int n; err.TryGetValue(k,out n); err[k]=n+1; } }; g.AddComponent<FuriTour>().StartCoroutine(Run(levels.Split(','),phases)); }
 static void L(string s){ w.WriteLine(s); }
 static GameManager G { get { return UnitySingleton<GameManager>.IsReady?UnitySingleton<GameManager>.Instance:null; } }
 static IEnumerator Shot(string n,float sec){ int f=Time.frameCount; float t=Time.realtimeSinceStartup,worst=0; while(Time.realtimeSinceStartup-t<sec){ worst=Mathf.Max(worst,Time.unscaledDeltaTime); yield return null; } float fps=(Time.frameCount-f)/(Time.realtimeSinceStartup-t);
  yield return new WaitForEndOfFrame(); var x=ScreenCapture.CaptureScreenshotAsTexture(); File.WriteAllBytes(dir+"/"+n+".jpg",x.EncodeToJPG(80)); Destroy(x);
  var bad=FindObjectsOfType<Renderer>().Where(q=>q.isVisible).SelectMany(q=>q.sharedMaterials.Where(m=>m&&(m.shader==null||!m.shader.isSupported||m.shader.name.Contains("InternalError"))).Select(m=>m.name+"["+(m.shader?m.shader.name:"null")+"] on "+q.name)).Distinct().Take(6).ToArray();
  var g=G; L(n+" state="+(g?g.gameState+"/"+g.gameSubState:"-")+" fps="+fps.ToString("F1")+" worst="+(int)(worst*1000)+"ms memMB="+(int)(UnityEngine.Profiling.Profiler.GetTotalAllocatedMemoryLong()>>20)+(bad.Length>0?" BADMAT "+string.Join("; ",bad):"")); }
 static IEnumerator Until(Func<bool> c,float max){ float t=Time.realtimeSinceStartup; while(Time.realtimeSinceStartup-t<max){ bool ok=false; try{ ok=c(); }catch{} if(ok) yield break; yield return null; } L("  timeout after "+max+"s"); }
 static void Try(string n,Action a){ try{ a(); }catch(Exception e){ L("  "+n+" EXC "+e.Message); } }
 static void Errs(){ foreach(var k in err) L("  ERR "+k.Value+"x "+k.Key); err.Clear(); }
 static IEnumerator Run(string[] lv,int phases){ foreach(var l in lv){ L("## "+l+" "+DateTime.Now.ToString("HH:mm:ss")); err.Clear(); float t0=Time.realtimeSinceStartup; Try("load",()=>UnitySingleton<GlobalGameManager>.Instance.LoadTestLevel(l)); yield return new WaitForSecondsRealtime(4);
   yield return Until(()=>G!=null&&UnitySingleton<GlobalGameManager>.Instance.LoadingState==LoadingState.LevelReady&&G.gameState!=GameState.None&&G.gameSubState==GameSubState.Normal,75); L("  loaded in "+(Time.realtimeSinceStartup-t0).ToString("F0")+"s"); yield return Shot(l+"_0start",4);
   if(phases>0){ Try("arena",()=>GameEventManager.RequestChangeGameState(GameState.Arena)); yield return new WaitForSecondsRealtime(1.5f); yield return Until(()=>G.gameState==GameState.Arena&&G.gameSubState==GameSubState.Normal,25);
    Try("god",()=>{ var p=UnitySingleton<PawnManager>.Instance.GetPlayerPawn(); if(p!=null&&!p.godMode) GameEventManager.ToggleGodMode(); }); yield return new WaitForSecondsRealtime(4);
    for(int i=1;i<=phases;i++){ yield return Shot(l+"_p"+i+"a",4); yield return Shot(l+"_p"+i+"b",4); if(G==null||G.gameState!=GameState.Arena) break; if(i<phases){ Try("skip",()=>GameEventManager.SkipPhase()); yield return new WaitForSecondsRealtime(2); yield return Until(()=>G.gameSubState==GameSubState.Normal,18); } } }
   Errs(); }
  L("TOUR DONE "+DateTime.Now.ToString("HH:mm:ss")); File.WriteAllText(dir+"/done","1"); Time.timeScale=0; }
}
#endif
