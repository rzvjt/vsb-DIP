#include "fourier.hpp"
#include <cmath>


void fourierTransform(const cv::Mat& original, cv::Mat& real, cv::Mat& imaginary) {
	double invSqrtMN = 1.0 / std::sqrt(original.rows * original.cols);
	for (unsigned int y = 0; y < original.rows; y++) {
		for (unsigned int x = 0; x < original.cols; x++) {
			double realSum = 0;
			double imaginarySum = 0;
			for (unsigned int m = 0; m < original.rows; m++) {
				for (unsigned int n = 0; n < original.cols; n++) {
					double theta = 2 * CV_PI * (m * y / (double)original.rows + n * x / (double)original.cols);
					realSum += original.at<float>(m, n) * std::cos(theta);
					imaginarySum -= original.at<float>(m, n) * std::sin(theta);
				}
			}
			realSum *= invSqrtMN;
			imaginarySum *= invSqrtMN;
			real.at<float>(y, x) = realSum;
			imaginary.at<float>(y, x) = imaginarySum;
		}
	}
}

cv::Mat inverseFourierTransform(const cv::Mat& real, const cv::Mat& imaginary) {
	cv::Mat reconstructed = real.clone();
	double invSqrtMN = 1.0 / std::sqrt(reconstructed.rows * reconstructed.cols);
	for (int m = 0; m < reconstructed.rows; m++) {
		for (int n = 0; n < reconstructed.cols; n++) {
			double pxValue = 0;
			for (int k = 0; k < reconstructed.rows; k++) {
				for (int l = 0; l < reconstructed.cols; l++) {
					double theta = 2 * CV_PI * (m * k / (double)reconstructed.rows + n * l / (double)reconstructed.cols);
					double realPart = real.at<float>(k, l) * std::cos(theta);
					double imaginaryPart = imaginary.at<float>(k, l) * std::sin(theta);
					pxValue += realPart - imaginaryPart;
				}
			}
			reconstructed.at<float>(m, n) = pxValue * invSqrtMN;
		}
	}
	return reconstructed;
}

cv::Mat swapQuadrants(const cv::Mat& original) {
	cv::Mat swapped = original.clone();
	unsigned int halfRows = (original.rows + 1) / 2;
	unsigned int halfCols = (original.cols + 1) / 2;
	for (int y = 0; y < halfRows; y++) {
		for (int x = 0; x < halfCols; x++) {
			swapped.at<float>(y + halfRows, x + halfCols) = original.at<float>(y, x);
			swapped.at<float>(y, x) = original.at<float>(y + halfRows, x + halfCols);
		}
	}
	for (int y = 0; y < halfRows; y++) {
		for (int x = halfCols; x < original.cols; x++) {
			swapped.at<float>(y + halfRows, x - halfCols) = original.at<float>(y, x);
			swapped.at<float>(y, x) = original.at<float>(y + halfRows, x - halfCols);
		}
	}
	return swapped;
}
