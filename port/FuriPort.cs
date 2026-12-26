using System; using System.Collections.Generic; using System.Reflection; using InControl; using UnityEngine;
public static class FuriPort {
 // any pad InControl does not know: treat as Xbox layout (Android normalises key codes)
 public static void AnyPad(InputDeviceProfile p){ FuriHost.Make(); var B=BindingFlags.Instance|BindingFlags.Public|BindingFlags.NonPublic; var t=typeof(InputDeviceProfile);
  t.GetProperty("LastResortMatchers",B).GetSetMethod(true).Invoke(p,new object[]{ new InputDeviceMatcher[]{ new InputDeviceMatcher{ NamePattern="^(?!virtual|uinput|gpio|.*finger|.*keypad).+" } } });
  var l=new List<InputControlMapping>(p.ButtonMappings);
  Action<string,InputControlType,InputControlSource> add=(n,c,s)=>l.Add(new InputControlMapping{Name=n,Target=c,Source=s});
  add("L2",InputControlType.LeftTrigger,new InputControlSource(InputControlSourceType.Button,6)); add("R2",InputControlType.RightTrigger,new InputControlSource(InputControlSourceType.Button,7));
  add("Up",InputControlType.DPadUp,new InputControlSource(KeyCode.UpArrow)); add("Down",InputControlType.DPadDown,new InputControlSource(KeyCode.DownArrow)); add("Left",InputControlType.DPadLeft,new InputControlSource(KeyCode.LeftArrow)); add("Right",InputControlType.DPadRight,new InputControlSource(KeyCode.RightArrow));
  t.GetProperty("ButtonMappings",B).GetSetMethod(true).Invoke(p,new object[]{l.ToArray()}); }
 // Android sends pad buttons as key events (and touches as mouse clicks): with a pad present they must not switch the game to keyboard/mouse mode
 public static bool RealPad(){ var d=InputManager.Devices; if(d!=null) for(int i=0;i<d.Count;i++) if(d[i]!=InputDevice.Null&&d[i]!=FuriTouch.Dev) return true; return false; }
 public static bool RealPadUsed(){ var d=InputManager.Devices; if(d!=null) for(int i=0;i<d.Count;i++) if(d[i]!=InputDevice.Null&&d[i]!=FuriTouch.Dev&&(d[i].AnyButtonIsPressed||d[i].Direction.Vector.sqrMagnitude>.2f)) return true; return false; }
 public static bool IsRealKey(Event e){ return e.isKey&&!RealPad()&&e.keyCode!=KeyCode.Escape&&e.keyCode!=KeyCode.None; }
 public static bool IsRealMouse(int b){ return Input.GetMouseButton(b)&&!RealPad()&&Input.touchCount==0&&Time.realtimeSinceStartup-FuriTouch.lastTouch>1f; }
 // the picture always follows the real screen (folding, external displays, settings copied from another device)
 public static void NoSetResolution(int w,int h,bool f,int r){ }
 public static Resolution RealScreen(Resolution r){ r.width=Screen.width; r.height=Screen.height; return r; }
 // hold Y with no aim stick: aim at the current enemy
 static MethodInfo ed; static FieldInfo cr;
 public static void AutoAim(MonoBehaviour pc,bool held,ref float x,ref float y){ if(!held||x!=0f||y!=0f) return; if(ed==null){ var B=BindingFlags.Instance|BindingFlags.Public|BindingFlags.NonPublic; for(var t=pc.GetType();t!=null&&(ed==null||cr==null);t=t.BaseType){ if(ed==null) ed=t.GetMethod("GetEnemyDirection",B|BindingFlags.DeclaredOnly); if(cr==null) cr=t.GetField("currentControlReferenceGO",B|BindingFlags.DeclaredOnly); } }
  var g=(GameObject)cr.GetValue(pc); var d=(Vector3)ed.Invoke(pc,null); d.y=0f; if(d.sqrMagnitude<1e-4f) return; d=g.transform.InverseTransformDirection(d); d.y=0f; d.Normalize(); x=d.x; y=d.z; }
}
