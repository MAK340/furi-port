#!/bin/sh
# usage: build-port.sh <Furi_Data/Managed> <publicised Assembly-CSharp-firstpass.dll> [out folder]
# The second file is the player's own assembly with the fields of HighlightingSystem made public; it is only used for compiling.
set -e; M=$1; P=$2; O=${3:-build}; mkdir -p "$O/test"; cd "$(dirname "$0")/.."
R=""; for x in mscorlib System System.Core netstandard UnityEngine.CoreModule UnityEngine.IMGUIModule UnityEngine.TextRenderingModule UnityEngine.InputLegacyModule UnityEngine.ImageConversionModule UnityEngine.ScreenCaptureModule Assembly-CSharp Unity.Addressables Unity.ResourceManager; do R="$R -r:$M/$x.dll"; done
S="port/FuriPort.cs port/FuriHost.cs port/FuriTouch.cs port/FuriDebug.cs port/FuriGrass.cs port/FuriTour.cs port/FuriTrim.cs"
mcs -target:library -noconfig -nostdlib $R -r:"$P" $S -out:"$O/FuriPort.dll"
mcs -target:library -define:TEST -noconfig -nostdlib $R -r:"$P" $S -out:"$O/test/FuriPort.dll"
