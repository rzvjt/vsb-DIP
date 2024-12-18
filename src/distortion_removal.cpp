#include "image_io.hpp"
#include "display.hpp"
#include <opencv2/opencv.hpp>
#include <iostream>
#include <cmath>
#include <sstream>


cv::Mat original, undistorted;

cv::Vec3b bilinearInterpolation(const cv::Mat& image, double x, double y) {
    int x0 = std::max(std::min(static_cast<int>(std::floor(x)), image.cols - 1), 0);
    int x1 = std::max(std::min(x0 + 1, image.cols - 1), 0);
    int y0 = std::max(std::min(static_cast<int>(std::floor(y)), image.rows - 1), 0);
    int y1 = std::max(std::min(y0 + 1, image.rows - 1), 0);
    double alpha = x - x0;
    double beta = y - y0;
    cv::Vec3f out = (1 - alpha) * (1 - beta) * image.at<cv::Vec3f>(y0, x0) +
        alpha * (1 - beta) * image.at<cv::Vec3f>(y0, x1) +
        (1 - alpha) * beta * image.at<cv::Vec3f>(y1, x0) +
        alpha * beta * image.at<cv::Vec3f>(y1, x1);
    return cv::Vec3b(out[0], out[1], out[2]);
}

cv::Mat removeRadialDistortion(cv::Mat& undistorted, const cv::Mat& original, double k1, double k2) {
    double cu = original.cols / 2.0;
    double cv = original.rows / 2.0;
    for (int yn = 0; yn < original.rows; ++yn) {
        for (int xn = 0; xn < original.cols; ++xn) {
            double x_bar = (xn - cu) / cu;
            double y_bar = (yn - cv) / cv;
            double r2 = x_bar * x_bar + y_bar * y_bar;
            double phi = 1 + k1 * r2 + k2 * r2 * r2;
            double xd = x_bar / phi;
            double yd = y_bar / phi;
            double xd_img = xd * cu + cu;
            double yd_img = yd * cv + cv;
            undistorted.at<cv::Vec3b>(yn, xn) = bilinearInterpolation(original, xd_img, yd_img);
        }
    }
    return undistorted;
}

void onTrackbarChange(int, void*) {
    double k1 = (cv::getTrackbarPos("K1 Slider", "Undistorted") - 500) / 1000.0;
    double k2 = (cv::getTrackbarPos("K2 Slider", "Undistorted") - 500) / 1000.0;
    removeRadialDistortion(undistorted, original, k1, k2);
    std::ostringstream title;
    title.precision(2);
    title << std::fixed << "Undistorted (K1: " << k1 << ", K2: " << k2 << ")";
    cv::setWindowTitle("Undistorted", title.str());
    show("Undistorted", undistorted);
}

int main() {
    cv::Mat image = loadImage("distorted_window.jpg");
    image.convertTo(original, CV_32FC3, 1.0);
    undistorted = cv::Mat(original.rows, original.cols, CV_8UC3);
    removeRadialDistortion(undistorted, original, 1, 1);
    show("Undistorted", undistorted);
    cv::createTrackbar("K1 Slider", "Undistorted", nullptr, 1000, onTrackbarChange);
    cv::createTrackbar("K2 Slider", "Undistorted", nullptr, 1000, onTrackbarChange);
    cv::setTrackbarPos("K1 Slider", "Undistorted", 500);
    cv::setTrackbarPos("K2 Slider", "Undistorted", 500);
    waitForKey();
}
