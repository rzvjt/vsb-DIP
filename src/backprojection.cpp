#include "image_io.hpp"
#include "display.hpp"
#include <opencv2/opencv.hpp>
#include <iostream>


cv::Mat projection(const cv::Mat& image, const uint degrees = 180) {
    cv::Mat sinogram = cv::Mat::zeros(image.rows, degrees, CV_64F);
    cv::Point2f center(image.cols / 2.0, image.rows / 2.0);
    for (uint degree = 0; degree < degrees; degree++) {
        cv::Mat rotationMatrix = cv::getRotationMatrix2D(center, static_cast<double>(degree), 1.0);
        cv::Mat rotated;
        cv::warpAffine(image, rotated, rotationMatrix, image.size());
        cv::reduce(rotated, sinogram.col(degree), 1, cv::REDUCE_SUM, CV_64F);
    }
    return sinogram;
}

cv::Mat backprojectSinogram(const cv::Mat& sinogram, const uint width, const uint degrees = 180) {
    cv::Mat reconstructed = cv::Mat::zeros(sinogram.rows, width, CV_64F);
    cv::Point2f center(reconstructed.cols / 2.0, reconstructed.rows / 2.0);
    for (uint degree = 0; degree < degrees; degree++) {
        cv::Mat projection = sinogram.col(degree);
        cv::Mat projectionImage = cv::repeat(projection, 1, width);
        cv::Mat rotatedProjection;
        cv::Mat rotationMatrix = cv::getRotationMatrix2D(center, -static_cast<double>(degree), 1.0);
        cv::warpAffine(projectionImage, rotatedProjection, rotationMatrix, reconstructed.size());
        reconstructed += rotatedProjection;
    }
    return reconstructed;
}

static inline cv::Mat minMaxScale(const cv::Mat& image) {
	cv::Mat scaledSinogram = cv::Mat::zeros(image.rows, image.cols, CV_64F);
	double minVal, maxVal;
	cv::minMaxLoc(image, &minVal, &maxVal);
	scaledSinogram = (image - minVal) / (maxVal - minVal);
	return scaledSinogram;
}

int main() {
	cv::Mat gray = loadImage("circle.jpg", cv::IMREAD_GRAYSCALE);
	cv::Mat sinogram = projection(gray);
	cv::Mat sinogram360 = projection(gray, 360);
	cv::Mat scaledSinogram360 = minMaxScale(sinogram360);
    cv::Mat backprojected = backprojectSinogram(sinogram, gray.cols);
    cv::Mat scaledBackprojected = minMaxScale(backprojected);
	show("Original Image", gray);
	show("Sinogram 360 degrees", scaledSinogram360);
    show("Backprojected Image", scaledBackprojected);
	waitForKey();
}
