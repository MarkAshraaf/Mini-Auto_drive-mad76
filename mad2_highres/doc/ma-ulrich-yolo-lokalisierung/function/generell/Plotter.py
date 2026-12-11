#%% Header Import
import cv2

#%% Function defination 

#%%% Display the Frames
def AugmentationPlot(ListOfAUGs):
    for i in range(0,len(ListOfAUGs)):
            
            # Define the desired window size
            window_width = 250
            window_height = 150
            
            ImageWindowName = 'Image Window AUG '+ str(i)
            # Create a named window with the specified size
            cv2.namedWindow(ImageWindowName, cv2.WINDOW_NORMAL)
            cv2.resizeWindow(ImageWindowName, window_width, window_height)

            cv2.imshow(ImageWindowName, ListOfAUGs[i])