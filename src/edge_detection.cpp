#include "image_io.hpp"
#include "display.hpp"
#include <opencv2/opencv.hpp>
#include <iostream>
#include "edges.hpp"
#include <cmath>


int main() {
	cv::Mat gray = loadImage("valve.png", cv::IMREAD_GRAYSCALE);
	gray.convertTo(gray, CV_64F, 1.0 / 255.0);
	auto gradient = sobelEdges(gray);
	cv::Mat& gradientMag = gradient.first;
	cv::Mat& gradientDir = gradient.second;
	cv::Mat thinnedEdges = thinEdges(gradientMag, gradientDir);
	show("Original Image", gray);
	show("Edges", gradientMag);
	show("Thinned Edges", thinnedEdges);
	waitForKey();
}
