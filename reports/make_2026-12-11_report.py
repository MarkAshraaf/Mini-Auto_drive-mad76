# Builds 2026-12-11_small_marker_tests.pdf (run from ~/src/mad-thesis/reports after fig_2026-12-11/make_figs_2026-12-11.py)
# All numbers are MEASURED (results/runs/*_console.txt, pedal_analysis.py, offline scripts in
# results/small_marker_2026-12-07/offline/) unless marked as calculated.
from reportlab.lib.pagesizes import A4
from reportlab.lib import colors
from reportlab.lib.units import mm
from reportlab.lib.styles import getSampleStyleSheet, ParagraphStyle
from reportlab.platypus import SimpleDocTemplate, Paragraph, Spacer, Table, TableStyle, Image, PageBreak, KeepTogether

OUT = '2026-12-11_small_marker_tests.pdf'
F = 'fig_2026-12-11/'
BLUE = colors.HexColor('#2a78d6'); INK = colors.HexColor('#222222'); MUTED = colors.HexColor('#666666')
RULE = colors.HexColor('#d0d0d0'); HEAD_BG = colors.HexColor('#eef3fb'); HIGHLIGHT = colors.HexColor('#e3eefc')
ss = getSampleStyleSheet()
TITLE = ParagraphStyle('T', parent=ss['Title'], fontName='Helvetica-Bold', fontSize=16, textColor=INK, spaceAfter=2)
H1 = ParagraphStyle('H1', parent=ss['Heading1'], fontName='Helvetica-Bold', fontSize=13, textColor=BLUE, spaceBefore=8, spaceAfter=4)
H2 = ParagraphStyle('H2', parent=ss['Heading2'], fontName='Helvetica-Bold', fontSize=10.5, textColor=INK, spaceBefore=7, spaceAfter=3)
P = ParagraphStyle('P', parent=ss['BodyText'], fontName='Helvetica', fontSize=9, leading=12.5, textColor=INK, spaceAfter=4)
SMALL = ParagraphStyle('S', parent=P, fontSize=7.5, leading=9.5, textColor=MUTED)
CELL = ParagraphStyle('C', parent=P, fontSize=7.8, leading=9.6, spaceAfter=0)
CELLB = ParagraphStyle('CB', parent=CELL, fontName='Helvetica-Bold')
BUL = ParagraphStyle('B', parent=P, leftIndent=12, bulletIndent=2, spaceAfter=2)

def b(t): return Paragraph(t, BUL, bulletText='•')
def c(t, bold=False): return Paragraph(t, CELLB if bold else CELL)
def table(rows, widths, hl=()):
    data = [[c(x, bold=(i == 0)) for x in r] for i, r in enumerate(rows)]
    t = Table(data, colWidths=widths, repeatRows=1)
    st = [('GRID', (0, 0), (-1, -1), 0.4, RULE), ('VALIGN', (0, 0), (-1, -1), 'TOP'),
          ('LEFTPADDING', (0, 0), (-1, -1), 3), ('RIGHTPADDING', (0, 0), (-1, -1), 3),
          ('TOPPADDING', (0, 0), (-1, -1), 2), ('BOTTOMPADDING', (0, 0), (-1, -1), 2),
          ('BACKGROUND', (0, 0), (-1, 0), HEAD_BG)]
    for r in hl: st.append(('BACKGROUND', (0, r), (-1, r), HIGHLIGHT))
    t.setStyle(TableStyle(st)); return t
def box(paras):
    t = Table([[paras]], colWidths=[174 * mm])
    t.setStyle(TableStyle([('BOX', (0, 0), (-1, -1), 0.8, BLUE), ('BACKGROUND', (0, 0), (-1, -1), HIGHLIGHT),
                           ('LEFTPADDING', (0, 0), (-1, -1), 6), ('RIGHTPADDING', (0, 0), (-1, -1), 6),
                           ('TOPPADDING', (0, 0), (-1, -1), 4), ('BOTTOMPADDING', (0, 0), (-1, -1), 4)]))
    return t
def img(path, w):
    from reportlab.lib.utils import ImageReader
    iw, ih = ImageReader(path).getSize(); return Image(path, width=w, height=w * ih / iw)

s = []
s.append(Paragraph('Small car markers (21 mm) from the ceiling camera: test results', TITLE))
s.append(Paragraph('Mark Aziz, bachelor thesis MAD76 (Prof. F. Tr&auml;nkle, U. Ingelfinger) &nbsp;|&nbsp; Lab tests 11 Dec 2026 &nbsp;|&nbsp; all values measured on the real system unless marked otherwise', SMALL))
s.append(Spacer(1, 4))
s.append(box([Paragraph('<b>Summary</b>', P),
    b('<b>Part 1 &ndash; Reference (H0):</b> car 0 is found in 93.8 % of the frames; the locate probability is 1 only 81 % of the time. Every missed frame makes the controller brake briefly (pedal jolt).'),
    b('<b>Part 2 &ndash; Suggested OpenCV changes (H1&ndash;H4):</b> zoom off, minMarkerPerimeterRate 0.01, CORNER_REFINE_SUBPIX, minDistanceToBorder 0, other speeds: <b>no real improvement</b> (93.1&ndash;95.6 %). The car-marker dictionary is needed (off: 89.4 %).'),
    b('<b>Part 3 &ndash; Our new method &ldquo;read through the paper square&rdquo;:</b> car 0 found in <b>99.0&ndash;99.1 %</b> at 0.3 and 0.5 m/s and with 4 cars; locate prob = 1 for <b>97 %</b> of the time; <b>0 wrong IDs</b>; pedal unsteadiness almost halved (std 0.021 &rarr; 0.012).'),
]))
s.append(Paragraph('Test setup (same for all runs)', H2))
s.append(table([
    ['Item', 'Value'],
    ['Camera', 'RPi Global Shutter (IMX296), Fujinon 6 mm, 1456 x 1088, 40 fps, NV21 gray, exposure 3500 us, gain 6.0, on the ceiling (Pi madp02cam)'],
    ['Track / markers', 'Projected track G, car markers 21 mm (3x3 bits, about 26 px wide in the image, one bit cell about 2.6 px)'],
    ['Vision (base, &ldquo;H0 settings&rdquo;)', 'ROI tracking, ROI zoom x2 (roi_scale 2.0), small threshold windows (roi_small_thresh), car-only dictionary with 1-bit correction (roi_car_dict); live window ON'],
    ['Control', 'Second Pi madp02: locate + car 0 controller (mbmadcar), send_maneuver --carid 0 --vmax 0.2/0.3/0.5'],
    ['Recording', '40 s per run (record_full.py): vision output, locate, car inputs (pedals/steering), timing'],
], [38 * mm, 136 * mm]))
s.append(Paragraph('Words used: <b>found</b> = share of vision frames with car 0; <b>gap</b> = longest run of missed frames; '
                   '<b>prob = 1</b> = share of time the locate probability is 1 (below 1 the controller brakes: &ldquo;location degraded&rdquo;); '
                   '<b>drops to 0</b> = pedal falls to 0 while driving; <b>pedal std</b> = how unsteady the throttle is.', SMALL))

# ---------------- Part 1
s.append(Paragraph('Part 1 &ndash; Reference run (H0)', H1))
s.append(table([
    ['Run', 'Setting', 'Found', 'Gap', 'Prob = 1', 'Pedal mean / std', 'Drops to 0', 'Wrong IDs', 'Vision time'],
    ['H0', 'H0 settings, car 0, vmax 0.3', '93.8 %', '3', '81 %', '0.060 / 0.021', '4', '0', '11.8 ms avg'],
], [12*mm, 40*mm, 15*mm, 10*mm, 16*mm, 24*mm, 17*mm, 17*mm, 23*mm]))
s.append(Paragraph('Where the misses happen (offline, 558 recorded frames): marker angle 0&ndash;9&deg;: 3.3 % missed, 36&ndash;45&deg;: 12.0 % missed; '
                   'hairpins/corners 9&ndash;14 %, straights 0&ndash;3 %. Cause: at about 45&deg; the white bits blur into the thin black border '
                   '(1 bit = about 2.6 px), the border is not a closed square anymore and ArUco does not find the marker.', SMALL))

# ---------------- Part 2
s.append(Paragraph('Part 2 &ndash; Tests of the suggested changes (H1&ndash;H4)', H1))
s.append(table([
    ['Run', 'Change vs H0', 'Found', 'Gap', 'Prob = 1', 'Pedal mean / std', 'Drops to 0', 'Wrong IDs', 'Result'],
    ['H0', '&ndash; (reference, vmax 0.3)', '93.8 %', '3', '81 %', '0.060 / 0.021', '4', '0', 'reference'],
    ['H1', 'ROI zoom off (roi_scale 1)', '94.8 %', '3', '84 %', '0.058 / 0.020', '7', '0', 'no real gain'],
    ['H4', 'U. Ingelfinger values: minMarkerPerim. 0.01, SUBPIX, minDistToBorder 0', '94.8 %', '3', '84 %', '0.057 / 0.018', '3', '0', 'no real gain'],
    ['H3a', 'vmax 0.2', '95.6 %', '4', '86 %', '0.040 / 0.011', '15', '0', 'more jolts'],
    ['H3b2', 'vmax 0.5', '93.1 %', '7', '79 %', '0.144 / 0.041', '1', '0', 'longer gaps'],
    ['H2a2', '4 cars (1&ndash;3 standing beside lane), car dict ON', '95.0 %', '3', '84 %', '0.057 / 0.018', '3', '0', 'no ghosts'],
    ['H2b', '4 cars, car dict OFF', '89.4 %', '5', '68 %', '0.059 / 0.023', '6', '0', 'worse'],
], [11*mm, 62*mm, 13*mm, 9*mm, 14*mm, 22*mm, 14*mm, 13*mm, 16*mm]))
s.append(Paragraph('<b>Offline check</b> of the same suggestions on 558 recorded frames: live settings 95.9 %; errorCorrectionRate 0.8 &rarr; 90.7 % '
                   '(with this small dictionary 0.8 means 0 correction bits); minMarkerPerimeterRate 0.01 / minDistanceToBorder 0 / SUBPIX: all 95.9 % '
                   '(unchanged); zoom off 95.3 % but 25 wrong IDs instead of 8. Also tested: 2-bit error correction (rejected: accepts 82 % of random '
                   'patterns, frame markers are only 2 bits from car codes) and camera Sharpness/Contrast (no effect).', SMALL))
s.append(box([Paragraph('<b>Conclusion Part 2:</b> the differences between H0, H1 and H4 (93.8&ndash;94.8 %) are within the run-to-run spread. '
                        'None of the parameter changes fixes the misses, because the problem is not a parameter: at about 45&deg; the black border '
                        'of the marker is not visible as a closed square, so no ArUco setting can find it. Low speed (0.2) makes the jolts worse, because the '
                        'pedal sits at the motor start point (0.04) and every brake stops the motor.', P)]))

# ---------------- Part 3
s.append(PageBreak())
s.append(Paragraph('Part 3 &ndash; Our improvement: &ldquo;read through the paper square&rdquo;', H1))
s.append(Paragraph('<b>Idea.</b> The 21 mm marker sits on a white paper square (the sticker). The camera often misses the thin black border of the '
                   'marker, but it <b>always finds the big white paper square</b>. The marker is always in the middle of the paper square and has a fixed '
                   'size: <b>0.624 x the paper square</b> (measured on recorded frames, p5&ndash;p95: 0.597&ndash;0.640). So when the normal reading misses a '
                   'tracked car, the new code takes the paper square, shrinks it to 62.4 %, and reads the 3x3 bits there.', P))
s.append(img(F + 'method.png', 138 * mm))
s.append(Paragraph('Real camera crops (ROI zoom x2). Left: normal case. Middle/right: frames where ArUco missed car 0; orange = white paper square found, '
                   'green dashed = marker position from the paper square (x0.624). The bits are read inside the green square.', SMALL))
s.append(Paragraph('Safety checks (&ldquo;known ID&rdquo;): a paper-square reading is accepted only if all are true', H2))
s.append(b('it is within <b>10 px</b> of the position where this car is expected (prediction from the last frames);'))
s.append(b('the paper square has the right size (1.35&ndash;1.95 x the car\'s last marker size) and the marker angle is within <b>&plusmn;30&deg;</b> of the last normal reading;'))
s.append(b('the border cells are black, the bits differ from this car\'s code by at most <b>1 bit</b>, and they are <b>closer to this car than to any other car</b> (all 4 rotations);'))
s.append(b('at most <b>3 frames in a row</b> may come from the paper square; size and angle of the track are updated only by normal readings.'))
s.append(Paragraph('Only used when the normal reading misses a car that is already tracked; new cars are still found only by the normal ArUco search. '
                   'Switch: launch argument <font face="Courier">roi_paper_read:=true</font> (default false = old behaviour). '
                   'Code: RoiTracker.hpp (paperRead), VisionNode.cpp (parameter RoiPaperRead), madpicam.launch.', P))
s.append(Paragraph('Offline checks before the live test (recorded frames)', H2))
s.append(table([
    ['Recording', 'Normal reading', 'With paper square', 'Wrong IDs / false accepts'],
    ['1 car (558 frames)', '95.9 %', '99.1 % (18 of 23 misses recovered)', '0 on 558 empty-track crops; 0 at the frame markers 4&ndash;7'],
    ['4 cars, car 0 driving, 1&ndash;3 standing (620 frames)', '95.5 %', '99.7 %', '0 (car 0 passed within 43 px &asymp; 3.3 cm of car 1)'],
], [52*mm, 25*mm, 50*mm, 47*mm]))
s.append(Paragraph('Hard test: reading a <i>wrong</i> ID at a real car with the angle check switched off gave 113 false accepts in 7344 tries (standing car 3 read as car 1); '
                   'with the angle check (as in the code): <b>0 in 7344</b>. The angle check is therefore required and is part of the method.', SMALL))

s.append(Paragraph('Live results on the car (switch ON)', H2))
s.append(table([
    ['Comparison', 'Run', 'Found', 'Gap', 'Prob = 1', 'Pedal mean / std', 'Drops to 0', 'Pedal steps &gt;0.05', 'Wrong IDs'],
    ['vmax 0.3, 1 car', 'H0 (before)', '93.8 %', '3', '81 %', '0.060 / 0.021', '4', '34', '0'],
    ['', '<b>I1 (paper sq.)</b>', '<b>99.0 %</b>', '<b>1</b>', '<b>97 %</b>', '<b>0.064 / 0.012</b>', '<b>1</b>', '<b>10</b>', '<b>0</b>'],
    ['vmax 0.5, 1 car', 'H3b2 (before)', '93.1 %', '7', '79 %', '0.144 / 0.041', '1', '166', '0'],
    ['', '<b>I2 (paper sq.)</b>', '<b>99.1 %</b>', '<b>3</b>', '<b>97 %</b>', '0.200 / 0.004 *', '0', '8 *', '<b>0</b>'],
    ['vmax 0.3, 4 cars (1&ndash;3 standing beside the lane)', 'H2a2 (before)', '95.0 %', '3', '84 %', '0.057 / 0.018', '3', '&ndash;', '0'],
    ['', '<b>I4 (paper sq.)</b>', '<b>99.0 %</b>', '<b>2</b>', '<b>97 %</b>', '0.117 / 0.014 *', '<b>0</b>', '&ndash;', '<b>0</b>'],
], [36*mm, 25*mm, 14*mm, 9*mm, 14*mm, 24*mm, 15*mm, 19*mm, 15*mm], hl=(2, 4, 6)))
s.append(Paragraph('* Battery of car 0 was getting weak late in the day: at the same speed the pedal needed 0.064 (I1) &rarr; 0.117 (I4), and in I2 the pedal '
                   'was at its upper limit 0.20 all the time. So the pedal numbers of I2 and I4 are not a fair comparison; the vision numbers are. '
                   'I4: cars 1/2/3 found 99.9/100/100 %, car 0 passed within 3.2 cm of car 1, vision 8.0 ms avg. Vision time and 40 fps were unchanged by the method '
                   '(I1 11.8 ms avg, like H0).', SMALL))
s.append(PageBreak())
s.append(img(F + 'results_bars.png', 168 * mm))
s.append(Spacer(1, 4))
s.append(img(F + 'pedals_H0_I1.png', 136 * mm))
s.append(Paragraph('Pedals over 40 s at vmax 0.3, H0 (top) vs I1 (middle), orange = locate prob &lt; 1 (controller brakes). Bottom: distribution of the '
                   'pedal value. I1: pedal in the normal range 0.05&ndash;0.08 for 84.8 % of the time (H0: 62.5 %), at or below the motor start point 0.04 '
                   'for 6.9 % (H0: 21.4 %), at 0 for 0.2 % (H0: 1.4 %).', SMALL))
s.append(box([Paragraph('<b>Conclusion Part 3:</b> reading the marker through the white paper square removes most of the missed frames '
                        '(car 0 about 94 % &rarr; 99 %) at 0.3 and 0.5 m/s and with 4 cars close together, without wrong IDs and without extra '
                        'processing time. Locate stays at prob = 1 for 97 % of the time instead of about 80 %, so the controller brakes about 6 times less '
                        'often and the throttle is much steadier.', P)]))
s.append(Paragraph('Limits and open points', H2))
s.append(b('One 40 s run per setting, window ON in all runs. vmax 0.2 with the switch ON is not tested yet; I2 (0.5) should be repeated with a charged battery.'))
s.append(b('Remaining pedal dips without a vision miss: the pedal drops to exactly 0.04 and recovers (saw-tooth, also in H0). This comes from the controller, not from the vision.'))
s.append(b('When locate prob &lt; 1 the controller still brakes hard (pedal mean about 0.03). This happens much less now, but the reaction itself is a control question.'))
s.append(b('Vision crashed twice during the day (exit -6, window ON, error text not captured); not in the runs with the new method.'))
s.append(b('Not tested: all 4 cars driving at the same time (cars 1&ndash;3 use another controller that does not work on track G).'))
s.append(Spacer(1, 4))
s.append(Paragraph('Data: ~/src/mad-thesis/results/runs/ (H0&ndash;H4, I1, I2, I4), raw frames results/raw/G_21mm_4cars_near*_1211, '
                   'offline scripts results/small_marker_2026-12-07/offline/, report section 11 of results/small_marker_2026-12-07/README.md.', SMALL))

# ---------------- Part 4: code changes
CODE = ParagraphStyle('CODE', parent=P, fontName='Courier', fontSize=7.2, leading=8.8, textColor=INK, spaceAfter=0)
def code(txt):
    t = Table([[Paragraph(txt.replace('&', '&amp;').replace('<', '&lt;').replace('>', '&gt;').replace(' ', '&nbsp;').replace('\n', '<br/>'), CODE)]],
              colWidths=[174 * mm])
    t.setStyle(TableStyle([('BACKGROUND', (0, 0), (-1, -1), colors.HexColor('#f5f5f5')), ('BOX', (0, 0), (-1, -1), 0.4, RULE),
                           ('LEFTPADDING', (0, 0), (-1, -1), 5), ('TOPPADDING', (0, 0), (-1, -1), 3), ('BOTTOMPADDING', (0, 0), (-1, -1), 3)]))
    return t
s.append(PageBreak())
s.append(Paragraph('Part 4 &ndash; Code changes for the paper-square method', H1))
s.append(Paragraph('All changes are on the camera Pi <b>madp02cam</b>, workspace ~/src/mad2/mad_ws (branch highres, not committed). '
                   'Three files changed, built with <font face="Courier">colcon build --symlink-install --packages-select mbmadvisionaruco mbmad</font> (45 s, no errors). '
                   '<b>Default is OFF</b>: without <font face="Courier">roi_paper_read:=true</font> the new function is never called and the vision works as before.', P))
s.append(table([
    ['File', 'Lines (new file)', 'What was added', 'Why'],
    ['mbmadvisionaruco/src/<br/><b>RoiTracker.hpp</b><br/>(339 &rarr; 481 lines)', '55&ndash;62', 'Params: roiPaperRead (false), paperRatio 0.624, paperMaxBits 1, paperGate 10 px, paperMaxRun 3', 'switch and limits of the method'],
    ['', '87&ndash;91', 'Constructor: bit patterns of car markers 0&ndash;3 (carBits) from the dictionary', 'reference codes to compare with'],
    ['', '119&ndash;130', 'detect(), ROI loop: after the normal ArUco search in a car\'s ROI, if that car was NOT found &rarr; call paperRead()', 'only used for a missed, already tracked car'],
    ['', '162&ndash;175', 'detect(), track update: a paper reading updates position, speed and time, but NOT marker size and angle; counts paperRun', 'size/angle checks always use normal readings'],
    ['', '206', 'new track starts with the marker angle', 'angle check needs a start value'],
    ['', '250&ndash;252', 'struct Track: angle, angleValid, paperRun', 'memory per car'],
    ['', '273&ndash;276, 309', 'candPaper flag per candidate, buffers for the bit reading', 'mark where a candidate came from'],
    ['', '<b>313&ndash;413</b>', '<b>new function paperRead()</b> (see steps below)', 'the method itself'],
    ['', '415&ndash;419', 'angleOf(): marker angle from corner 0 &rarr; 1', 'angle check'],
    ['mbmadvisionaruco/src/<br/><b>VisionNode.cpp</b>', '153&ndash;156', 'ROS parameters RoiPaperRead, RoiPaperMaxBits, RoiPaperMaxRun', 'set from the launch file'],
    ['', '183&ndash;184', 'log line &ldquo;RoiPaperRead on/off (max bits, max run)&rdquo;', 'check at start that it is on'],
    ['mbmad/launch/<b>madpicam.launch</b>', '22&ndash;23, 70', 'launch argument roi_paper_read (default false) &rarr; parameter RoiPaperRead', 'switch on/off without code change'],
], [50*mm, 20*mm, 68*mm, 36*mm]))
s.append(Paragraph('How paperRead() works (RoiTracker.hpp lines 313&ndash;413)', H2))
for t in [
    '<b>Input:</b> the car ROI image (zoomed x2), the car ID we expect, its predicted position and its last size and angle. '
    'ArUco has already looked at this ROI and returns all squares it found but could not read (&ldquo;rejected&rdquo;). The white paper square is one of them.',
    '<b>Step 1 &ndash; position:</b> keep only squares whose centre is within 10 px of the predicted position (line 343).',
    '<b>Step 2 &ndash; size:</b> the square must be 1.35&ndash;1.95 x the last marker size (paper square, not the marker itself).',
    '<b>Step 3 &ndash; marker corners:</b> shrink the square around its centre to 0.624 (line 352) &rarr; 4 marker corners.',
    '<b>Step 4 &ndash; read bits:</b> for each of the 4 rotations: warp the marker to 20 x 20 px (5 x 5 cells of 4 px), Otsu threshold, read each cell '
    'without its outer 30 % (same margin as the live setting 0.3). The 16 border cells must be black (at most 3 white).',
    '<b>Step 5 &ndash; which car:</b> count the wrong bits against cars 0&ndash;3 over all rotations. Accept only if this car has &le; 1 wrong bit '
    'AND fewer wrong bits than every other car.',
    '<b>Step 6 &ndash; angle:</b> the marker angle must be within &plusmn;30&deg; of the last normal reading of this car.',
    '<b>Output:</b> at most one candidate (marker corners in image coordinates, flag &ldquo;paper&rdquo;). It then goes through the normal track '
    'assignment like any ArUco result, so locate gets corners in the same format as before.',
]: s.append(b(t))
s.append(Paragraph('Key code (RoiTracker.hpp, ROI loop, lines 119&ndash;130)', H2))
s.append(code('''if (roi.area() > 0) {
    rois.push_back(roi);
    const std::size_t n0 = candIds.size();
    detectIn(img, roi, params.roiScale, roiDictionary, roiDetectorParams); // normal search
    if (params.roiPaperRead && track.angleValid && track.seen >= params.confirmFrames
        && track.paperRun < params.paperMaxRun
        && std::find(candIds.begin() + n0, candIds.end(), id) == candIds.end()) { // car missed
        paperRead(img, roi, id, track, pred); // NEW
    }
}'''))
s.append(Spacer(1, 3))
s.append(code('''// paperRead(), core (shortened)
if (cv::norm(cenImg - pred) > params.paperGate) continue;                  // 1 position
if (side < 1.35f * track.size || side > 1.95f * track.size) continue;      // 2 size
mk[j] = cen + (q[j] - cen) * params.paperRatio;                            // 3 marker corners (x0.624)
cv::warpPerspective(src, paperWarp, M, cv::Size(20, 20), cv::INTER_NEAREST); // 4 read bits
cv::threshold(paperWarp, paperBin, 0, 255, cv::THRESH_BINARY | cv::THRESH_OTSU);
if (borderWhite > 3) continue;                                             //   border must be black
dmin[k] = min wrong bits vs car k over 4 rotations;                        // 5 which car
accept if dmin[id] <= paperMaxBits and dmin[id] < dmin[k] for all k != id;
if (|angle - track.angle| > 30 deg) continue;                              // 6 angle'''))
s.append(Paragraph('Backups and how to go back', H2))
s.append(table([
    ['', 'File'],
    ['Before the change', 'config/code_backups/RoiTracker_before_paperread_2026-12-11.hpp (md5 3cd1fa8e&hellip;), VisionNode_before_paperread_2026-12-11.cpp, '
                          'config/launch_backups/madpicam_before_paperread_2026-12-11.launch'],
    ['With the change', 'config/code_backups/RoiTracker_paperread_2026-12-11.hpp (md5 286da6ef&hellip;), VisionNode_paperread_2026-12-11.cpp, '
                        'config/launch_backups/madpicam_paperread_2026-12-11.launch'],
    ['Switch off', 'start without roi_paper_read:=true (no rebuild needed). To remove the code: copy the &ldquo;before&rdquo; files back and rebuild.'],
], [30*mm, 144*mm]))
s.append(Paragraph('Not yet done: the same files are not yet copied to madp02 and not committed to git (ask first). '
                   'Offline test scripts: results/small_marker_2026-12-07/offline/paper_square_2026-12-11.py (1 car), paper_square_4cars_2026-12-11.py (4 cars).', SMALL))

def footer(cv, doc):
    cv.saveState(); cv.setFont('Helvetica', 7); cv.setFillColor(MUTED)
    cv.drawString(18 * mm, 10 * mm, 'Small marker tests, 11 Dec 2026 - Mark Aziz'); cv.drawRightString(192 * mm, 10 * mm, f'page {doc.page}'); cv.restoreState()
SimpleDocTemplate(OUT, pagesize=A4, leftMargin=18 * mm, rightMargin=18 * mm, topMargin=12 * mm, bottomMargin=14 * mm,
                  title='Small marker tests 2026-12-11', author='Mark Aziz').build(s, onFirstPage=footer, onLaterPages=footer)
print('wrote', OUT)
