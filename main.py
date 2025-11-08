import cv2
import ctypes
import numpy as np
from PIL import Image

# Load the shared library
lib = ctypes.cdll.LoadLibrary("./blur_faces.so")

# Define the argument types
lib.blur_faces.argtypes = [
    ctypes.POINTER(ctypes.c_uint8),
    ctypes.c_int, ctypes.c_int, ctypes.c_int,
    ctypes.POINTER(ctypes.c_int),
    ctypes.c_int
]

# Load Haar Cascade face detector
face_cascade = cv2.CascadeClassifier(cv2.data.haarcascades + "haarcascade_frontalface_default.xml")

# Load image
img = cv2.imread("samaltman.jpg")  # replace with your image
gray = cv2.cvtColor(img, cv2.COLOR_BGR2GRAY)

# Detect faces
faces = face_cascade.detectMultiScale(gray, 1.3, 5)
print(f"Detected {len(faces)} face(s)")

if len(faces) > 0:
    face_array = np.array(faces, dtype=np.int32).flatten()

    lib.blur_faces(
        img.ctypes.data_as(ctypes.POINTER(ctypes.c_uint8)),
        img.shape[1],
        img.shape[0],
        img.shape[2],
        face_array.ctypes.data_as(ctypes.POINTER(ctypes.c_int)),
        len(faces)
    )

# Save result
cv2.imwrite("blurred_faces.jpg", img)
print("Blurred image saved as 'blurred_faces.jpg'")
