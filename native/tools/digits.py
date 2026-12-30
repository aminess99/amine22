#!/usr/bin/env python3
"""أرقام القميص خريطةَ مسافات: كل بكسل يحمل بُعده عن حافة الرقم، فتبقى الحافة حادة مهما اقتربت الكاميرا. الناتج art/dig.png
   الاستعمال: digits.py الخط.ttf"""
import os, sys
import numpy as np
from PIL import Image, ImageDraw, ImageFont
from scipy.ndimage import distance_transform_edt as edt
K, W, H, SPREAD = 4, 2048, 256, 20  # رسم أكبر 4 مرات ثم تصغير
im = Image.new('L', (W * K, H * K)); d = ImageDraw.Draw(im); c = W * K / 10
f = ImageFont.truetype(sys.argv[1], 100); b = f.getbbox('0'); f = ImageFont.truetype(sys.argv[1], int(100 * H * K * .70 / (b[3] - b[1])))
for i in range(10):
    b = f.getbbox(str(i)); d.text((c * (i + .5) - (b[0] + b[2]) / 2, H * K * .475 - (f.getbbox('0')[1] + f.getbbox('0')[3]) / 2), str(i), 255, font=f)
a = np.asarray(im) > 127; s = (edt(a) - edt(~a)) / K; s = s.reshape(H, K, W, K).mean((1, 3))
Image.fromarray((np.clip(.5 + s / (2 * SPREAD), 0, 1) * 255).round().astype('uint8')).save(os.path.join(os.path.dirname(os.path.abspath(__file__)), '../art/dig.png'))
