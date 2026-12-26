using System.Collections.Generic; using HighlightingSystem; using UnityEngine;
// Leaves out full-screen steps while they have nothing to do. The picture is the same; phones pay a lot for every extra copy.
public static class FuriTrim { public static bool off;
 class Cam { public HighlightingRenderer hl; public HighlightingBlitter hb; public CC_BrightnessContrastGamma bcg; public bool hlOn,bcgOn; }
 static Dictionary<int,Cam> cams=new Dictionary<int,Cam>(); static float next; static ShadowQuality was; static bool cut;
 // an outline is on, fading, flashing, or something has to hide one
 static bool Highlighted(){ var l=HighlightingBase.highlighters; if(l==null) return false; int f=Time.frameCount; for(int i=0;i<l.Count;i++){ var h=l[i]; if(h.flashing||h.constantly||h.transitionActive||h._once==f||h.occluder) return true; } return false; }
 public static void Pre(Camera c){ if(Time.unscaledTime>next){ next=Time.unscaledTime+2f; Back(); cams.Clear(); Shadows(); } if(off) return; int id=c.GetInstanceID(); Cam k; if(!cams.TryGetValue(id,out k)){ k=new Cam{hl=c.GetComponent<HighlightingRenderer>(),hb=c.GetComponent<HighlightingBlitter>(),bcg=c.GetComponent<CC_BrightnessContrastGamma>()}; k.hlOn=k.hl&&k.hl.enabled; k.bcgOn=k.bcg&&k.bcg.enabled; cams[id]=k; }
  if(k.hlOn&&k.hl){ bool on=Highlighted(); if(k.hl.enabled!=on) k.hl.enabled=on; if(k.hb&&k.hb.enabled!=on) k.hb.enabled=on; }
  if(k.bcgOn&&k.bcg){ var b=k.bcg; bool on=b.brightness!=0f||b.contrast!=0f||b.gamma!=1f; if(b.enabled!=on) b.enabled=on; } }
 // hand everything back before looking again, so changes made by the game are seen
 static void Back(){ foreach(var k in cams.Values){ if(k.hlOn&&k.hl){ k.hl.enabled=true; if(k.hb) k.hb.enabled=true; } if(k.bcgOn&&k.bcg) k.bcg.enabled=true; } }
 // shadows that reach 0 metres still cost a shadow map and a full-screen pass
 static void Shadows(){ if(cut&&(off||QualitySettings.shadowDistance>0f)){ cut=false; if(QualitySettings.shadows==ShadowQuality.Disable) QualitySettings.shadows=was; } else if(!off&&QualitySettings.shadowDistance<=0f&&QualitySettings.shadows!=ShadowQuality.Disable){ was=QualitySettings.shadows; cut=true; QualitySettings.shadows=ShadowQuality.Disable; } }
}
