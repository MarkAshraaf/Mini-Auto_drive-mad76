#!/usr/bin/env python3
"""One-page PDF: two ways to fit a 3x3 ArUco car marker into 21 mm (2026-12-09). Drawn at real size."""
import cv2.aruco as A
from reportlab.lib.pagesizes import A4
from reportlab.lib.units import mm
from reportlab.pdfgen import canvas
d=A.custom_dictionary(8,3)
bits=A.Dictionary_getBitsFromByteList(d.bytesList[0:1],3)  # car 0
c=canvas.Canvas('marker_size_explained_21mm.pdf',pagesize=A4); W,H=A4
def marker(x,y,black,white):
    """x,y = lower-left of the black square [pt]; black = black square side, white = white edge width."""
    c.setFillGray(1); c.setStrokeGray(0.6); c.setLineWidth(0.4)
    c.rect(x-white,y-white,black+2*white,black+2*white,fill=1,stroke=1)
    cell=black/5; c.setFillGray(0); c.rect(x,y,black,black,fill=1,stroke=0)
    c.setFillGray(1)
    for r in range(3):
        for k in range(3):
            if bits[r,k]: c.rect(x+(k+1)*cell,y+(3-r)*cell,cell,cell,fill=1,stroke=0)
def dim(x1,x2,y,text):
    c.setStrokeGray(0.2); c.setLineWidth(0.5); c.line(x1,y,x2,y); c.line(x1,y-2,x1,y+2); c.line(x2,y-2,x2,y+2)
    c.setFillGray(0); c.setFont('Helvetica',8); c.drawCentredString((x1+x2)/2,y-9,text)
c.setFont('Helvetica-Bold',15); c.drawString(20*mm,H-22*mm,'Car marker 21 mm: two ways to print it')
c.setFont('Helvetica',9.5)
txt=['An ArUco marker = black square with 3x3 bits inside. Across the black square there are 5 cells:',
     '1 black border cell + 3 bits + 1 black border cell. Around it a WHITE EDGE is needed (about 1 cell),',
     'otherwise the detector cannot find the black square on the dark floor.',
     'Both versions below are drawn at REAL SIZE (print at 100 %) and show car marker ID 0.']
for i,t in enumerate(txt): c.drawString(20*mm,H-(32+5*i)*mm,t)
# version A: 21 mm overall incl. white edge -> black 15 mm
yA=H-110*mm; xA=40*mm; bA=21*mm*5/7; wA=bA/5
marker(xA,yA,bA,wA); dim(xA-wA,xA+bA+wA,yA-wA-6*mm,'21 mm total'); dim(xA,xA+bA,yA+bA+wA+4*mm,'black %.1f mm'%(bA/mm))
c.setFont('Helvetica-Bold',11); c.drawString(xA-wA,yA+bA+wA+14*mm,'A: white edge INSIDE the 21 mm')
c.setFont('Helvetica',9)
for i,t in enumerate(['black square %.1f mm'%(bA/mm),'one cell %.1f mm'%(bA/5/mm),'at the ceiling: about 2.0 px per cell (calc)','= smaller, harder to read']):
    c.drawString(xA-wA,yA-wA-18*mm-5*mm*i,t)
# version B: black 21 mm, white edge outside
xB=120*mm; bB=21*mm; wB=bB/5
marker(xB,yA,bB,wB); dim(xB,xB+bB,yA-wB-6*mm,'black 21.0 mm'); dim(xB-wB,xB+bB+wB,yA+bB+wB+4*mm,'%.1f mm with white edge'%((bB+2*wB)/mm))
c.setFont('Helvetica-Bold',11); c.drawString(xB-wB,yA+bB+wB+14*mm,'B: BLACK square = 21 mm (white edge outside)')
c.setFont('Helvetica',9)
for i,t in enumerate(['black square 21.0 mm','one cell 4.2 mm (+40 % vs A)','at the ceiling: about 2.6-2.9 px per cell (measured/calc)','= bigger cells, easier to read']):
    c.drawString(xB-wB,yA-wB-18*mm-5*mm*i,t)
y=H-170*mm; c.setFont('Helvetica-Bold',11); c.drawString(20*mm,y,'Which one do we use?')
c.setFont('Helvetica',9.5)
for i,t in enumerate(['- The printable file notes/markers/car_markers_21mm_ids0-3.pdf (26 Nov) is ALREADY version B:',
    '  black square exactly 21.0 mm, cut line with a 4.2 mm white edge outside (= 29.4 mm total).',
    '- In the camera image (ceiling, 2026-12-07/09) the black square measures about 13 px = about 19-21 mm (calc),',
    '  which matches version B. So printing "bigger inside the same 21 mm" gives NO extra gain, unless the',
    '  markers on the cars were printed or cut differently.',
    '- Check with a ruler on the car: one side of the BLACK square should be 21 mm.',
    '- More pixels per cell only come from a bigger black square (e.g. 24 mm: 93.7 % found without the new',
    '  vision options), a lens with longer focal length, or the camera closer to the floor.']):
    c.drawString(20*mm,y-7*mm-5*mm*i,t)
c.setFont('Helvetica-Oblique',8); c.setFillGray(0.4)
c.drawString(20*mm,15*mm,'Mark Aziz, MAD76 thesis, 2026-12-09. calc = calculated, measured = from camera images.')
c.showPage(); c.save()
