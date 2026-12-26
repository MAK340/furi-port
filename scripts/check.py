import zipfile,hashlib,os,sys
z=zipfile.ZipFile(sys.argv[1]); g=r'C:\Program Files (x86)\Steam\steamapps\common\Furi'; own={}
for p,_,fs in os.walk(g):
    for f in fs:
        q=os.path.join(p,f); own.setdefault(os.path.getsize(q),[]).append(q)
for i in z.infolist():
    if i.file_size in own and i.file_size>0:
        h=hashlib.md5(z.read(i)).hexdigest()
        for q in own[i.file_size]:
            if hashlib.md5(open(q,'rb').read()).hexdigest()==h: print('SAME AS PC FURI:',i.filename,'=',q[len(g):])
from collections import Counter; c=Counter(); 
for i in z.infolist(): c['/'.join(i.filename.split('/')[:3])]+=i.file_size
for k,v in c.most_common(16): print(k,v)
print([i.filename for i in z.infolist() if 'Assembly-CSharp' in i.filename or i.filename.endswith(('.bundle','.wem','.bnk'))])
