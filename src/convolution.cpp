#include "image_io.hpp"
#include "display.hpp"
#include <opencv2/opencv.hpp>
#include <iostream>
#include <array>


int main() {
	cv::Mat src8uc3Img = loadImage("lena.png", cv::IMREAD_COLOR);
	cv::Mat gray8uc1Img;
	cv::cvtColor(src8uc3Img, gray8uc1Img, cv::COLOR_BGR2GRAY);
	show("Lena gray", gray8uc1Img);
	cv::Mat gray8uc1ImgResult = gray8uc1Img.clone();
	std::array<std::array<uchar, 5>, 5> mask = {{
		{1, 4, 6, 4, 1},
		{4, 16, 24, 16, 4},
		{6, 24, 36, 24, 6},
		{4, 16, 24, 16, 4},
		{1, 4, 6, 4, 1}
	}};
	unsigned int maskDivisor = 256;
	unsigned int maskBorderSize = mask.size() / 2;
	for (unsigned int y = maskBorderSize; y < gray8uc1Img.rows - maskBorderSize; y++) {
		for (unsigned int x = maskBorderSize; x < gray8uc1Img.cols - maskBorderSize; x++) {
			unsigned int pixelSum = 0;
			for (int a = 0; a < mask.size(); a++) {
				for (int b = 0; b < mask.size(); b++) {
					pixelSum += mask[a][b] * gray8uc1Img.at<uchar>(y + a - maskBorderSize, x + b - maskBorderSize);
				}
			}
			gray8uc1ImgResult.at<uchar>(y, x) = pixelSum / maskDivisor;
		}
	}
	show("Lena gray convolution", gray8uc1ImgResult);
	waitForKey();
}
