# Qt Image Dithering Studio

A C++ desktop application built with Qt 6 for visualizing various image dithering and halftoning algorithms. This tool allows users to convert grayscale and color images into 1-bit black and white bitmaps using different mathematical approaches.

![Application Screenshot](screenshot.png)

## Features

**Dithering Algorithms**
* **Random Dithering:** Adds noise to break up banding.
* **Ordered Dithering:** Uses a 4x4 Bayer Matrix for crosshatch patterning.
* **Clustered-Dot Dithering:** Simulates halftone printing screens.
* **Error Diffusion:** Implements the Floyd-Steinberg algorithm for high-fidelity results.

**Image Processing**
* **Edge Enhancement:** Applies a convolution kernel to sharpen transitions.
* **Grayscale Conversion:** Luminosity-based conversion.

## How to Use

1.  **Import:** Click **Import Image** to load a PNG, JPG, or BMP.
2.  **Apply Effects:** Click the **Effects** button to open the menu and select a dithering algorithm.
3.  **Manage:** Click the **Options** button to:
    * **Restore** the original image.
    * **Save** the processed result.
    * **Discard** the current workspace.

## Build Instructions

### Dependencies
* C++17 or higher
* Qt 6
* CMake 3.14+

### Building from Source

```bash
# 1. Clone the repository
git clone git@github.com:krastale/Dithering-App.git
cd Dithering-App

# 2. Create build directory
mkdir build && cd build

# 3. Compile
cmake ..
make

# 4. Run
./DitheringApp
```

## Credits

**Demo Image:** [Lake and Mountain](https://www.pexels.com/photo/lake-and-mountain-417074/) via Pexels.
