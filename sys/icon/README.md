# The icon

`lba2.ico` is lba2.exe's icon, the release's `sources/win/lba2.ico` with
each entry's planes and bit count copied from its image's header, which
`sys/lba2.rc` describes. `lba2.bmp`, the window's icon on every system,
is its image of 48x48 at 8 bits, its mask made its alpha, by ImageMagick
7.1.2 in this directory:

    magick 'lba2.ico[3]' -strip BMP:lba2.bmp
