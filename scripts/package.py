# packs the app: Unity shell + interpreter runtime + sound engine + converter + launcher data
# usage: asml.py <project root> <libAkSoundEngine.so> <FuriPort.dll> <out.apk>
import zipfile,sys,os,re,time,glob
r,ak,port,out=sys.argv[1:5]; w=r+r"\hybridclr"; sh=zipfile.ZipFile(r+r"\shader-test\Out\shell64.apk"); D="assets/bin/Data/"; put={}; R=lambda p:open(p,"rb").read()
for p,_,fs in os.walk(w+r"\data"):
    for f in fs: q=os.path.join(p,f); put[D+"Managed/"+os.path.relpath(q,w+r"\data").replace("\\","/")]=R(q)
L="lib/arm64-v8a/"; put[L+"libil2cpp.so"]=R(w+r"\out\libil2cpp.stripped.so"); put[L+"libAkSoundEngine.so"]=R(ak); put[L+"libfuriconv.so"]=R(r+r"\conv\libfuriconv.so")
# CVE-2025-59489: the same change Unity's own patcher makes, so no native library can be named from outside
bad,good=b"xrsdk-pre-init-library",b"8rsdk-pre-init-library"; u=sh.read(L+"libunity.so"); assert bad in u; put[L+"libunity.so"]=u.replace(bad,good); print("CVE-2025-59489 strings changed:",u.count(bad))
# build paths inside the runtime name the Windows user: replace it with a neutral word of the same length
user=os.path.basename(os.path.expanduser("~")).encode(); put[L+"libil2cpp.so"]=put[L+"libil2cpp.so"].replace(b"\\Users\\"+user,b"\\Users\\"+(b"builder"*4)[:len(user)])
put["assets/furi/code.txt"]=R(w+r"\pk\code.txt"); put["assets/furi/FuriPort.dll"]=R(port); put["assets/update.txt"]=(sys.argv[5] if len(sys.argv)>5 else "https://api.github.com/repos/MAK340/furi-port/releases?per_page=10").encode(); put["assets/licences.txt"]=R(r+r"\release\licences.txt")
for x in glob.glob(w+r"\code\aot\*.dll"): put["assets/furi/aot/"+os.path.basename(x)]=R(x)
for x in glob.glob(w+r"\pk\set\*.bin"): put["assets/furi/set/"+os.path.basename(x)]=R(x)
# Unity unpacks its metadata again only when this date changes
put[D+"boot.config"]=re.sub(rb"buildDate=\d+",b"buildDate=%d"%(621355968000000000+int(time.time()*10**7)),sh.read(D+"boot.config")).replace(bad,good)
libc=sh.getinfo(L+"libunity.so").compress_type
with zipfile.ZipFile(out,"w",zipfile.ZIP_DEFLATED) as o:
    for i in sh.infolist():
        if i.filename.startswith("META-INF/") or i.filename in put or i.filename.startswith(D+"Managed/"): continue
        o.writestr(i.filename,sh.read(i),compress_type=i.compress_type)
    for n,c in put.items(): o.writestr(n,c,compress_type=libc if n.startswith("lib/") else zipfile.ZIP_DEFLATED)
print("packed",os.path.getsize(out),len(put))
