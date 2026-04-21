# AutoPhoto

AutoPhoto is a fast, multithreaded command-line utility written in C++ that automatically enhances images by applying gray-world white balance and auto-brightness adjustments. It uses OpenCV for image processing.

## Features

- **Auto White Balance**: Applies a gray-world algorithm to correct color casts.
- **Auto Brightness**: Adjusts image brightness to a target mid-gray level.
- **Multithreaded Processing**: Processes multiple images concurrently for high performance, utilizing up to 3/4 of available CPU cores.
- **macOS Finder Integration**: Can be easily integrated as a Quick Action in macOS Finder.

## Prerequisites

- C++17 compatible compiler
- [OpenCV 4](https://opencv.org/)
- `pkg-config`
- `make` or `cmake`

### macOS Setup

For macOS users, a setup script is provided to install Homebrew (if not present) and the required dependencies (`pkg-config` and `opencv`):

```bash
./setup.sh
```

## Building

You can build the project using either `make` or `cmake`.

### Using Make

```bash
make
```

### Using CMake

```bash
mkdir build
cd build
cmake ..
make
```

## Usage

Run the compiled `autophoto` binary by passing one or more image file paths as arguments:

```bash
./autophoto <image_path> [image_path ...]
```

The processed images will be saved in the same directory as the original files, with `_a` appended to their filenames (e.g., `image.jpg` becomes `image_a.jpg`).

## macOS Finder Quick Action

You can set up AutoPhoto as a macOS Finder Quick Action to easily process images directly from Finder.

Please refer to the [Setup Quick Actions Guide](setup_quick_actions.md) for detailed instructions.
