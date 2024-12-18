#pragma once
#include <opencv2/opencv.hpp>
#include <utility>

// Sobel gradient of a CV_64F image: {magnitude, direction}.
std::pair<cv::Mat, cv::Mat> sobelEdges(const cv::Mat& image);

// Non-maximum suppression of the gradient magnitude along the gradient direction.
cv::Mat thinEdges(const cv::Mat& gradientMag, const cv::Mat& gradientDir);
