/*
  Vatsalya Dabhi 
  NUID : 002566877
  May 18 2026
  CS 5330 - Project 1
  this file Reads an image and displays it. Press 'q' to quit.
  To build: make imgDisplay
  To run:   ../bin/imgDisplay
*/

#include <opencv2/opencv.hpp>
#include <iostream>

int main() {
    // Read the image from file
    cv::Mat image = cv::imread("../data/spd.jpeg");

    // Check if image was loaded successfully
    if (image.empty()) {
        std::cout << "Could not open image" << std::endl;
        return -1;
    }

    // Display the image in a window
    cv::imshow("Display", image);

    // Loop and wait for keypress, quit on 'q'
    while (true) {
        char key = cv::waitKey(10);
        if (key == 'q') {
            break;
        }
    }

    return 0;
}