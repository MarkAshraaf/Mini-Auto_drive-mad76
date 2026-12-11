#%% Header Import

import cv2 
from numpy import zeros_like, clip, uint8,float32,ndarray,array,random,nan,nan_to_num
from PIL import Image, ImageFilter   

#%% Main Call Function defination 

def Dummy (curr_frame):
    randomGEN = random.default_rng();
    return Adjusted(curr_frame,randomGEN.random()*80)

def createAUGs (curr_frame):
    """
    

    Parameters
    ----------
    curr_frame : numpy.ndarray
        DESCRIPTION.

    Returns
    -------
    list
        DESCRIPTION.

    """
    
    randomGEN = random.default_rng();
    vertical_flipped_frame = VerticalFlip(curr_frame);
    horizontal_flipped_frame = HorizontalFlip(curr_frame);

    
    return [
            
            Adjusted(curr_frame,randomGEN.random()*40),
            Adjusted(curr_frame,-(randomGEN.random()*40)),
            Brightened(curr_frame,randomGEN.random()*0.5),
            Adjusted(Brightened(curr_frame,randomGEN.random()*0.5),-(randomGEN.random()*40)),
            GaussianBlur(curr_frame,randomGEN.random()*4),
            salt_and_pepper(curr_frame,prob=(randomGEN.random()*0.3)),
            ColorAugMent (curr_frame , random_valeu=30),

            vertical_flipped_frame,
            Adjusted(vertical_flipped_frame,randomGEN.random()*40),
            Adjusted(vertical_flipped_frame,-(randomGEN.random()*40)),
            Brightened(vertical_flipped_frame,randomGEN.random()*0.5),
            Adjusted(Brightened(vertical_flipped_frame,randomGEN.random()*0.5),-(randomGEN.random()*40)),
            GaussianBlur(vertical_flipped_frame,randomGEN.random()*4),
            salt_and_pepper(vertical_flipped_frame,prob=(randomGEN.random()*0.3)),

            horizontal_flipped_frame,
            Adjusted(horizontal_flipped_frame,randomGEN.random()*40),
            Adjusted(horizontal_flipped_frame,-(randomGEN.random()*40)),
            Brightened(horizontal_flipped_frame,randomGEN.random()*0.5),
            Adjusted(Brightened(horizontal_flipped_frame,randomGEN.random()*0.5),-(randomGEN.random()*40)),
            GaussianBlur(horizontal_flipped_frame,randomGEN.random()*4),
            salt_and_pepper(horizontal_flipped_frame,prob=(randomGEN.random()*0.3))
            
            ]

#%%% private Sub functions     
def Adjusted (curr_frame, adjusted_value):
    """
    
    Parameters
    ----------
    curr_frame : TYPE
        DESCRIPTION.
    brightness_value : TYPE
        DESCRIPTION.

    Returns
    -------
    adjusted_image : TYPE
        DESCRIPTION.

    """
    # Convert the image to the Lab color space
    lab_image = cv2.cvtColor(curr_frame, cv2.COLOR_BGR2Lab)
    
    # Split the Lab image into L, a, and b channels
    l_channel, a_channel, b_channel = cv2.split(lab_image)
    
    # Reduce the intensity of the white areas in the L channel (adjust brightness)
    # You can apply various techniques to modify the L channel
    # For example, reducing brightness by 30%
    l_channel_adjusted = cv2.addWeighted(l_channel, 1, zeros_like(l_channel), 0, adjusted_value)
    
    # Merge the adjusted L channel with the original a and b channels
    adjusted_lab_image = cv2.merge((l_channel_adjusted, a_channel, b_channel))
    
    # Convert the adjusted Lab image back to the BGR color space
    adjusted_image = cv2.cvtColor(adjusted_lab_image, cv2.COLOR_Lab2BGR)
    
    return adjusted_image


def Brightened (curr_frame, brightened_factor):

    # Convert the image to grayscale (required for CLAHE)
    gray_image = cv2.cvtColor(curr_frame, cv2.COLOR_BGR2GRAY)

    # Create a CLAHE object
    clahe = cv2.createCLAHE(clipLimit=2.0, tileGridSize=(8, 8))

    # Apply CLAHE to the grayscale image
    enhanced_image = clahe.apply(gray_image)

    # Convert the enhanced grayscale image back to a color image
    enhanced_image_color = cv2.cvtColor(enhanced_image, cv2.COLOR_GRAY2BGR)

    # show the frame with detected people
    brightened_image = clip(curr_frame.astype(float) * brightened_factor, 0, 255).astype(uint8)

    return brightened_image

def GaussianBlur (curr_frame,radius_value):
    #color_coverted = cv2.cvtColor(curr_frame, cv2.COLOR_BGR2RGB)
    # Farb konvertierung ist nicht notwendig für den GaussianBlur und verfälscht nur die KI lernRate 
    # 22.11.2023 --> Bilddatenbank müssen Bilderentfernt werden
    pil_image = Image.fromarray(curr_frame) 
    open_cv_image = array(pil_image.filter(ImageFilter.GaussianBlur(radius = radius_value)))
    return open_cv_image

def VerticalFlip (curr_frame):
    return cv2.flip(curr_frame, -1)

def HorizontalFlip (curr_frame):
    return cv2.flip(curr_frame, 0)

def ColorAugMent (curr_frame , random_valeu=0):
    if random_valeu == 0:
        return curr_frame
    else:

        b,g,r = cv2.split(curr_frame)
        b_new = uint8(b + (random.choice([-1, 1])* random.choice(range(1,random_valeu))))
        g_new = uint8(g + (random.choice([-1, 1])* random.choice(range(1,random_valeu))))
        r_new = uint8(r + (random.choice([-1, 1])* random.choice(range(1,random_valeu))))

        return cv2.merge((b_new,g_new,r_new))


#%%% this function is taken from stakeoverflow on 20.10.2023
# link = https://stackoverflow.com/questions/53131926/i-want-to-create-salt-and-pepper-noise-function-pil-and-numpy

def salt_and_pepper(curr_frame, prob=0.05):
    # If the specified `prob` is negative or zero, we don't need to do anything.
    if prob <= 0:
        return curr_frame

    original_dtype = curr_frame.dtype

    # Derive the number of intensity levels from the array datatype.
    intensity_levels = 2 ** (curr_frame[0, 0].nbytes * 8)

    min_intensity = 0
    max_intensity = intensity_levels - 1

    # Generate an array with the same shape as the image's:
    # Each entry will have:
    # 1 with probability: 1 - prob
    # 0 or np.nan (50% each) with probability: prob
    random_image_arr = random.choice(
        [min_intensity, 1, nan], p=[prob / 2, 1 - prob, prob / 2], size=curr_frame.shape
    )

    # This results in an image array with the following properties:
    # - With probability 1 - prob: the pixel KEEPS ITS VALUE (it was multiplied by 1)
    # - With probability prob/2: the pixel has value zero (it was multiplied by 0)
    # - With probability prob/2: the pixel has value np.nan (it was multiplied by np.nan)
    # We need to to `arr.astype(np.float)` to make sure np.nan is a valid value.
    salt_and_peppered_arr = curr_frame.astype(float32) * random_image_arr

    # Since we want SALT instead of NaN, we replace it.
    # We cast the array back to its original dtype so we can pass it to PIL.
    salt_and_peppered_arr = nan_to_num(
        salt_and_peppered_arr, nan=max_intensity
    ).astype(original_dtype)

    return salt_and_peppered_arr