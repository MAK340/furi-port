package io.github.mak340.furi;
import android.content.Intent; import android.os.Bundle; import android.system.Os; import com.unity3d.player.UnityPlayerActivity; import java.io.File;
/** Runs the game in its own process. The launcher hands over where the player's files are. */
public class FuriActivity extends UnityPlayerActivity {
  String pack;
  @Override protected void onCreate(Bundle b){ Intent i=getIntent(); i.removeExtra("unity"); /* engine options never come from outside */ String d=i.getStringExtra("dir"),c=i.getStringExtra("code"),l=i.getStringExtra("data"); pack=i.getStringExtra("pack"); boolean ok=d!=null&&c!=null&&l!=null&&pack!=null&&new File(pack).isFile();
    if(ok) try{ Os.setenv("FURI_DIR",d,true); Os.setenv("FURI_CODE",c,true); Os.setenv("FURI_DATA",l,true); String q=i.getStringExtra("quality"); Os.setenv("FURI_QUALITY",q==null?"":q,true); }catch(Exception e){ ok=false; }
    if(!ok) pack=null; super.onCreate(b); if(!ok){ startActivity(new Intent(this,FuriLauncher.class)); finish(); } }
  /** Unity reads its start-up files from this archive: the engine's own plus the player's converted ones. */
  @Override public String getPackageCodePath(){ return pack!=null?pack:super.getPackageCodePath(); }
}
