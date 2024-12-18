#include "image_io.hpp"
#include "display.hpp"
#include <opencv2/opencv.hpp>
#include <iostream>
#include <cmath>


inline static double calculateConductance(float delta, double sigmaSquared) {
	return std::exp(-(std::pow(delta, 2) / sigmaSquared));
}

int main() {
	cv::Mat src8UC3 = loadImage("valve.png", cv::IMREAD_COLOR);
	cv::Mat gray8UC1;
	cv::cvtColor(src8UC3, gray8UC1, cv::COLOR_BGR2GRAY);
	cv::Mat current;
	gray8UC1.convertTo(current, CV_32F);
	double deltaScale = 255.0;
	cv::Mat next = current.clone();
	unsigned int iterationCount = 1000;
	double sigma = 0.015;
	double lambda = 0.1;
	double sigmaSquared = std::pow(sigma, 2);
	for (unsigned int i = 0; i < iterationCount; ++i) {
		if (i % 100 == 0) {
			std::cout << "Iteration: " << i << std::endl;
		}
		for (unsigned int y = 1; y < gray8UC1.rows - 1; y++) {
			for (unsigned int x = 1; x < gray8UC1.cols - 1; x++) {
				float px = current.at<float>(y, x);
				float in = current.at<float>(y - 1, x);
				float is = current.at<float>(y + 1, x);
				float ie = current.at<float>(y, x + 1);
				float iw = current.at<float>(y, x - 1);
				double cn = calculateConductance((in - px) / deltaScale, sigmaSquared);
				double cs = calculateConductance((is - px) / deltaScale, sigmaSquared);
				double ce = calculateConductance((ie - px) / deltaScale, sigmaSquared);
				double cw = calculateConductance((iw - px) / deltaScale, sigmaSquared);
				double nextValue = px * (1 - lambda * (cn + cs + ce + cw));
				nextValue += lambda * (cn * in + cs * is + ce * ie + cw * iw);
				next.at<float>(y, x) = static_cast<float>(nextValue);
			}
		}
		std::swap(next, current);
	}
	cv::Mat result;
	current.convertTo(result, CV_8U);
	show("Valve", gray8UC1);
	show("Valve Anisotropic Diffusion", result);
	waitForKey();
}
