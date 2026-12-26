using System; using System.Collections.Generic; using System.IO; using UnityEngine; using UnityEngine.SceneManagement;
// Starts everything the port adds to the running game.
public class FuriHost : MonoBehaviour { static bool made;
 public static void Make(){ if(made) return; made=true; var g=new GameObject("FuriHost"); DontDestroyOnLoad(g); g.AddComponent<FuriHost>(); FuriTouch.Make(g); Camera.onPreCull+=FuriView.Pre; Camera.onPreCull+=FuriTrim.Pre;
#if TEST
  g.AddComponent<FuriDebug>(); Camera.onPreCull+=FuriDebug.Hdr;
#endif
 }
 // ---- first start: begin on the one of Furi's own quality levels that suits the device; the player can change it in the game ----
 int first=-1; void Awake(){ string q=Environment.GetEnvironmentVariable("FURI_QUALITY"); if(!string.IsNullOrEmpty(q)) int.TryParse(q,out first); Application.logMessageReceived+=Log; file=Application.persistentDataPath+"/session.txt"; try{ File.WriteAllText(file,""); }catch(Exception){} Line("GPU "+SystemInfo.graphicsDeviceName+" | "+SystemInfo.graphicsDeviceVersion+" | screen "+Screen.width+"x"+Screen.height+" "+Screen.dpi+" dpi | memory "+SystemInfo.systemMemorySize+" MB"); }
 void Quality(){ if(first<0||!SettingsManager.IsAvailable||SettingsManager.Instance.Data==null) return; int q=first; first=-1; SettingsManager.Instance.Data._graphicsSettings.CurrentQuality=q; SettingsManager.Instance.NotifyChange(); TweakablesQualitySettings.OnCurrentQualitySettingsHasChanged?.Invoke(); Line("first start: quality "+(q==0?"High":"Low")); }
 // ---- a short record of each level for test reports: average speed, slowest frame, errors. No personal data, never sent anywhere by itself ----
 string file,scene=""; int frames,errs; float time,worst,wait; Dictionary<string,int> seen=new Dictionary<string,int>();
 void Line(string s){ try{ using(var w=new StreamWriter(file,true)) w.WriteLine(s); }catch(Exception){} }
 void Log(string m,string st,LogType t){ if(t!=LogType.Error&&t!=LogType.Exception||errs>=40) return; string k=(m.Length>160?m.Substring(0,160):m).Replace("\n"," "); if(k.Contains("Steam")||k.Contains("ideo")||seen.ContainsKey(k)) return; seen[k]=1; errs++; if(t==LogType.Exception&&st!=null){ int e=st.IndexOf('\n'); k+=" @ "+(e>0?st.Substring(0,e):st); } Line("  error: "+k); }
 void Flush(){ if(time>5f) Line(scene+": "+(frames/time).ToString("F1")+" fps average, slowest frame "+(int)(worst*1000f)+" ms, "+(int)time+" s, "+Screen.width+"x"+Screen.height+", quality "+Q()); frames=0; time=0f; worst=0f; }
 static string Q(){ try{ return SettingsManager.Instance.Data._graphicsSettings.CurrentQuality.ToString(); }catch(Exception){ return "?"; } }
 void Update(){ if(first>=0) Quality(); string n=SceneManager.GetActiveScene().name; if(n!=scene){ Flush(); scene=n; wait=3f; } float d=Time.unscaledDeltaTime; if(wait>0f){ wait-=d; return; } frames++; time+=d; if(d>worst) worst=d; if(time>60f) Flush(); }
 void OnApplicationPause(bool p){ if(p) Flush(); else wait=1f; }
}
