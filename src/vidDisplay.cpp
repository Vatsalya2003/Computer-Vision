/*
  Vatsalya Dabhi
  NUID : 002566877
  May 18 2026
  CS 5330 - Project 1
  this file Opens webcam and shows live video.
  To build: make vid
  To run:   ../bin/vid
*/

#include <opencv2/opencv.hpp>
#include <iostream>
#include "filters.h"
#include "faceDetect.h"
#include "DA2Network.hpp"
#include <chrono>

// toggles a filter mode on/off
// if current mode matches the key, turn it off (go back to color)
// otherwise turn on the new mode
void toggleMode(char &mode, char key, const std::string &name) {
    if (mode == key) {
        mode = 'c';
        std::cout << name << " OFF" << std::endl;
    } else {
        mode = key;
        std::cout << name << " ON" << std::endl;
    }
}

int main() {
    // Open the default camera
    cv::VideoCapture cap(0);
    if (!cap.isOpened()) {
        std::cout << "Cannot open camera" << std::endl;
        return -1;
    }

    cv::Mat frame;
    cv::Mat displayFrame;  // stores current filtered image for saving
    char mode = 'c';  // track which filter is active
    // set up depth network
    DA2Network da_net("../bin/model_fp16.onnx");

    // Main loop grab frames until user quits
    while (true) {
        cap >> frame;
        if (frame.empty()) {
            continue;
        }

        // Apply the current mode
        if (mode == 'g') {
            cv::Mat grey;
            cv::cvtColor(frame, grey, cv::COLOR_BGR2GRAY);
            cv::cvtColor(grey, displayFrame, cv::COLOR_GRAY2BGR);
            cv::imshow("Video", displayFrame);
        } else if (mode == 'h') {
            greyscale(frame, displayFrame);
            cv::imshow("Video", displayFrame);
        } else if (mode == 'j') {
            sepiaTone(frame, displayFrame);
            cv::imshow("Video", displayFrame);
        } else if (mode == 'b') {
            auto start = std::chrono::steady_clock::now();
            blur5x5_1(frame, displayFrame);
            auto end = std::chrono::steady_clock::now();
            std::cout << "Slow blur: "
                      << std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count()
                      << " ms" << std::endl;
            cv::imshow("Video", displayFrame);
        } else if (mode == 'n') {
            auto start = std::chrono::steady_clock::now();
            blur5x5_2(frame, displayFrame);
            auto end = std::chrono::steady_clock::now();
            std::cout << "Fast blur: "
                      << std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count()
                      << " ms" << std::endl;
            cv::imshow("Video", displayFrame);
        } else if (mode == 'x') {
            cv::Mat sobelX;
            sobelX3x3(frame, sobelX);
            cv::convertScaleAbs(sobelX, displayFrame);
            cv::imshow("Video", displayFrame);
        } else if (mode == 'y') {
            cv::Mat sobelY;
            sobelY3x3(frame, sobelY);
            cv::convertScaleAbs(sobelY, displayFrame);
            cv::imshow("Video", displayFrame);
        } else if (mode == 'm') {
            cv::Mat sobelX, sobelY;
            sobelX3x3(frame, sobelX);
            sobelY3x3(frame, sobelY);
            magnitude(sobelX, sobelY, displayFrame);
            cv::imshow("Video", displayFrame);
        } else if (mode == 'l') {
            blurQuantize(frame, displayFrame, 10);
            cv::imshow("Video", displayFrame);
        } else if (mode == 'f') {
            cv::Mat grey;
            cv::cvtColor(frame, grey, cv::COLOR_BGR2GRAY);
            std::vector<cv::Rect> faces;
            detectFaces(grey, faces); 
            displayFrame = frame.clone();
            drawBoxes(displayFrame, faces);
            cv::imshow("Video", displayFrame);
        } else if (mode == 'd') {
            cv::Mat depth;
            float scale = 256.0 / (float)frame.rows;
            if (scale > 1.0) scale = 1.0;
            da_net.set_input(frame, scale);
            da_net.run_network(depth, frame.size());
            cv::applyColorMap(depth, displayFrame, cv::COLORMAP_INFERNO);
            cv::imshow("Video", displayFrame);
        } else if (mode == '1') {
            cv::Mat depth;
            float scale = 256.0 / (float)frame.rows;
            if (scale > 1.0) scale = 1.0;
            da_net.set_input(frame, scale);
            da_net.run_network(depth, frame.size());
            depthLayers(frame, depth, displayFrame);
            cv::imshow("Video", displayFrame);
        } else if (mode == '2') {
            pencilSketch(frame, displayFrame);
            cv::imshow("Video", displayFrame);
        } else if (mode == '3') {
            cv::Mat grey;
            cv::cvtColor(frame, grey, cv::COLOR_BGR2GRAY);
            std::vector<cv::Rect> faces;
            detectFaces(grey, faces);
            spiderSense(frame, faces, displayFrame);
            cv::imshow("Video", displayFrame);
        } else if (mode == '4') {
            laserEyes(frame, displayFrame);
            cv::imshow("Video", displayFrame);
        } else if (mode == '5') {
            mirrorFace(frame, displayFrame);
            cv::imshow("Video", displayFrame);
        } else {
            displayFrame = frame.clone();
            cv::imshow("Video", displayFrame);
        }

        char key = cv::waitKey(10);
        if (key == 'q') {
            break;
        } else if (key == 's') {
            // save screenshot with filter name
            std::string name;
            if (mode == 'c') name = "original";
            else if (mode == 'g') name = "greyscale";
            else if (mode == 'h') name = "custom_greyscale";
            else if (mode == 'j') name = "sepia";
            else if (mode == 'b') name = "slow_blur";
            else if (mode == 'n') name = "fast_blur";
            else if (mode == 'x') name = "sobel_x";
            else if (mode == 'y') name = "sobel_y";
            else if (mode == 'm') name = "magnitude";
            else if (mode == 'l') name = "quantize";
            else if (mode == 'f') name = "face_detect";
            else if (mode == 'd') name = "depth";
            else if (mode == '1') name = "depth_layers";
            else if (mode == '2') name = "pencil_sketch";
            else if (mode == '3') name = "spider_sense";
            else if (mode == '4') name = "laser_eyes";
            else if (mode == '5') name = "mirror_face";
            else name = "unknown";

            std::string path = "../data/screenshots/ss_" + name + ".jpg";
            cv::imwrite(path, displayFrame);
            std::cout << "Saved: " << path << std::endl;
       
        } else if (key == 'g') {
            toggleMode(mode, 'g', "Greyscale");
        } else if (key == 'h') {
            toggleMode(mode, 'h', "Custom greyscale");
        } else if (key == 'j') {
            toggleMode(mode, 'j', "Sepia");
        } else if (key == 'b') {
            toggleMode(mode, 'b', "Blur");
        } else if (key == 'n') {
            toggleMode(mode, 'n', "Fast blur");
        } else if (key == 'x') {
            toggleMode(mode, 'x', "Sobel X");
        } else if (key == 'y') {
            toggleMode(mode, 'y', "Sobel Y");
        } else if (key == 'm') {
            toggleMode(mode, 'm', "Magnitude");
        } else if (key == 'l') {
            toggleMode(mode, 'l', "Quantize");
        } else if (key == 'f') {
            toggleMode(mode, 'f', "Face detect");
        } else if (key == 'd') {
            toggleMode(mode, 'd', "Depth");
        } else if (key == '1') {
            toggleMode(mode, '1', "Depth layers");
        } else if (key == '2') {
            toggleMode(mode, '2', "Pencil sketch");
        } else if (key == '3') {
            toggleMode(mode, '3', "Spider-Sense");
        } else if (key == '4') {
            toggleMode(mode, '4', "Laser eyes");
        } else if (key == '5') {
            toggleMode(mode, '5', "Mirror face");
        }
    }
    return 0;
}
