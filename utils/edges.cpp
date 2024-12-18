#include "edges.hpp"
#include <array>
#include <cmath>


std::pair<cv::Mat, cv::Mat> sobelEdges(const cv::Mat& image) {
	static cv::Matx<double, 3, 3> sobelX = {-1, 0, 1, -2, 0, 2, -1, 0, 1};
	static cv::Matx<double, 3, 3> sobelY = {-1, -2, -1, 0, 0, 0, 1, 2, 1};
	cv::Mat gradientMag = cv::Mat::zeros(image.rows, image.cols, CV_64F);
	cv::Mat gradientDir = cv::Mat::zeros(image.rows, image.cols, CV_64F);
	for (uint y = 1; y < image.rows - 1; ++y) {
		for (uint x = 1; x < image.cols - 1; ++x) {
			double G_x = 0.0;
			double G_y = 0.0;
			for (uint i = 0; i < 3; i++) {
				for (uint j = 0; j < 3; j++) {
					G_x += sobelX(i, j) * image.at<double>(y - 1 + i, x - 1 + j);
					G_y += sobelY(i, j) * image.at<double>(y - 1 + i, x - 1 + j);
				}
			}
			gradientMag.at<double>(y, x) = std::sqrt(G_x * G_x + G_y * G_y);
			gradientDir.at<double>(y, x) = std::atan2(G_y, G_x);
		}
	}
	return {gradientMag, gradientDir};
}

cv::Mat thinEdges(const cv::Mat& gradientMag, const cv::Mat& gradientDir) {
	static std::array<int, 5> mapX = { -1, -1, 0, 1, 1 };
	static std::array<int, 5> mapY = { 0, -1, -1, -1, 0 };
	cv::Mat thinnedMag = cv::Mat::zeros(gradientMag.rows, gradientMag.cols, CV_64F);
	for (uint y = 1; y < gradientDir.rows - 1; ++y) {
		for (uint x = 1; x < gradientDir.cols - 1; ++x) {
			double theta = std::fmod(gradientDir.at<double>(y, x) + CV_PI, CV_PI);
			uint qd = static_cast<uint>(theta / (CV_PI / 4));
			double beta = theta - qd * (CV_PI / 4);
			double t = qd % 2 ? 1 - std::tan((CV_PI / 4) - beta) : std::tan(beta);
			double frontA = gradientMag.at<double>(y + mapY[qd], x + mapX[qd]);
			double frontB = gradientMag.at<double>(y + mapY[qd + 1], x + mapX[qd + 1]);
			double backA = gradientMag.at<double>(y - mapY[qd], x - mapX[qd]);
			double backB = gradientMag.at<double>(y - mapY[qd + 1], x - mapX[qd + 1]);
			double front = (1 - t) * frontA + t * frontB;
			double back = (1 - t) * backA + t * backB;
			double currentGM = gradientMag.at<double>(y, x);
			thinnedMag.at<double>(y, x) = currentGM > front and currentGM > back ? currentGM : 0.0;
		}
	}
	return thinnedMag;
}
