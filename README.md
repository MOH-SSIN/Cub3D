<div align="center">

# Cub3D

**A first-person 3D maze explorer in the style of Wolfenstein 3D, built from a 2D map with raycasting.**

![Language](https://img.shields.io/badge/language-C-00599C?style=flat-square&logo=c&logoColor=white)
![School](https://img.shields.io/badge/42-1337-000000?style=flat-square)
![Graphics](https://img.shields.io/badge/graphics-MLX42-purple?style=flat-square)
![Technique](https://img.shields.io/badge/technique-raycasting%20(DDA)-blueviolet?style=flat-square)
![Bonus](https://img.shields.io/badge/bonus-doors%20%7C%20minimap%20%7C%20mouse%20%7C%20animation-4c1?style=flat-square)

[Overview](#overview) ·
[Getting started](#getting-started) ·
[Controls](#controls) ·
[Maps](#map-format) ·
[Raycasting](#how-raycasting-works) ·
[Structure](#project-structure)

</div>

---

<div align="center">
  <img src="screenshots/raycast.jpg" alt="Raycasting preview of a corridor" width="60%">
  <br>
  <sub>Preview of a corridor of <code>bonus/maps/map.cub</code>, rendered from the project's map and textures with a DDA raycaster.</sub>
</div>

<div align="center">
  <img src="screenshots/walkthrough.gif" alt="Animated walk through a corridor" width="60%">
  <br>
  <sub>Short walkthrough of the same corridor, animated with the same technique. It is a rendered preview, not a recording of the game window.</sub>
</div>

## Overview

Cub3D turns a flat 2D map into a 3D view. For every column of the screen, the program casts a ray from the player, finds the first wall it hits, and draws a vertical strip of texture whose height depends on the distance. No 3D engine is involved: everything is computed with trigonometry and drawn pixel by pixel.

The project covers parsing a scene description file, the raycasting algorithm, texture mapping and real-time input handling with the **MLX42** graphics library.

| | |
| --- | --- |
| **Language** | C |
| **Graphics** | MLX42 (included in the repository), GLFW |
| **Window** | 1000 × 700 (mandatory), 900 × 700 (bonus) |
| **Field of view** | 60° |
| **Programs** | `cub3D` (mandatory) and `cub3D_bonus` |

---

## Getting started

### Prerequisites

- A C compiler and `make`
- `cmake` and `glfw` (on macOS: `brew install cmake glfw`)

### Build and run

```sh
git clone https://github.com/MOH-SSIN/Cub3D.git
cd Cub3D
make            # builds MLX42 and cub3D
make bonus      # builds cub3D_bonus
```

```sh
./cub3D Mandatory/maps/map.cub
./cub3D_bonus bonus/maps/map.cub
```

Run the programs from the root of the repository, because the texture paths inside the `.cub` files are relative.

| Rule | Description |
| --- | --- |
| `make` | Builds MLX42 and `cub3D` |
| `make bonus` | Builds `cub3D_bonus` |
| `make clean` | Removes the object files |
| `make fclean` | Removes the object files, the executables and the MLX42 build |
| `make re` | Rebuilds everything |

---

## Controls

| Key | Action |
| :---: | --- |
| `W` `S` | Move forward and backward |
| `A` `D` | Strafe left and right |
| `←` `→` | Turn left and right |
| `Esc` | Quit |

### Bonus

| Key | Action |
| :---: | --- |
| Mouse | Look around |
| `E` | Open and close a door |
| `Space` | Jump |
| `R` | Play the first-person hand animation |

---

## Map format

A scene is described in a `.cub` file: four textures, two colors and the map.

```
NO ./bonus/textures/north.png
SO ./bonus/textures/south.png
WE ./bonus/textures/west.png
EA ./bonus/textures/east.png

F 20,10,10
C 0,0,0

1111111111111111111111111
1100000000110000000000101
101100S001110000000000001
1001000000000000000000001
1011111110110000011100001
1100000111010101111101101
111101111111010111 111011
111111111111111111 111111
```

| Element | Meaning |
| :---: | --- |
| `NO` `SO` `WE` `EA` | Texture of the wall facing north, south, west or east |
| `F` and `C` | Floor and ceiling colors, as `R,G,B` between 0 and 255 |
| `1` | Wall |
| `0` | Empty space |
| `N` `S` `E` `W` | Player start position and the direction the player faces |
| `D` | Door (bonus) |

The parser rejects the file and prints an error message when:

- a texture or a color is defined twice, or a color is not made of three values between 0 and 255,
- the map contains an invalid character,
- there is not exactly one player,
- the map is not closed by walls.

### Textures

<div align="center">
  <img src="screenshots/textures.jpg" alt="Wall and door textures" width="100%">
</div>

---

## How raycasting works

```mermaid
flowchart LR
    A["For each screen column x"] --> B["Compute the ray angle<br/>inside the 60° field of view"]
    B --> C["Step through the map grid<br/>until the ray hits a wall (DDA)"]
    C --> D["Correct the distance<br/>to avoid the fisheye effect"]
    D --> E["Wall height = screen height / distance"]
    E --> F["Pick the texture from the wall side<br/>and the column from the hit position"]
    F --> G["Draw the textured strip"]
```

1. One ray is cast for **every pixel column** of the window every frame, spread across the field of view.
2. Each ray moves from one grid line to the next using the **DDA algorithm**. The horizontal and vertical intersections are computed separately and the closest one wins.
3. The distance is corrected with the cosine of the angle to the viewing direction, which removes the fisheye distortion.
4. The wall strip is drawn with the height `screen height / distance`, so near walls are tall and far walls are short.
5. The side that was hit (north, south, east or west) selects the texture, and the exact hit position selects which column of the texture to draw.
6. The ceiling and the floor are filled with the two colors of the `.cub` file.

---

## Project structure

```
Cub3D/
├── Makefile
├── MLX42/                    Graphics library
├── Mandatory/
│   ├── maps/                 Example maps
│   ├── textures/
│   └── src/
│       ├── parsing/          .cub file, textures, colors, map validation
│       ├── init_game/        Window, player, input hooks, game loop
│       ├── update_and_render/  Ray computation and 3D rendering
│       ├── handle_textures/  Texture loading and drawing
│       └── libft_utils/      Utility functions
└── bonus/
    ├── maps/
    ├── textures/             Walls and door
    ├── sprite/               180 frames of the hand animation
    └── src/                  Same layout, plus minimap, doors and mouse look
```

---

<div align="center">

Made by [**MOH-SSIN**](https://github.com/MOH-SSIN) · 1337 / 42 Network

</div>
