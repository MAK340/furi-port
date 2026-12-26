package io.github.mak340.furi;
/** Converts the player's own PC files for Android (libfuriconv). */
final class Conv { static { System.loadLibrary("furiconv"); } static native String bundle(String in,String out,float quality,int threads); static native String startup(String data,String settings,String out,int threads);  }
