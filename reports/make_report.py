# Builds 2026-10-22_test_report.pdf (run from ~/src/mad-thesis/reports after make_figs.py)
from reportlab.lib.pagesizes import A4
from reportlab.lib import colors
from reportlab.lib.units import mm
from reportlab.lib.styles import getSampleStyleSheet, ParagraphStyle
from reportlab.platypus import (SimpleDocTemplate, Paragraph, Spacer, Table, TableStyle,
                                Image, PageBreak, KeepTogether)

OUT = '2026-10-22_test_report.pdf'
BLUE = colors.HexColor('#2a78d6')
INK = colors.HexColor('#222222')
MUTED = colors.HexColor('#666666')
RULE = colors.HexColor('#d0d0d0')
HEAD_BG = colors.HexColor('#eef3fb')
HIGHLIGHT = colors.HexColor('#f4f8ff')

ss = getSampleStyleSheet()
H1 = ParagraphStyle('H1', parent=ss['Heading1'], fontName='Helvetica-Bold', fontSize=13, textColor=INK, spaceBefore=10, spaceAfter=4)
H2 = ParagraphStyle('H2', parent=ss['Heading2'], fontName='Helvetica-Bold', fontSize=10.5, textColor=INK, spaceBefore=8, spaceAfter=3)
P = ParagraphStyle('P', parent=ss['BodyText'], fontName='Helvetica', fontSize=9, leading=12.5, textColor=INK, spaceAfter=4)
SMALL = ParagraphStyle('S', parent=P, fontSize=7.5, leading=9.5, textColor=MUTED)
CELL = ParagraphStyle('C', parent=P, fontSize=7.8, leading=9.6, spaceAfter=0)
CELLB = ParagraphStyle('CB', parent=CELL, fontName='Helvetica-Bold')
BUL = ParagraphStyle('B', parent=P, leftIndent=12, bulletIndent=2)
BOX = ParagraphStyle('BOX', parent=P, fontSize=9, leading=12.5)

def b(t): return Paragraph(t, BUL, bulletText='•')
def c(t, bold=False): return Paragraph(t, CELLB if bold else CELL)

def table(rows, widths, head=True, highlight_row=None):
    data = [[c(x, bold=(head and i == 0)) if isinstance(x, str) else x for x in r] for i, r in enumerate(rows)]
    t = Table(data, colWidths=widths, repeatRows=1 if head else 0)
    st = [('GRID', (0, 0), (-1, -1), 0.4, RULE), ('VALIGN', (0, 0), (-1, -1), 'TOP'),
          ('LEFTPADDING', (0, 0), (-1, -1), 3), ('RIGHTPADDING', (0, 0), (-1, -1), 3),
          ('TOPPADDING', (0, 0), (-1, -1), 2), ('BOTTOMPADDING', (0, 0), (-1, -1), 2)]
    if head: st.append(('BACKGROUND', (0, 0), (-1, 0), HEAD_BG))
    if highlight_row is not None: st.append(('BACKGROUND', (0, highlight_row), (-1, highlight_row), HIGHLIGHT))
    t.setStyle(TableStyle(st))
    return t

def boxed(paragraphs):
    t = Table([[paragraphs]], colWidths=[174 * mm])
    t.setStyle(TableStyle([('BOX', (0, 0), (-1, -1), 0.8, BLUE), ('BACKGROUND', (0, 0), (-1, -1), HIGHLIGHT),
                           ('LEFTPADDING', (0, 0), (-1, -1), 7), ('RIGHTPADDING', (0, 0), (-1, -1), 7),
                           ('TOPPADDING', (0, 0), (-1, -1), 5), ('BOTTOMPADDING', (0, 0), (-1, -1), 5)]))
    return t

def footer(canv, doc):
    canv.saveState()
    canv.setFont('Helvetica', 7.5); canv.setFillColor(MUTED)
    canv.drawString(18 * mm, 10 * mm, 'Mark Ashraf - Bachelor thesis MAD76 perception - test report 22 Oct 2026')
    canv.drawRightString(192 * mm, 10 * mm, f'Page {doc.page}')
    canv.restoreState()

s = []
s.append(Paragraph('High-resolution perception for MAD76', ParagraphStyle('T', parent=H1, fontSize=17, spaceAfter=2)))
s.append(Paragraph('Test report: moving cars at 800x600 and 1456x1088 (Fujinon DF6HA-1B lens)', ParagraphStyle('ST', parent=P, fontSize=11, textColor=MUTED)))
s.append(Paragraph('Mark Ashraf, 22 October 2026 - for Prof. Dr. Frank Tränkle and Uwe Ingelfinger', SMALL))
s.append(Spacer(1, 6))

s.append(boxed([
    Paragraph('<b>Summary</b>', BOX),
    Paragraph('Following the steps from the email of 22 Oct, moving cars were tested with undistortion switched off '
              'and at the full resolution of 1456x1088, always at 40 fps and with madpislfull.launch on branch highres. '
              '<b>Undistortion off works</b> (and is faster). <b>Full resolution with the existing pipeline does not</b>: '
              'the vision node needs 41 ms per frame (limit 25 ms), so the car gets only 14 positions per second and drives '
              'in pulses. Two changes fixed this: <b>ROI tracking</b> in the vision node and a <b>grayscale camera format</b> '
              '(NV21, the vision node uses the luma plane). With both, the system runs at 1456x1088 about as well as at '
              '800x600: 37.7 vision messages/s, car detected in 100 % of frames, 13 ms processing, 0 deadline errors, '
              '5.7 ms camera-to-vision delay (all measured).', BOX),
    Paragraph('<b>Two questions</b> (section 6): may I continue with the grayscale image in the current two-node setup '
              '(camera_ros + visionnode), or should I go back to colour and move the camera capture into the vision node '
              '(one node, as in the newer origin/main)? And do we still need to calibrate the new lens?', BOX),
]))

s.append(Paragraph('1. Setup and test procedure', H1))
s.append(table([
    ['Item', 'Value'],
    ['Hardware', 'Raspberry Pi 5 (madp02), RPi Global Shutter Camera IMX296, Fujinon DF6HA-1B 6 mm at f/4, camera ~1.1 m above the track'],
    ['Software', 'branch highres, ros2 launch mbmad madpislfull.launch (camera_ros + visionnode + locate + track + car control)'],
    ['Camera', '40 fps fixed (FrameDurationLimits 25000, not changed), exposure 2 ms, gain 6.0'],
    ['Driving', 'car 0 driven by the MAD system: ros2 run mbmadcar send_maneuver.py --vmax 0.3'],
    ['Recording', '60 s per run of /mad/vision/caroutputs (script record_run.py, starts when the car moves), '
                  'mbsafe diagnostics of the vision node, CPU per core and per process over 10 s while driving'],
], [32 * mm, 142 * mm]))
s.append(Spacer(1, 4))
s.append(table([
    ['Run', 'Resolution', 'Camera format', 'Undistortion', 'Marker search', 'Purpose'],
    ['A', '800x600', 'colour XBGR8888', 'on (old-lens calibration)', 'full image', 'reference (state of the morning)'],
    ['B', '800x600', 'colour XBGR8888', 'off', 'full image', 'step 1 of the email'],
    ['C', '1456x1088', 'colour XBGR8888', 'off', 'full image', 'step 2 of the email'],
    ['D', '1456x1088', 'colour XBGR8888', 'off', 'ROI tracking (new)', 'fix the vision-node load'],
    ['E', '1456x1088', 'grayscale NV21 (new)', 'off', 'ROI tracking (new)', 'fix the camera-side load'],
], [10 * mm, 20 * mm, 32 * mm, 34 * mm, 30 * mm, 48 * mm]))

s.append(Paragraph('2. Results (measured)', H1))
s.append(table([
    ['', 'A', 'B', 'C', 'D', 'E'],
    ['Vision messages per second (target 40)', '38.0', '40.0', '14.2', '22.8', '<b>37.7</b>'],
    ['Car 0 detected in frames', '97.9 %', '97.5 %', '100 %*', '99.7 %', '<b>100 %</b>'],
    ['Longest gap without car 0', '25 ms', '50 ms', '0 ms*', '25 ms', '<b>0 ms</b>'],
    ['Vision processing avg / max (deadline 25 ms)', '17.4 / 41.8 ms', '14.0 / 38.8 ms', '41.1 / 61.6 ms', '13.9 / 39.1 ms', '<b>13.0 / 21.7 ms</b>'],
    ['Deadline errors vision (VisionStart -> Publish)', '6', '1', '2249', '1', '<b>0</b>'],
    ['Camera -> vision delay avg', '8.9 ms', '5.4 ms', '71.6 ms', '62.5 ms', '<b>5.7 ms</b>'],
    ['CPU visionnode / camera_node', '137 / 35 %', '112 / 27 %', '127 / 87 %', '96 / 92 %', '<b>109 / 28 %</b>'],
    ['CPU core 0 (camera, locate, car 0 control, rc)', '54 %', '45 %', '100 %', '100 %', '<b>68 %</b>'],
    ['Wrong / ghost car IDs (single frames)', '4', '10', '4', '0', '<b>0</b>'],
    ['Distance driven in 60 s', '17.0 m', '18.0 m', '7.2 m', '10.1 m', '<b>16.7 m</b>'],
    ['Driving (observed)', 'smooth', 'smooth', 'pulses', 'better, not smooth', '<b>smooth path</b>'],
], [62 * mm, 22 * mm, 22 * mm, 22 * mm, 23 * mm, 23 * mm], highlight_row=None))
s.append(Paragraph('* C: of the few frames that were processed at all. Diagnostics are cumulative since the start of the vision node '
                   '(including start-up). One 60-s run per setting, one car, vmax 0.3 m/s. The car battery was recharged before E; '
                   'C and D may have been affected by a low battery (the distance values, not the timing values).', SMALL))
s.append(Spacer(1, 4))
s.append(Image('fig/bars.png', width=174 * mm, height=174 * mm * 520 / 2200))
s.append(Image('fig/tracks.png', width=174 * mm, height=174 * mm * 520 / 2200))
s.append(Paragraph('Detected positions of car 0 during 60 s (track coordinates from the frame markers; dashed: frame markers).', SMALL))

s.append(Spacer(1, 4))
s.append(Paragraph('3. The problems we faced and why each change was made', H1))
s.append(Paragraph('<b>Step 1 - undistortion off (A -> B).</b> Moving cars are still detected as before (97.5 %). '
                   'It saves 3.4 ms per frame and 25 % CPU, and the system reaches the full 40 messages/s. '
                   'Note: with the new lens the old-lens undistortion was wrong anyway.', P))
s.append(Paragraph('<b>Step 2 - 1456x1088 (B -> C): the system becomes too slow.</b> The ArUco search over the whole '
                   'image takes ~31 ms (offline benchmark) and the vision node 41 ms in total, more than the 25 ms between two '
                   'frames. It therefore processes only 14 frames/s, and each position is 70-110 ms old. The car control '
                   'reacts late and the car drives in pulses (7.2 m instead of 17-18 m). The marker itself is still found.', P))
s.append(Paragraph('<b>Change 1 - ROI tracking (C -> D).</b> Each known car is searched only in a box of about 270 px around '
                   'its predicted position; one quarter of the image is searched per frame for new or lost cars (whole image '
                   'every 4 frames = 100 ms). New car IDs are only accepted after two detections and not on top of another car. '
                   'Result: vision processing 41 -> 14 ms, 0 wrong IDs. But the rate rose only to 23 messages/s.', P))
s.append(Paragraph('<b>Second problem - the image transport.</b> Each colour image at 1456x1088 is 6.3 MB (4 bytes per pixel) '
                   'and is copied from camera_ros to the vision node 40 times per second (~250 MB/s). camera_node needed 92 % CPU '
                   'on core 0, which also runs locate, the car 0 control and rc, so core 0 was at 100 % and the images arrived '
                   'late (62 ms) and only ~24 times per second.', P))
s.append(Paragraph('<b>Change 2 - grayscale image (D -> E).</b> ArUco only needs a grayscale image. The camera format NV21 '
                   '(offered by camera_ros) starts with the full-resolution luma (Y) plane, which is exactly a grayscale image; '
                   'the vision node now uses this plane directly instead of converting to colour. 2.4 MB instead of 6.3 MB per '
                   'frame, close to the 1.9 MB of the 800x600 colour image that already ran smoothly. camera_node: 92 % -> 28 % CPU, '
                   'delay 62 -> 5.7 ms, 37.7 messages/s.', P))
s.append(Paragraph('<b>Detail - one ArUco setting.</b> In the grayscale image the small car marker (cells of ~6 px) was first '
                   'found in only 72 % of the frames of a standing car, because bits at the cell borders were misread. Ignoring '
                   '30 % instead of 13 % at each cell border (OpenCV parameter perspectiveRemoveIgnoredMarginPerCell, new node '
                   'parameter ArucoMarginPerCell = 0.3) gives 60/60 on live frames, frame markers unchanged. '
                   'The pure grayscale format R8 is not possible: libcamera silently replaces it with raw Bayer data.', P))

s.append(Paragraph('4. Changes made (all on branch highres, not committed, all reversible)', H1))
s.append(table([
    ['File', 'Change', 'How to undo'],
    ['mbmadvisionaruco/src/RoiTracker.hpp', 'new: ROI tracking', 'unused when RoiTracking=false'],
    ['mbmadvisionaruco/src/VisionNode.cpp', 'parameters RoiTracking (default false) and ArucoMarginPerCell (default 0.13); '
     'uses the Y plane of NV21 images; colour images are handled as before', 'with default parameters the original algorithm runs'],
    ['mbmad/launch/madpicam.launch', 'Undistort false, 1456x1088, format NV21, RoiTracking true, ArucoMarginPerCell 0.3 '
     '(gain 6.0 from the professor kept)', 'saved copies of every setup incl. the morning state'],
    ['~/.ros/camera_info/..._i2c_88000_..._1456x1088.yaml', 'new nominal camera info (f = 1739 px, no distortion), '
     'needed because the vision node crashed with an empty camera_info at 1456x1088', 'old calibration files unchanged'],
], [52 * mm, 82 * mm, 40 * mm]))

s.append(Paragraph('5. Other findings', H1))
s.append(b('<b>System freezes caused by a car controller.</b> The whole Pi froze five times today, mostly at start-up. In three cases '
           'I confirmed the cause (the two earlier ones looked the same): one of the mbmadctrl car controllers (/mad/car1 or /mad/car2, real-time priority 90/91, core 3) ran at ~95 % CPU; the kernel '
           'logged "sched: RT throttling activated" and all ROS processes hung in file access. It only happened while the cars '
           'were connected. A possible cause is in mbsafe/Task.hpp (syncWithTime does not advance the wake-up time when '
           'clock_nanosleep is interrupted; ts is read without the lock), not yet confirmed. The WiFi was blocked '
           '(rfkill) during the analysis; it is probably not needed.'))
s.append(b('<b>Wrong IDs</b> (a car marker read with another ID for one frame) happened in all runs with full-image search '
           '(4-10 per minute); with ROI tracking none.'))
s.append(b('<b>Calibration</b> of the new lens is still open (postponed as agreed). Positions at 1456x1088 use the frame-marker '
           'homography without lens correction.'))
s.append(b('<b>Live window over VNC</b> costs ~26-47 % CPU (Xtigervnc) at 1456x1088; it was open in all runs.'))

s.append(Paragraph('6. Questions', H1))
s.append(table([
    ['#', 'Question', 'Options'],
    ['1', 'Is it OK to continue with the grayscale image (camera format NV21, luma plane) in the current two-node setup?',
     'a) yes, continue with grayscale + ROI (run E)<br/>b) no, go back to colour and move the camera capture into the vision node '
     '(one node, direct libcamera capture as in origin/main)'],
    ['2', 'Do we still need to calibrate the new lens? I think it may not be necessary: the Fujinon lens has low distortion, '
          'undistortion is switched off, and the track coordinates come from the four frame markers (homography), which '
          'already compensates the perspective. Moving cars were tracked reliably without it (runs B and E). '
          'However, I have not measured the position accuracy without calibration yet.',
     'a) no calibration, continue without undistortion<br/>b) calibrate (ChArUco) and undistort only the marker corners '
     '(cv::undistortPoints, ~0.01 ms per frame)<br/>c) first measure the position error without calibration, then decide'],
], [7 * mm, 95 * mm, 72 * mm]))

s.append(Paragraph('7. Next steps (proposed)', H1))
s.append(b('Repeat run D with a full battery for a fair D/E comparison; longer runs for the wrong-ID rate.'))
s.append(b('Higher speeds (vmax 0.5, 0.7, ...) at 1456x1088 to find where detection fails (thesis task 4).'))
s.append(b('Calibration depending on your answer to question 2; theoretical study for the ceiling mount.'))
s.append(Spacer(1, 6))
s.append(Paragraph('All raw data (detections per frame, diagnostics, CPU), scripts and launch backups are in the thesis '
                   'repository (results/runs, notes/scripts, config/RESTORE.md).', SMALL))

doc = SimpleDocTemplate(OUT, pagesize=A4, leftMargin=18 * mm, rightMargin=18 * mm, topMargin=16 * mm, bottomMargin=16 * mm,
                        title='MAD76 perception test report 2026-10-22', author='Mark Ashraf')
doc.build(s, onFirstPage=footer, onLaterPages=footer)
print('written', OUT)
