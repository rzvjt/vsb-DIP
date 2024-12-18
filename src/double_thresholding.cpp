#include "image_io.hpp"
#include "display.hpp"
#include <opencv2/opencv.hpp>
#include <iostream>
#include "edges.hpp"
#include <cmath>
#include <sstream>


cv::Mat thinned, thresholded;

void recursiveEmit(const cv::Mat& gradientMag, cv::Mat& output, int x, int y, const uint th1, const uint th2) {
    if (x < 0 || y < 0 || x >= gradientMag.cols || y >= gradientMag.rows) return;
    if (output.at<uchar>(y, x) == 255) return;
    if (gradientMag.at<uchar>(y, x) < th1) return;
    output.at<uchar>(y, x) = 255;
    recursiveEmit(gradientMag, output, x + 1, y, th1, th2);
    recursiveEmit(gradientMag, output, x - 1, y, th1, th2);
    recursiveEmit(gradientMag, output, x, y + 1, th1, th2);
    recursiveEmit(gradientMag, output, x, y - 1, th1, th2);
}

cv::Mat thresholdMagnitudes(const cv::Mat& gradientMag, const uint th1, const uint th2) {
	cv::Mat resultMag = cv::Mat::zeros(gradientMag.rows, gradientMag.cols, CV_8U);
	for (uint y = 0; y < gradientMag.rows; ++y) {
		for (uint x = 0; x < gradientMag.cols; ++x) {
			uchar currentGM = gradientMag.at<uchar>(y, x);
			if (currentGM > th2) {
				recursiveEmit(gradientMag, resultMag, x, y, th1, th2);
			}
		}
	}
	return resultMag;
}

void onThresholdChange(int, void*) {
    int th1 = std::max(cv::getTrackbarPos("Th 1", "Thresholded Edges"), 1);
    int th2 = std::max(cv::getTrackbarPos("Th 2", "Thresholded Edges"), th1 + 1);
    cv::setTrackbarPos("Th 1", "Thresholded Edges", th1);
    cv::setTrackbarPos("Th 2", "Thresholded Edges", th2);
    thresholded = thresholdMagnitudes(thinned, th1, th2);
    std::ostringstream title;
    title << "Thresholded Edges (Th1: " << th1 << ", Th2: " << th2 << ")";
    cv::setWindowTitle("Thresholded Edges", title.str());
    show("Thresholded Edges", thresholded);
}

int main() {
	cv::Mat gray = loadImage("valve.png", cv::IMREAD_GRAYSCALE);
	gray.convertTo(gray, CV_64F, 1.0 / 255.0);
	auto gradient = sobelEdges(gray);
	cv::Mat& gradientMag = gradient.first;
	cv::Mat& gradientDir = gradient.second;
	cv::Mat thinnedEdges = thinEdges(gradientMag, gradientDir);
	thinnedEdges.convertTo(thinned, CV_8U, 255.0);
	thresholded = thinned.clone();
    show("Thresholded Edges", thresholded);
    cv::createTrackbar("Th 1", "Thresholded Edges", nullptr, 255, onThresholdChange);
    cv::createTrackbar("Th 2", "Thresholded Edges", nullptr, 255, onThresholdChange);
    cv::setTrackbarPos("Th 1", "Thresholded Edges", 50);
    cv::setTrackbarPos("Th 2", "Thresholded Edges", 100);
    onThresholdChange(0, nullptr);
	waitForKey();
}
