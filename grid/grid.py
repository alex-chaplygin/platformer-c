from PIL import Image, ImageDraw, ImageFont

rows = 25
cols = 40
tile = 8
transparent = (0, 0, 0, 0)
grey = (128, 128, 128)
black = (0, 0, 0)

image = Image.new("RGBA", ((cols + 2) * tile, (rows + 2) * tile) , transparent)
draw = ImageDraw.Draw(image)

font = ImageFont.truetype(font="arial.ttf", size=5)

draw.rectangle((0, 0, (cols + 2) * tile, tile), fill=grey)
draw.rectangle((0, (rows + 1) * 8, (cols + 2) * tile, (rows + 2) * 8), fill=grey)
draw.rectangle((0, 0, tile, (rows + 2) * tile), fill=grey)
draw.rectangle(((cols + 1) * 8, 0, (cols + 2) * 8, (rows + 2) * tile), fill=grey)

for x in range(1, cols + 1):
    draw.text((x * tile + 3, 3), f"{x - 1}", fill=black, font=font)
    draw.text((x * tile + 3, (rows + 1) * 8 + 1), f"{x - 1}", fill=black, font=font)
    draw.line([(x * tile, 0), (x * tile, (rows + 1) * tile)], fill=grey, width=1)

for y in range(1, rows + 1):
    draw.text((3, y * tile + 2), f"{y - 1}", fill=black, font=font)
    draw.text(((cols + 1) * tile + 1, y * tile + 2), f"{y - 1}", fill=black, font=font)
    draw.line([(0, y * tile), ((cols + 1) * tile, y * tile)], fill=grey, width=1)
    
image.show()
image.save("grid.png", 'PNG')
