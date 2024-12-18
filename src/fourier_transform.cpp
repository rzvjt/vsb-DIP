#include "image_io.hpp"
#include "display.hpp"
#include "fourier.hpp"
#include <opencv2/opencv.hpp>
#include <cmath>


void showImage(const cv::Mat& image, const std::string& windowName, int scaleFactor = 5) {
	cv::Mat result;
	image.convertTo(result, CV_8U);
	cv::Mat enlarged;
	cv::resize(result, enlarged, cv::Size(image.cols * scaleFactor, image.rows * scaleFactor), 0, 0, cv::INTER_NEAREST);
	show(windowName, enlarged);
}

int main() {
	cv::Mat src8UC3 = loadImage("lena64.png", cv::IMREAD_COLOR);
	cv::Mat gray;
	cv::cvtColor(src8UC3, gray, cv::COLOR_BGR2GRAY);
	cv::Mat grayFlt;
	gray.convertTo(grayFlt, CV_32F);
	cv::Mat phase = grayFlt.clone();
	cv::Mat logPowerSpectrum = grayFlt.clone();
	cv::Mat realMat = grayFlt.clone();
	cv::Mat imaginaryMat = grayFlt.clone();
	fourierTransform(grayFlt, realMat, imaginaryMat);
	for (int y = 0; y < grayFlt.rows; y++) {
		for (int x = 0; x < grayFlt.cols; x++) {
			double real = realMat.at<float>(y, x);
			double imaginary = imaginaryMat.at<float>(y, x);
			phase.at<float>(y, x) = std::atan2(imaginary, real);
			double powerSpectrumValue = real * real + imaginary * imaginary;
			logPowerSpectrum.at<float>(y, x) = std::log10(powerSpectrumValue);
		}
	}
	cv::normalize(logPowerSpectrum, logPowerSpectrum, 0, 255, cv::NORM_MINMAX);
	cv::normalize(phase, phase, 0, 255, cv::NORM_MINMAX);
	cv::Mat swappedLogPowerSpectrum = swapQuadrants(logPowerSpectrum);
	cv::Mat swappedPhase = swapQuadrants(phase);
	cv::Mat reconstructed = inverseFourierTransform(realMat, imaginaryMat);
	showImage(grayFlt, "Lana64");
	showImage(reconstructed, "Lana64 Reconstructed");
	showImage(swappedPhase, "Lana64 Phase Spectrum");
	showImage(swappedLogPowerSpectrum, "Lana64 Log Power Spectrum");
	waitForKey();
}
