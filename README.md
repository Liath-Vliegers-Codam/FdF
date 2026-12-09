*This project has been created as part of the 42 curriculum by livliege.*

# FdF

![score](https://img.shields.io/badge/score-125%2F100-brightgreen)

A wireframe renderer in C: it reads a height map from a `.fdf` file and draws it as a 3D landscape in isometric or parallel projection, using the MLX42 graphics library.

> 👑 **Fun fact:** when Codam celebrated its 5th anniversary in 2024, Queen Máxima of the Netherlands came back to visit, five years after she opened the school. A few students got to show her their work, and I was one of the lucky ones. This is the project I presented to the Queen, and I made two special maps for the occasion: [`crown.fdf`](maps/crown.fdf) and [`lustrum.fdf`](maps/lustrum.fdf).

## Description

FdF stands for *fil de fer*, French for "wireframe". A map file is a grid of numbers: each number is the height (z) of a point, and its position in the file gives x and y. A point can also have a colour, written after a comma:

```
0  0  0  0  0
0 10 10 10  0
0 10 20,0xFF0000 10  0
0 10 10 10  0
0  0  0  0  0
```

The program connects every point to its right and bottom neighbours with lines and projects the 3D points onto the 2D window. Points without a colour are drawn in white.

**Mandatory:**
- parse and validate the map file;
- draw the wireframe in **isometric projection**;
- close cleanly with `ESC` or the window's close button.

**Bonus (done, hence 125/100):**
- an extra **parallel projection**;
- **zoom**, **move** the image, **rotate** it, and change the **height (z) scale**;
- a **reset** to the default view.

## Instructions

FdF uses [MLX42](https://github.com/codam-coding-college/MLX42), which is included in `lib/MLX42` and built with CMake. You need `cmake` and GLFW:

```sh
# Debian / Ubuntu
sudo apt install build-essential cmake libglfw3-dev
```

> ⚠️ **Before you build:** check that the window fits your screen. It's set to **1800 × 1000 pixels**, which fits most laptops. On a smaller or bigger screen, change `WIDTH` and `HEIGHT` at the top of [`inc/fdf.h`](inc/fdf.h); see [Window size](#window-size) below.

```sh
make            # builds MLX42, my libft, and fdf
make clean      # removes object files
make fclean     # also removes the executable and the MLX42 build
make re         # fclean + all

./fdf maps/42.fdf
./fdf maps/mars.fdf
```

`lib/libft` is my own C library: the functions from my Libft project, together with my `ft_printf` and `get_next_line`, built into one `libft.a`.

There are more test maps in `maps/`, from tiny ones to very large ones like `julia.fdf`.

[`maps/letters.txt`](maps/letters.txt) is not a valid map, but an alphabet you can use to make your own: every letter is a block of heights, separated by an empty line. Put the blocks of the letters you need next to each other in a new `.fdf` file to write your name in 3D. I did this for each of my evaluators, which is why there are a few maps with names in the `maps/` folder.

### Window size

The window is **1800 × 1000 pixels**, which fits most laptop screens. You can change the size at the top of [`inc/fdf.h`](inc/fdf.h):

```c
// window size: change these two to fit your screen
# define WIDTH 1800
# define HEIGHT 1000
```

Set `WIDTH` and `HEIGHT` to the size of your screen (or a bit smaller), for example `3500` and `2000` on the big screens at Codam, and rebuild with `make` (every file is recompiled when `fdf.h` changes). The menu automatically takes a fifth of the width (`MENU_FRACTION`), and the map gets the rest.

### Controls

| Key | Action |
|---|---|
| `W` / `S` | increase / decrease the height (z) scale |
| `A` / `D` | rotate (increase / decrease the angle) |
| `Z` / `X` | zoom in / out |
| Arrow keys | move the image |
| `I` | isometric projection |
| `P` | parallel projection |
| `R` | reset the view |
| `ESC` | quit |

## How it works

1. **Parsing** (`parse_map.c`): the file is read line by line with `get_next_line` and split on spaces. Each point gets its x, y, z and colour; a colour like `0xFF0000` is converted from hexadecimal to an RGBA value.
2. **Projection** (`draw.c`): every point is scaled, then converted to screen coordinates:
   - **isometric:** `x' = (x − y) · cos(angle)`, `y' = (x + y) · sin(angle) − z`, which gives the typical 30° "3D" view;
   - **parallel:** the grid is seen straight from above (the height doesn't move points), and the angle rotates it around its centre with a 2D rotation (`x' = x · cos − y · sin`, `y' = x · sin + y · cos`).

   Then the offset is added to position the image in the window.
3. **Drawing lines** (`bresenham_line`): lines between neighbouring points are drawn pixel by pixel with the DDA method: the line is divided into steps along its longest axis, and each step adds a small float increment to x and y.
4. **Key hooks** (`keys.c`): an MLX42 hook checks which keys are held down, updates the scale, angle or offset, clears the image and redraws the map.

## What I learned

- **Computer graphics basics:** pixels, an image buffer, and drawing lines step by step (DDA).
- **3D to 2D projection:** the math behind isometric and parallel projection, with rotation through `sin` and `cos`.
- **Colours as numbers:** storing RGBA in one 32-bit integer and building it with bit shifts (`r << 24 | g << 16 | b << 8 | a`).
- **Parsing input files:** reading a map of unknown size, validating it and storing it in a struct.
- **Working with a graphics library:** windows, hooks and the render loop in MLX42, and building an external library with CMake from my own Makefile.

## Resources

- [My notes](NOTES.md): MLX42 tips, RGBA colours with bit shifts, and the DDA and Bresenham line algorithms (with all 8 octants)
- [MLX42 documentation](https://github.com/codam-coding-college/MLX42/tree/master/docs)
- [Getting started with the MiniLibX (Aurélien Brabant)](https://aurelienbrabant.fr/blog/getting-started-with-the-minilibx)
- [42Barcelona FdF README by ailopez-o](https://github.com/ailopez-o/42Barcelona-FdF/blob/main/README.md)
- [Isometric projection (Wikipedia)](https://en.wikipedia.org/wiki/Isometric_projection)
- [DDA line algorithm (Wikipedia)](https://en.wikipedia.org/wiki/Digital_differential_analyzer_(graphics_algorithm)) and [Bresenham's line algorithm (Wikipedia)](https://en.wikipedia.org/wiki/Bresenham%27s_line_algorithm)

**AI usage:** this README was written with help from Claude (AI) after the project was finished. Claude also turned my original, rather chaotic notes into the summary in [NOTES.md](NOTES.md).
