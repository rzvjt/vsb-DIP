#pragma once
#include <opencv2/opencv.hpp>

// Naive 2D DFT of a CV_32F image, normalized by 1/sqrt(M*N).
// real and imaginary must be preallocated CV_32F matrices of the same size.
void fourierTransform(const cv::Mat& original, cv::Mat& real, cv::Mat& imaginary);

// Naive 2D inverse DFT, normalized by 1/sqrt(M*N).
cv::Mat inverseFourierTransform(const cv::Mat& real, const cv::Mat& imaginary);

// Swaps diagonal quadrants so the zero frequency ends up in the center (and back).
cv::Mat swapQuadrants(const cv::Mat& original);
