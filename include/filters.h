/*
  Vatsalya Dabhi
  June 2026
  CS 5330 - Project 1
  Header file for the filter functions.
*/

#ifndef FILTERS_H
#define FILTERS_H

#include <opencv2/opencv.hpp>

// Converts a color image to greyscale using blue channel
int greyscale(cv::Mat &src, cv::Mat &dst);

// Makes image look old and vintage
int sepiaTone(cv::Mat &src, cv::Mat &dst);

// 5x5 blur using at method - slow version
int blur5x5_1(cv::Mat &src, cv::Mat &dst);

// 5x5 blur using separable filters - fast version
int blur5x5_2(cv::Mat &src, cv::Mat &dst);

// Sobel X - finds vertical edges
int sobelX3x3(cv::Mat &src, cv::Mat &dst);

// Sobel Y - finds horizontal edges
int sobelY3x3(cv::Mat &src, cv::Mat &dst);

// Combines sobel x and y into one edge image
int magnitude(cv::Mat &sx, cv::Mat &sy, cv::Mat &dst);

// Blurs and reduces colors to make image look like a cartoon
int blurQuantize(cv::Mat &src, cv::Mat &dst, int levels);

// Splits image into 3 depth zones with different filters
int depthLayers(cv::Mat &src, cv::Mat &depth, cv::Mat &dst);

// Makes image look like a pencil sketch
int pencilSketch(cv::Mat &src, cv::Mat &dst);

// Homelander laser eyes effect
int laserEyes(cv::Mat &src, cv::Mat &dst);

// Spider-sense glowing rays from behind head
int spiderSense(cv::Mat &src, std::vector<cv::Rect> &faces, cv::Mat &dst);

// Mirror effect - makes face symmetrical
int mirrorFace(cv::Mat &src, cv::Mat &dst);

#endif
