# open and display image with OpenCv
# detect board with OpenCv
# display detected board with OpenCv
# save detected board with OpenCv

import sys
import cv2
import numpy as np
from scipy.interpolate import splprep, splev
from scipy.optimize import minimize     
import argparse
import matplotlib.pyplot as plt

DEBUG = False

def showImage(image):
    pltImage = cv2.cvtColor(image, cv2.COLOR_BGR2RGB)
    # Display the image
    plt.imshow(pltImage)
    plt.axis('off')
    plt.show()    

def detectContours(image, thresholdInner, thresholdOuter):
    # Convert image to grayscale
    gray = cv2.cvtColor(image, cv2.COLOR_BGR2GRAY)

    # Apply Gaussian blur
    blur = cv2.GaussianBlur(gray, (5, 5), 0)

    # Apply Canny edge detection192
    canny = cv2.Canny(blur, 0, 100) #, apertureSize=3)
    
    # Find contours
    #contours, _ = cv2.findContours(canny, cv2.RETR_EXTERNAL, cv2.CHAIN_APPROX_SIMPLE)
    contours, _ = cv2.findContours(canny, cv2.RETR_LIST, cv2.CHAIN_APPROX_SIMPLE)

    #if DEBUG:
        # Draw contours
        # cv2.drawContours(image, contours, -1, (0, 0, 255), 1)
        # showImage(image)

    # Sort contours by area
    contours = sorted(contours, key=cv2.contourArea)                  
    
    # Find inner contour
    contoursInner = [c for c in contours if cv2.contourArea(c) > thresholdInner and cv2.contourArea(c) < thresholdOuter]    
    if len(contoursInner) > 0:
        contourInner = contoursInner[-1] # take the largest contour
        # epsilon = 5
        # contourInner = cv2.approxPolyDP(contoursInner[-1], epsilon, True)
    else:
        contourInner = None    

    # Find outer contour
    contoursOuter = [c for c in contours if cv2.contourArea(c) > thresholdOuter]    
    if len(contoursOuter) > 0:
        contourOuter = contoursOuter[0] # take the smallest contour
    else:
        contourOuter = None    
    
    # for c in contoursInner:
    #     print("inner contourArea(c)=" + str(cv2.contourArea(c)))

    # for c in contoursOuter:
    #     print("outer contourArea(c)=" + str(cv2.contourArea(c)))
         
    # Draw contours
    #cv2.drawContours(image, contours, 0, (0, 255, 0), -1)

    # for c in contours:
    #     # Approximate the contour to a polygon
    #     epsilon = 0.001 * cv2.arcLength(c, True)
    #     approx = cv2.approxPolyDP(c, epsilon, True)
        
    #     # Optionally, print the area of the polygon
    #     print("cv2.contourArea(approx)=" + str(cv2.contourArea(approx)))
        
    #     # Draw the polygon on the image instead of the original contour
    #     cv2.drawContours(image, [approx], -1, (0, 255, 0), -1)
    
    return contourInner, contourOuter

def smoothContour(contour, smoothFactor=1000.0, maxDist=2):
    # Approximate the contour to a polygon
    # epsilon = 0.002 * cv2.arcLength(contour, True)
    # approx = cv2.approxPolyDP(contour, epsilon, True)

    points = np.reshape(contour, (contour.shape[0], 2))
    tck, u = splprep(points.T, u=None, s=smoothFactor, per=1)
    #u_new = np.linspace(u.min(), u.max(), 1000)
    s0, s1 = splev(u, tck, der=0)
    
    if DEBUG:
        # plot waypoints
        plt.plot(u, s0 - points[:,0], 'b.')
        plt.plot(u, s1 - points[:,1], 'r.')
        plt.show()

    # remove waypoints from spline that are too far from the original contour (remove outliers)
    s0_new = []
    s1_new = []
    for i in range(len(u)-1):
        if abs(s0[i] - points[i,0]) <= maxDist and abs(s1[i] - points[i,1]) <= maxDist:
            s0_new.append(s0[i])
            s1_new.append(s1[i])

    approx = np.column_stack((s0_new, s1_new)).astype(np.int32)

        
    return approx, tck, (u.min(), u.max())

def splineClosestPoint(tck, xrange, s):
    def distance(u):
        s0, s1 = splev(u, tck)
        return np.sqrt((s0 - s[0])**2 + (s1 - s[1])**2)
    
    # Initial guess for u
    x_initial = 0.5 * (xrange[0] + xrange[1])

    # Minimize the distance function
    res = minimize(distance, x_initial, bounds=[xrange], tol=1e-6, method='CG')

    # Compute the closest point using the optimal u value
    x_optimal = res.x
    print(res)
    ss0, ss1 = splev(x_optimal, tck)

    return (ss0[0], ss1[0])

def drawContour(image, contour):
    # Draw contours
    if contour is not None:
        # cv2.drawContours(image, [contourInner], -1, (0, 0, 255), 1)
        for point in contour:
            cv2.circle(image, point, 1, (0, 0, 255), -1)
        
if __name__ == "__main__":
    # Command line parser
    parser = argparse.ArgumentParser(description='Detect track in image')
    parser.add_argument('--image', default='image3.png', type=str, help='image file')
    parser.add_argument('--thresholdInner', default=10000, type=int, help='inner threshold')
    parser.add_argument('--thresholdOuter', default=50000, type=int, help='outer threshold')    
    args = parser.parse_args()
    

    # Load image
    image = cv2.imread(args.image)

    # Detect track
    contourInner, contourOuter = detectContours(image, args.thresholdInner, args.thresholdOuter)
        
    # Smooth contours
    approx, tck, xrange = smoothContour(contourInner)

    # Draw contours
    drawContour(image, approx)
    #drawContour(image, contourOuter)
  
    
    # cv2.drawContours(image, [approx], -1, (255, 255, 255), 1)

    # Test spline
    s = ( 500, 100 )
    cv2.circle(image, s, 3, (255, 255, 0), -1)
    ss = splineClosestPoint(tck, xrange, s)
    cv2.circle(image, (int(ss[0]), int(ss[1])), 3, (255, 255, 0), -1)

    # Display image
    cv2.imshow('image', image)
    cv2.waitKey(0)
    cv2.destroyAllWindows()

    sys.exit(0)