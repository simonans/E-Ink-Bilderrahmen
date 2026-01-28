
from PIL import Image, ImageDraw, ImageFont
from argparse import ArgumentParser
import numpy as np
import socket
import textwrap

from PIL.ImageShow import Viewer

PICO_IP = '192.168.4.1'
PICO_PORT = 5000

HEIGHT = 480
WIDTH = 800

Vertical = False
data = np.array([0], dtype=np.uint8)    # Data to send


def text_to_image(file_path) :
    file = open("Text.txt", "r")
    lines = file.readlines()
    text = lines[0]
    author = ""
    if len(lines) > 1:
        author = "~ " + lines[1]

    if len(text) > 200 :
        print("Der Text ist zu lang")
        exit

    font_file = "Font.ttf"

    wrapped_text = textwrap.fill(text, width=20)

    image = Image.new("RGB", (480, 800), "white")
    draw = ImageDraw.Draw(image)

    text_font = ImageFont.truetype(font_file, size=40)

    textbox = draw.textbbox((0,0), wrapped_text, font=text_font)

    x_text = (480 - (textbox[2]- textbox[0])) // 2 
    y_text = (650 - (textbox[3] - textbox[1])) // 2 

    draw.multiline_text((x_text, y_text), wrapped_text, font=text_font, fill="black", align="center", spacing=6)

    author_font = ImageFont.truetype(font_file, size=25)
    authorbox = draw.textbbox((0, 0), author, font=author_font)

    x_author =  (480 - (authorbox[2]- authorbox[0])) // 2 
    draw.text((x_author, y_text + textbox[3] + 50), author, font=author_font, fill="black", align="left")

    return image


parser = ArgumentParser()
parser.add_argument("-g", action='store_true', help="If set a greyscale picture will be produced")
parser.add_argument("-f", dest='filename', help="Path to picture file ot text config file", required=True)
args = parser.parse_args()
is_greyscale = args.g


if args.filename[-3:] == 'txt' :
    img = text_to_image(args.filename)
else :
    img = Image.open(args.filename)


if img.size[0] < img.size[1] :  # Width < Height
    Vertical = True
    target_size = (480, 800)

else :
    target_size = (800, 480)

ary = np.array(img.resize(target_size)) # 3 Dimensionale Matrix (480x800x3)
print(ary.shape)
# Split the three channels
r,g,b = np.split(ary,3,axis=2) # 3 2-dimensionale Matrizen

if Vertical :
    print("Vertical")
    r = np.rot90(r)
    g = np.rot90(g)
    b = np.rot90(b)
# Jeder Farbkanal wird zum Vektor
r=r.reshape(-1)
g=g.reshape(-1)
b=b.reshape(-1)


# Standard RGB to grayscale 
bitmap = list(map(lambda x: 0.299*x[0]+0.587*x[1]+0.114*x[2], 
zip(r,g,b))) # Bitmap is Liste von Grauwerten
bitmap = np.array(bitmap).reshape(HEIGHT, WIDTH) # Macht daraus eine 2D Matrix (480x800)

if is_greyscale :
    data[0] = 1
    bitmap_grey = (bitmap // 64).astype(np.uint8) # Durch 64 teilen und abrunden
    reshaped = bitmap_grey.reshape(HEIGHT, int(WIDTH/4), 4) # macht 3D Matrix 480x200x4 (800/4 = 200)
    packed = (
            (reshaped[:, :, 0] << 6) |
            (reshaped[:, :, 1] << 4) |
            (reshaped[:, :, 2] << 2) |
            (reshaped[:, :, 3])
    ).astype(np.uint8)  # 2D Matrix

else :
    data[0] = 0
    bitmap_bin = (bitmap > 128).astype(np.uint8) # Macht Schwarz-Weiß Bild, indem für jeden Graustufen Wert ein boolscher
                                                 # Wert herausgearbeitet wird und dann in ein Byte gepackt wird
    reshaped = bitmap_bin.reshape(HEIGHT, int(WIDTH/8), 8) # macht 3D Matrix 480x100x8 (800/8 = 100)
    packed = np.packbits(reshaped, axis=2)  # Macht wieder 2D Matrx

data = np.concatenate((data,packed.reshape(-1)))  # 1D Vektor
print("Succesfull Encoding")

# Send data
with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as s:
    # Verbindung zum Pico aufbauen
    s.connect((PICO_IP, PICO_PORT))
    print(f"Verbunden mit {PICO_IP}:{PICO_PORT}")
    s.sendall(data)
    print(f"{len(data)} Bytes gesendet")

with open("bild.bin", "wb") as f:
    f.write(data.tobytes())

hex_strings = [f"0x{b:02X}" for b in data]

with open("bild.txt", "w") as f:
    f.write(",".join(hex_strings))

    


