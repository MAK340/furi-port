package io.github.mak340.furi;
public final class Native { static { System.loadLibrary("il2cpp"); } static native String run(String dataDir,String cmd,String arg); }
