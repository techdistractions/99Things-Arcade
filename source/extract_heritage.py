from PIL import Image
from pathlib import Path
import numpy as np
im=np.array(Image.open('HERITAGE_LOGO.png').convert('RGBA')); xs=[12,36,60,100,124,148,208,232,256,296,320,344,384,424,448,472,512,536,560,600,624,648]; tiles=[]
for y in range(10,131,30):
 for x in xs:
  a=im[y:y+25,x:x+20,:3]; p=[]
  for j in range(5):
   for i in range(5):
    c=a[j*5+2,i*4+2]; p.append(0 if max(c)<50 else 3 if min(c)>100 else 1 if c[0]>c[1] else 2)
  if any(p):tiles.append((x,y,p))
# verify exact occupied pixels against source
out=np.zeros(im.shape[:2],bool)
for x,y,p in tiles:
 for j in range(5):
  for i in range(5):
   if p[j*5+i]:out[y+j*5:y+j*5+5,x+i*4:x+i*4+4]=1
assert np.array_equal(out,im[:,:,:3].max(2)>50)
Path('heritage49.h').write_text('/* Exact tile mask extracted from supplied banner.png. */\nstatic const struct {int x,y; unsigned char p[25];} heritage_tiles[]={\n'+''.join('{%d,%d,{%s}},\n'%(x,y,','.join(map(str,p))) for x,y,p in tiles)+'};\n')
print(len(tiles),'tiles verified')
