#!/usr/bin/env python3
"""Printable car markers IDs 0-3, black square 21 mm, solid cells (no grid lines), 2026-12-09.
Bits from OpenCV (custom_dictionary(8,3), drawMarker), so the patterns are exactly what the vision expects."""
import sys, cv2.aruco as A
from reportlab.lib.pagesizes import A4
from reportlab.lib.units import mm
from reportlab.pdfgen import canvas
SIDE=float(sys.argv[1]) if len(sys.argv)>1 else 21.0
d=A.custom_dictionary(8,3); out=f'car_markers_{SIDE:g}mm_ids0-3_nogrid.pdf'
c=canvas.Canvas(out,pagesize=A4); W,H=A4
c.setTitle(f'MAD76 car markers {SIDE:g} mm, IDs 0-3, no grid')
c.setFont('Helvetica-Bold',13); c.drawString(15*mm,H-18*mm,f'MAD76 car markers, {SIDE:g} mm (black square), custom ArUco 8 markers 3x3 bits, IDs 0-3')
c.setFont('Helvetica',8.5)
c.drawString(15*mm,H-25*mm,f'PRINT AT 100 % / "Actual size" (no "fit to page"). Check: the bar below must measure exactly 50 mm, each black square exactly {SIDE:.1f} mm.')
c.drawString(15*mm,H-29.5*mm,f'Cut along the grey line (keeps a {SIDE/5:.1f} mm white border = 1 cell). Matte paper, no glossy/laminated surface (reflections). Glue flat.')
y=H-40*mm; c.setLineWidth(0.6); c.line(15*mm,y,65*mm,y)
for k in range(6): c.line((15+10*k)*mm,y-1.5*mm,(15+10*k)*mm,y+1.5*mm)
c.drawString(68*mm,y-1*mm,'50 mm check bar (10 mm ticks)')
s=SIDE*mm; cell=s/5; wb=cell; pitch=s+2*wb+9*mm
for cid in range(4):
    img=A.drawMarker(d,cid,5,borderBits=1)   # 5x5, 255 = white
    ytop=H-52*mm-cid*(s+2*wb+16*mm)
    c.setFillGray(0); c.setFont('Helvetica-Bold',10); c.drawString(15*mm,ytop,f'Car {cid}')
    for k in range(5):
        x=15*mm+wb+k*pitch; yb=ytop-4*mm-wb-s
        c.setStrokeGray(0.6); c.setLineWidth(0.4); c.setFillGray(1)
        c.rect(x-wb,yb-wb,s+2*wb,s+2*wb,fill=1,stroke=1)          # grey cut line
        c.setFillGray(0); c.rect(x,yb,s,s,fill=1,stroke=0)        # solid black square
        p=c.beginPath()                                           # all white cells in ONE path -> no seams
        for r in range(5):
            for q in range(5):
                if img[r,q]>127: p.rect(x+q*cell,yb+(4-r)*cell,cell,cell)
        c.setFillGray(1); c.drawPath(p,fill=1,stroke=0)
        c.setFillGray(0); c.setFont('Helvetica',7); c.drawString(x-wb,yb-wb-3.5*mm,f'ID {cid}')
c.setFont('Helvetica-Oblique',7); c.setFillGray(0.4); c.drawString(15*mm,10*mm,'Script: mad-thesis/notes/markers/make_car_markers_nogrid.py (2026-12-09). Bits from OpenCV drawMarker.')
c.showPage(); c.save(); print(out)
