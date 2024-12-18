# Digital Image Processing

Digital image processing exercises in C++17 with OpenCV 4. Most algorithms are written by hand on top of `cv::Mat`; OpenCV is used for loading, displaying and a few basic operations.

## Structure

| Folder | Contents |
| --- | --- |
| [src/](src/) | One program per file, each with its own `main` |
| [utils/](utils/) | Code shared between programs, built as the `dip_utils` library |
| [images/](images/) | Input images used by the programs |
| [results/](results/) | Output images saved by the programs |

## Requirements (Fedora)

```sh
sudo dnf install gcc-c++ cmake ninja-build opencv-devel
```

`ninja-build` is optional: leave out `-G Ninja` below to use Make instead.

## Building and running

```sh
cmake -S . -B build -G Ninja    # configure (Release by default)
cmake --build build             # build every program
./build/edge_detection          # run one of them
```

To build only one program: `cmake --build build --target edge_detection`. For a debug build, configure with `-DCMAKE_BUILD_TYPE=Debug`.

Every program opens OpenCV windows; press any key in a window to exit. Every image shown is also saved, at full size, to `results/<program>/<window name>.png` (for the slider programs, whenever a slider moves). The images below come from there.

## Programs

### Convolution

Program: [`convolution`](src/convolution.cpp). 5x5 Gaussian blur written as a manual convolution (`lena.png`).

| lena gray | lena gray convolution |
| :---: | :---: |
| ![lena gray](results/convolution/lena_gray.png) | ![lena gray convolution](results/convolution/lena_gray_convolution.png) |

### Anisotropic diffusion

Program: [`anisotropic_diffusion`](src/anisotropic_diffusion.cpp). Perona–Malik edge-preserving smoothing, 1000 iterations (`valve.png`).

| valve | valve anisotropic diffusion |
| :---: | :---: |
| ![valve](results/anisotropic_diffusion/valve.png) | ![valve anisotropic diffusion](results/anisotropic_diffusion/valve_anisotropic_diffusion.png) |

### Discrete Fourier Transform

Program: [`fourier_transform`](src/fourier_transform.cpp). Phase and log power spectrum of an image (`lena64.png`, shown 5x enlarged).

| lana64 | lana64 phase spectrum | lana64 log power spectrum |
| :---: | :---: | :---: |
| ![lana64](results/fourier_transform/lana64.png) | ![lana64 phase spectrum](results/fourier_transform/lana64_phase_spectrum.png) | ![lana64 log power spectrum](results/fourier_transform/lana64_log_power_spectrum.png) |

### Inverse Discrete Fourier Transform

Program: [`fourier_transform`](src/fourier_transform.cpp). Reconstruction of the image from its spectrum with the inverse DFT.

| lana64 | lana64 reconstructed |
| :---: | :---: |
| ![lana64](results/fourier_transform/lana64.png) | ![lana64 reconstructed](results/fourier_transform/lana64_reconstructed.png) |

### Filtering in frequency domain

Program: [`fourier_filtering`](src/fourier_filtering.cpp). Low-pass and high-pass filtering in the frequency domain (`lena64*.png`).

| lena64 | lena64 low pass | lena64 high pass |
| :---: | :---: | :---: |
| ![lena64](results/fourier_filtering/lena64.png) | ![lena64 low pass](results/fourier_filtering/lena64_low_pass.png) | ![lena64 high pass](results/fourier_filtering/lena64_high_pass.png) |

| lena64 noise | lena64 noise low pass | lena64 noise high pass |
| :---: | :---: | :---: |
| ![lena64 noise](results/fourier_filtering/lena64_noise.png) | ![lena64 noise low pass](results/fourier_filtering/lena64_noise_low_pass.png) | ![lena64 noise high pass](results/fourier_filtering/lena64_noise_high_pass.png) |

| lena64 noise2 | lena64 noise2 low pass | lena64 noise2 high pass |
| :---: | :---: | :---: |
| ![lena64 noise2](results/fourier_filtering/lena64_noise2.png) | ![lena64 noise2 low pass](results/fourier_filtering/lena64_noise2_low_pass.png) | ![lena64 noise2 high pass](results/fourier_filtering/lena64_noise2_high_pass.png) |

| lena64 bars | lena64 bars low pass | lena64 bars high pass |
| :---: | :---: | :---: |
| ![lena64 bars](results/fourier_filtering/lena64_bars.png) | ![lena64 bars low pass](results/fourier_filtering/lena64_bars_low_pass.png) | ![lena64 bars high pass](results/fourier_filtering/lena64_bars_high_pass.png) |

### Lens distortion removal

Program: [`distortion_removal`](src/distortion_removal.cpp). Removes radial lens distortion, with `K1`/`K2` sliders; the saved image is the last slider setting (`distorted_window.jpg`).

| undistorted |
| :---: |
| ![undistorted](results/distortion_removal/undistorted.png) |

### Histogram equalization

Program: [`histogram_equalization`](src/histogram_equalization.cpp). Histogram equalization of a low-contrast image (`uneq.jpg`). The program also shows the histograms and their CDFs before and after.

| original image | equalized image |
| :---: | :---: |
| ![original image](results/histogram_equalization/original_image.png) | ![equalized image](results/histogram_equalization/equalized_image.png) |

### Projective transform

Program: [`perspective_transform`](src/perspective_transform.cpp). Projects a flag onto a building with a homography (`flag.png` onto `vsb.jpg`).

| transformed image |
| :---: |
| ![transformed image](results/perspective_transform/transformed_image.png) |

### Edge detection

Program: [`edge_detection`](src/edge_detection.cpp). Sobel gradient magnitude (`valve.png`).

| original image | edges |
| :---: | :---: |
| ![original image](results/edge_detection/original_image.png) | ![edges](results/edge_detection/edges.png) |

### Edge thinning

Program: [`edge_detection`](src/edge_detection.cpp). Non-maximum suppression of the gradient magnitude along the gradient direction.

| thinned edges |
| :---: |
| ![thinned edges](results/edge_detection/thinned_edges.png) |

### Double thresholding

Program: [`double_thresholding`](src/double_thresholding.cpp). Hysteresis thresholding of the thinned edges, with `Th 1`/`Th 2` sliders; the saved image is the last slider setting (`valve.png`).

| thresholded edges |
| :---: |
| ![thresholded edges](results/double_thresholding/thresholded_edges.png) |

### Backprojection

Program: [`backprojection`](src/backprojection.cpp). Sinogram of an image and its reconstruction by unfiltered backprojection (`circle.jpg`).

| original image | sinogram 360 degrees | backprojected image |
| :---: | :---: | :---: |
| ![original image](results/backprojection/original_image.png) | ![sinogram 360 degrees](results/backprojection/sinogram_360_degrees.png) | ![backprojected image](results/backprojection/backprojected_image.png) |
