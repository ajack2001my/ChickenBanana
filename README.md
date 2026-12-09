# ChickenBanana

A Pebble watchface for fans of the song "Chicken Banana". It features a chicken and a banana artwork as the background, with classic analog hands and a day-of-month date.

Author: Adrian Chiang
Version: 1.0.0
UUID: `1cf9b4d9-7e47-4cfb-b2af-eebe516162f0`

## Features

- **Analog time:** Hour and minute hands with tails and black end caps.
- **Date:** Day of the month shown in the upper-left corner (or upper-left quadrant on round watches).
- **Tap for seconds:** Tap or flick the watch to show a seconds hand for 5 seconds, then it hides again.
- **Artwork background:** Chicken and banana artwork with the tick marks already built in.

## Supported platforms

| Watch | Platform | Screen | Style |
|---|---|---|---|
| Pebble / Pebble Steel | `aplite` | 144×168 | Black and white |
| Pebble Time / Time Steel | `basalt` | 144×168 | Color |
| Pebble Time Round | `chalk` | 180×180 | Color, round |
| Pebble 2 / 2 SE | `diorite` | 144×168 | Color |
| Pebble 2 Duo | `flint` | 144×168 | Black and white |
| Pebble Time 2 | `emery` | 200×228 | Color |
| Pebble Round 2 | `gabbro` | 260×260 | Color, round |

On color watches the hands and seconds hand are thicker, and the seconds hand is red. On black-and-white watches the seconds hand is one black line and one white line.

## Installing

1. Open [CloudPebble](https://cloudpebble.net) and create a new project, or import this project.
2. Upload or import the contents of this folder, including `package.json`, `src/`, and `resources/`.
3. Build and install the watchface on your watch or in the emulator.

## Project layout

```
ChickenBanana/
├── package.json              Project settings, platforms, and image resources
├── src/
│   ├── c/main.c              Watchface code
│   └── pkjs/index.js         Empty PebbleKit JS entry file
├── resources/images/         Background images, one per screen size
└── render/                   Preview renders
```

## Background images

| File | Used by |
|---|---|
| `bw_144x168_bg.png` | `aplite`, `flint` |
| `color_144x168_bg.png` | `basalt`, `diorite` |
| `chalk_180x180_round_bg.png` | `chalk` |
| `emery_200x228_bg.png` | `emery` |
| `gabbro_260x260_round_bg.png` | `gabbro` |

## Status

Compiled, tested, and published on the RePebble and Rebble.io app stores.
