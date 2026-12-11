import cv2
from reportlab.lib.pagesizes import A4
from reportlab.lib.units import mm
from reportlab.pdfgen import canvas
d=cv2.aruco.custom_dictionary(8,3); S=40.0; q=S/5*mm
POS={6:('TOP LEFT',0.10,1.44),5:('TOP RIGHT',2.00,1.44),4:('BOTTOM LEFT',0.10,0.11),7:('BOTTOM RIGHT',2.00,0.11)}
c=canvas.Canvas('frame_markers_4567_40mm_trackF.pdf',pagesize=A4); W,H=A4; c.setTitle('Frame markers 4 5 6 7, 40 mm, track F')
c.setFont('Helvetica-Bold',14); c.drawString(15*mm,H-16*mm,'Frame markers 4, 5, 6, 7 for track F (40 mm, print at 100 %)')
c.setFont('Helvetica',9); c.drawString(15*mm,H-22*mm,'Start line at the top. Cut along the gray line (60 mm). The ticks show the centre: put them on the lines of the crosshair.')
y=H-29*mm; c.line(15*mm,y,115*mm,y)
for k in range(11): c.line((15+10*k)*mm,y-1.2*mm,(15+10*k)*mm,y+1.2*mm)
c.drawString(118*mm,y-1*mm,'must be exactly 100 mm')
def marker(cx,cy,i):
    g=cv2.aruco.drawMarker(d,i,5,borderBits=1)>127; x,yy=cx-S/2*mm,cy-S/2*mm
    c.setStrokeColorRGB(.6,.6,.6); c.setLineWidth(.4); c.rect(cx-30*mm,cy-30*mm,60*mm,60*mm)
    c.setStrokeColorRGB(0,0,0)
    for dx,dy in((1,0),(-1,0),(0,1),(0,-1)): c.line(cx+dx*27.5*mm,cy+dy*27.5*mm,cx+dx*30*mm,cy+dy*30*mm)
    c.setFillColorRGB(0,0,0)
    for r in range(5):
        for k in range(5):
            if not g[r,k]: c.rect(x+k*q,yy+(4-r)*q,q,q,stroke=0,fill=1)
    n,a,b=POS[i]; c.setFont('Helvetica-Bold',13); c.drawCentredString(cx,cy+38*mm,'Marker %d: %s'%(i,n)); c.setFont('Helvetica',10); c.drawCentredString(cx,cy+33*mm,'s1 = %.2f, s2 = %.2f'%(a,b))
for i,(cx,cy) in {6:(58,222),5:(152,222),4:(58,135),7:(152,135)}.items(): marker(cx*mm,cy*mm,i)
# placement sketch
x0,y0,k=55*mm,18*mm,48*mm
c.setFillColorRGB(.06,.32,.2); c.rect(x0,y0,2.10*k,1.55*k,stroke=0,fill=1); import yaml
p=yaml.safe_load(open('trackparams_F1.yaml'))['/mad/track']['ros__parameters']
def poly(a,col):
    P=c.beginPath(); P.moveTo(x0+p[a+'1'][0]*k,y0+p[a+'2'][0]*k)
    for u,v in zip(p[a+'1'],p[a+'2']): P.lineTo(x0+u*k,y0+v*k)
    c.setFillColorRGB(*col); P.close(); c.drawPath(P,stroke=0,fill=1)
poly('sl',(.2,.2,.22)); poly('sr',(.06,.32,.2))
for i,(n,a,b) in POS.items():
    X,Y=x0+a*k,y0+b*k; c.setFillColorRGB(1,1,1); c.rect(X-3*mm,Y-3*mm,6*mm,6*mm,stroke=0,fill=1); c.setFillColorRGB(0,0,0); c.setFont('Helvetica-Bold',11); c.drawCentredString(X,Y-1.4*mm,str(i))
c.setFillColorRGB(1,1,1); sx=x0+.56*k; c.rect(sx,y0+1.206*k,1.2*mm,.18*k,stroke=0,fill=1); c.setFont('Helvetica',8); c.drawString(sx+4*mm,y0+1.27*k,'start  ->')
c.setFillColorRGB(0,0,0); c.setFont('Helvetica',8); c.drawString(15*mm,9*mm,'Vision: ros2 launch mbmad madpicam.launch s1_min:=0.10 s1_max:=2.00 s2_min:=0.11 s2_max:=1.44')
c.save()
