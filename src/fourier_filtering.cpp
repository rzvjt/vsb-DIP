#include "image_io.hpp"
#include "display.hpp"
#include <opencv2/opencv.hpp>
#include <iostream>
#include "fourier.hpp"
#include <cmath>


static inline cv::Mat filtrationMask(const unsigned int M, const unsigned int N, const unsigned int radius = 20) {
	cv::Mat mask = cv::Mat(M, N, CV_32FC1);
	for (int i = 0; i < M; i++) {
		for (int j = 0; j < N; j++) {
			mask.at<float>(i, j) = ((i - M / 2) * (i - M / 2) + (j - N / 2) * (j - N / 2) < radius * radius);
		}
	}
	return mask;
}

static inline cv::Mat filtration(cv::Mat& image, const cv::Mat& mask, const float maskValue, const uint bandSize = 20) {
	cv::Mat filtered = image.clone();
	unsigned int halfband = bandSize / 2;
	for (int i = 0; i < image.rows; i++) {
		for (int j = 0; j < image.cols; j++) {
			if (i == image.rows / 2 && (j < image.cols / 2 - halfband || j > image.cols / 2 + halfband)) {
				filtered.at<float>(i, j) = 0.0f;
			}
			else if (mask.at<float>(i, j) == maskValue) {
				filtered.at<float>(i, j) = 0.0f;
			}
		}
	}
	return filtered;
}

static inline cv::Mat loadGrayFloat(const std::string& fileName) {
	cv::Mat src8UC3 = loadImage(fileName, cv::IMREAD_COLOR);
	cv::Mat gray;
	cv::cvtColor(src8UC3, gray, cv::COLOR_BGR2GRAY);
	cv::Mat grayFlt;
	gray.convertTo(grayFlt, CV_32F);
	return grayFlt;
}

static inline void showImage(const cv::Mat& image, const std::string& name, int scaleFactor = 5) {
	cv::Mat result;
	image.convertTo(result, CV_8U);
	show(name, result);
}

static inline void filterImage(const std::string& name, const uint radius = 20, const uint bandSize = 20) {
	cv::Mat image = loadGrayFloat(name + ".png");
	cv::Mat real = image.clone();
	cv::Mat imaginary = image.clone();
	fourierTransform(image, real, imaginary);
	cv::Mat swappedReal = swapQuadrants(real);
	cv::Mat swappedImaginary = swapQuadrants(imaginary);
	cv::Mat mask = filtrationMask(image.rows, image.cols, radius);
	cv::Mat lowPassSwappedReal = filtration(swappedReal, mask, 0, bandSize);
	cv::Mat lowPassSwappedImaginary = filtration(swappedImaginary, mask, 0, bandSize);
	cv::Mat highPassSwappedReal = filtration(swappedReal, mask, 1, bandSize);
	cv::Mat highPassSwappedImaginary = filtration(swappedImaginary, mask, 1, bandSize);
	cv::Mat lowPassReal = swapQuadrants(lowPassSwappedReal);
	cv::Mat lowPassImaginary = swapQuadrants(lowPassSwappedImaginary);
	cv::Mat highPassReal = swapQuadrants(highPassSwappedReal);
	cv::Mat highPassImaginary = swapQuadrants(highPassSwappedImaginary);
	cv::Mat lowPassFiltered = inverseFourierTransform(lowPassReal, lowPassImaginary);
	cv::Mat highPassFiltered = inverseFourierTransform(highPassReal, highPassImaginary);
	showImage(image, name);
	showImage(lowPassFiltered, name + " low pass");
	showImage(highPassFiltered, name + " high pass");
}

int main() {
	filterImage("lena64");
	filterImage("lena64_noise");
	filterImage("lena64_noise2");
	filterImage("lena64_bars");
	waitForKey();
}
