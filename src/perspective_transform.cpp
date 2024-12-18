#include "image_io.hpp"
#include "display.hpp"
#include <opencv2/opencv.hpp>
#include <iostream>
#include <array>
#include <algorithm>


cv::Mat calculateTransfomationMatrix(
        const std::array<uint, 8>& from,
        const std::array<uint, 8>& to) {
    cv::Mat leftSide = cv::Mat::zeros(8, 8, CV_64F);
    cv::Mat rightSide = cv::Mat::zeros(8, 1, CV_64F);
    for (uint i = 0; i < 4; i++) {
        const int x = from[i * 2];
        const int y = from[i * 2 + 1];
        const int x_hat = to[i * 2];
        const int y_hat = to[i * 2 + 1];
        std::array<double, 9> xArr = {y, 1, 0, 0, 0, -x_hat * x , -x_hat * y, -x_hat};
        std::array<double, 9> yArr = {0, 0, x, y, 1, -y_hat * x , -y_hat * y, -y_hat};
        for (uint j = 0; j < 8; j++) {
            leftSide.at<double>(i * 2, j) = xArr[j];
            leftSide.at<double>(i * 2 + 1, j) = yArr[j];
        }
        rightSide.at<double>(i * 2, 0) = -x;
        rightSide.at<double>(i * 2 + 1, 0) = 0.0;
    }
    cv::Mat result = cv::Mat::zeros(8, 1, CV_64F);
    bool solved = cv::solve(leftSide, rightSide, result, cv::DECOMP_LU);
    if (!solved) {
        throw std::runtime_error("Failed to solve system of equations!");
    }
    cv::Mat resultMatrix = cv::Mat::zeros(3, 3, CV_64F);
    resultMatrix.at<double>(0, 0) = 1.0;
    for (uint i = 1; i < 9; i++) {
        resultMatrix.at<double>(i / 3, i % 3) = result.at<double>(i - 1, 0);
    }
    return resultMatrix;
}

cv::Vec2i transformCoordinates(cv::Vec2i coords, const cv::Mat& transformationMatrix) {
    cv::Mat result = transformationMatrix * cv::Mat(cv::Vec3d(coords[0], coords[1], 1.0f));
    cv::Vec3d transformed(result.at<double>(0, 0), result.at<double>(1, 0), result.at<double>(2, 0));
    double x = transformed[0] / transformed[2];
    double y = transformed[1] / transformed[2];
    return cv::Vec2i(std::round(x), std::round(y));
}

cv::Mat transformImage(
        const cv::Mat fromImage,
        const cv::Mat toImage,
        const std::array<uint, 8>& fromPoints,
        const std::array<uint, 8>& toPoints) {
    cv::Mat transformation = calculateTransfomationMatrix(fromPoints, toPoints);
    cv::Mat resultImage = toImage.clone();
    for (int y = 0; y < fromImage.rows; ++y) {
        for (int x = 0; x < fromImage.cols; ++x) {
            cv::Vec2i newCoords = transformCoordinates(cv::Vec2i(x, y), transformation);
            resultImage.at<cv::Vec3b>(newCoords[1], newCoords[0]) = fromImage.at<cv::Vec3b>(y, x);
        }
    }
    return resultImage;
}

int main() {
	cv::Mat original = loadImage("vsb.jpg", cv::IMREAD_COLOR);
	cv::Mat flag = loadImage("flag.png", cv::IMREAD_COLOR);
    std::array<uint, 8> fromPoints = {0, 0, 323, 0, 323, 215, 0, 215};
    std::array<uint, 8> toPoints = {69, 107, 227, 76, 228, 122, 66, 134};
    cv::Mat transformed = transformImage(flag, original, fromPoints, toPoints);
	show("Transformed Image", transformed);
	waitForKey();
}
