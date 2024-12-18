#include "image_io.hpp"
#include "display.hpp"
#include <opencv2/opencv.hpp>
#include <iostream>
#include <vector>
#include <algorithm>


std::vector<int> calculateHistogram(const cv::Mat& grayImage) {
    std::vector<int> histogram(256, 0);
    for (int i = 0; i < grayImage.rows; ++i) {
        for (int j = 0; j < grayImage.cols; ++j) {
            int pixelValue = grayImage.at<uchar>(i, j);
            histogram[pixelValue]++;
        }
    }
    return histogram;
}

template <typename T>
cv::Mat histogramImage(const std::vector<T>& histogram) {
    int histHeight = 400;
    int histWidth = 512;
    int binWidth = histWidth / histogram.size();
    cv::Mat histImage(histHeight, histWidth, CV_8UC3, cv::Scalar(255, 255, 255));
    std::vector<int> normalizedHist(histogram.size());
    int maxHistValue = *std::max_element(histogram.begin(), histogram.end());
    for (int i = 0; i < histogram.size(); ++i) {
        normalizedHist[i] = static_cast<int>((static_cast<double>(histogram[i]) / maxHistValue) * histHeight);
    }
    for (int i = 0; i < histogram.size(); ++i) {
        cv::Point top(i * binWidth, histHeight);
        cv::Point bottom(i * binWidth, histHeight - normalizedHist[i]);
        cv::line(histImage, top, bottom, cv::Scalar(0, 0, 0), binWidth, cv::LINE_8);
    }
    return histImage;
}

std::vector<double> calculateHistogramCDF(const std::vector<int>& histogram) {
    std::vector<double> histogramCDF(histogram.size());
    histogramCDF[0] = static_cast<double>(histogram[0]);
    for (int i = 1; i < histogram.size(); ++i) {
        histogramCDF[i] = histogramCDF[i - 1] + static_cast<double>(histogram[i]);
    }
    return histogramCDF;
}

cv::Mat equalizeImage(const cv::Mat& original, const std::vector<double>& histogramCDF) {
    double cdfMin = *std::find_if(histogramCDF.begin(), histogramCDF.end(), [](double value) {return value > 0.0;});
    std::vector<int> brightnessLUT(histogramCDF.size());
    int totalSize = original.rows * original.cols;
    for (int i = 0; i < brightnessLUT.size(); ++i) {
        brightnessLUT[i] = static_cast<int>(std::round((histogramCDF[i] - cdfMin) / (totalSize - cdfMin) * 255));
    }
    cv::Mat equalized = original.clone();
    for (int i = 0; i < original.rows; ++i) {
        for (int j = 0; j < original.cols; ++j) {
            equalized.at<uchar>(i, j) = brightnessLUT[original.at<uchar>(i, j)];
        }
    }
    return equalized;
}

int main() {
	cv::Mat gray = loadImage("uneq.jpg", cv::IMREAD_GRAYSCALE);
    std::vector<int> histogram = calculateHistogram(gray);
    std::vector<double> histogramCDF = calculateHistogramCDF(histogram);
    cv::Mat equalized = equalizeImage(gray, histogramCDF);
    std::vector<int> equalizedHistogram = calculateHistogram(equalized);
    std::vector<double> equalizedHistogramCDF = calculateHistogramCDF(equalizedHistogram);
    show("Original Histogram", histogramImage(histogram));
    show("Original Histogram CDF", histogramImage(histogramCDF));
    show("Equalized Histogram", histogramImage(equalizedHistogram));
    show("Equalized Histogram CDF", histogramImage(equalizedHistogramCDF));
	show("Original Image", gray);
    show("Equalized Image", equalized);
	waitForKey();
}
