import wave, json, struct
sil=[(0,0.362083),(4.03929,4.92587),(7.28133,7.75508),(10.4353,11.1965),(12.3146,12.9996),(14.9624,15.8035),(17.73,18.1616),(19.482,19.8078),(20.7087,21.2547),(22.6235,23.0271),(24.7168,25.8932),(28.3912,28.9936),(30.5872,31.2467),(33.0113,33.3671),(34.9182,35.4523),(38.1538,38.9868),(41.1365,41.5484),(44.1199,44.507),(44.9027,45.4562),(46.2449,46.52)]
line_ends={4.03929,10.4353,14.9624,24.7168,30.5872,38.1538}
w=wave.open('vo_raw.wav'); sr=w.getframerate(); data=w.readframes(w.getnframes())
S=lambda t:int(t*sr)*2
out=bytearray(b'\0'*S(0.5)); lines=[]; cur=None
for i in range(len(sil)-1):
    a=sil[i][1]-0.03; b=sil[i+1][0]+0.05
    if cur is None: cur=len(out)/2/sr
    out+=data[S(a):S(b)]
    if sil[i+1][0] in line_ends or i==len(sil)-2:
        lines.append([round(cur,3),round(len(out)/2/sr,3)]); cur=None
        out+=b'\0'*S(0.25)
    else: out+=b'\0'*S(0.1)
out+=b'\0'*S(1.6)
o=wave.open('vo.wav','wb'); o.setnchannels(1); o.setsampwidth(2); o.setframerate(sr); o.writeframes(bytes(out))
json.dump(lines,open('lines.json','w')); print(lines, len(out)/2/sr)
