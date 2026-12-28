"""Genera i cinque alfabeti bitmap di Sao Madrigal con Pillow e DejaVu Sans Bold."""
import sys
from pathlib import Path

from PIL import Image, ImageDraw, ImageFont


def genera(destinazione):
    # DejaVu Sans Bold di sistema. Su Debian il pacchetto è fonts-dejavu-core.
    # Altrove Pillow può individuare lo stesso file nel catalogo di sistema.
    percorso = Path("/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf")
    font = str(percorso) if percorso.is_file() else percorso.name
    dati = bytearray()
    for size in (10, 12, 14, 18, 22):
        f = ImageFont.truetype(font, size)
        for i in range(256):
            c = chr(i if i >= 32 and i not in range(127, 160) else 32)
            im = Image.new("1", (26, 26))
            draw = ImageDraw.Draw(im)
            draw.fontmode = "1"
            draw.text((0, int(size * .77)), c, 1, font=f, anchor="ls")
            box = im.getbbox()
            w = box[2] if box else 0
            # Glyph in src/pixel.hpp usa 1 byte di avanzamento e 26 righe
            # monocromatiche da 4 byte, comprensive dei bit di riempimento.
            dati.append(max(w + 1, round(f.getlength(c))))
            dati.extend(im.tobytes())
    destinazione.parent.mkdir(parents=True, exist_ok=True)
    destinazione.write_bytes(dati)


if __name__ == "__main__":
    genera(Path(sys.argv[1]))
