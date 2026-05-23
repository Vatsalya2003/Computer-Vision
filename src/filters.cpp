/*
  Vatsalya Dabhi
  May 18 2026
  CS 5330 - Project 1
  All the image filter functions like greyscale, blur, sepia, etc.

  This file is compiled with vidDisplay.cpp using: make vid
*/

#include "filters.h"


// Converts color image to greyscale using just the blue channel
// Blue objects like sky and water appear brighter
// Skin tones appear darker compared to OpenCV's default greyscale
int greyscale(cv::Mat &src, cv::Mat &dst) {
    dst = src.clone();

    for (int i = 0; i < src.rows; i++) {
        for (int j = 0; j < src.cols; j++) {
            // Get the blue channel value (channel 0 in BGR)
            uchar blue = src.at<cv::Vec3b>(i, j)[0];

            // Set all three channels to the blue value
            dst.at<cv::Vec3b>(i, j)[0] = blue;
            dst.at<cv::Vec3b>(i, j)[1] = blue;
            dst.at<cv::Vec3b>(i, j)[2] = blue;
        }
    }

    return 0;
}

// Makes the image look old and vintage using sepia coefficients
int sepiaTone(cv::Mat &src, cv::Mat &dst) {
    dst = src.clone();

    for (int i = 0; i < src.rows; i++) {
        for (int j = 0; j < src.cols; j++) {
            // grab the original rgb values
            uchar b = src.at<cv::Vec3b>(i, j)[0];
            uchar g = src.at<cv::Vec3b>(i, j)[1];
            uchar r = src.at<cv::Vec3b>(i, j)[2];

            // apply sepia formula
            int newB = (int)(0.272 * r + 0.534 * g + 0.131 * b);
            int newG = (int)(0.349 * r + 0.686 * g + 0.168 * b);
            int newR = (int)(0.393 * r + 0.769 * g + 0.189 * b);

            // make sure values dont go over 255
            if (newB > 255) newB = 255;
            if (newG > 255) newG = 255;
            if (newR > 255) newR = 255;

            dst.at<cv::Vec3b>(i, j)[0] = newB;
            dst.at<cv::Vec3b>(i, j)[1] = newG;
            dst.at<cv::Vec3b>(i, j)[2] = newR;
        }
    }

    return 0;
}

// 5x5 blur using at method - slow version
// uses gaussian weights [1 2 4 2 1] in both directions
int blur5x5_1(cv::Mat &src, cv::Mat &dst) {
    dst = src.clone();

    // the 5x5 weight matrix
    int kernel[5][5] = {
        {1, 2, 4, 2, 1},
        {2, 4, 8, 4, 2},
        {4, 8, 16, 8, 4},
        {2, 4, 8, 4, 2},
        {1, 2, 4, 2, 1}
    };

    // skip outer 2 rows and columns
    for (int i = 2; i < src.rows - 2; i++) {
        for (int j = 2; j < src.cols - 2; j++) {

            int sumB = 0, sumG = 0, sumR = 0;

            // go through the 5x5 neighborhood
            for (int ki = -2; ki <= 2; ki++) {
                for (int kj = -2; kj <= 2; kj++) {
                    int w = kernel[ki + 2][kj + 2];
                    cv::Vec3b pixel = src.at<cv::Vec3b>(i + ki, j + kj);
                    sumB += pixel[0] * w;
                    sumG += pixel[1] * w;
                    sumR += pixel[2] * w;
                }
            }

            // divide by total weight (100) and assign
            dst.at<cv::Vec3b>(i, j)[0] = sumB / 100;
            dst.at<cv::Vec3b>(i, j)[1] = sumG / 100;
            dst.at<cv::Vec3b>(i, j)[2] = sumR / 100;
        }
    }

    return 0;
}

// 5x5 blur using separable filters - fast version
// does horizontal pass first, then vertical pass
// uses pointer access instead of at() for speed
int blur5x5_2(cv::Mat &src, cv::Mat &dst) {
    cv::Mat temp = src.clone();
    dst = src.clone();
    int w[5] = {1, 2, 4, 2, 1};

    // horizontal pass - blur left to right
    for (int i = 0; i < src.rows; i++) {
        cv::Vec3b *srcRow = src.ptr<cv::Vec3b>(i);
        cv::Vec3b *tempRow = temp.ptr<cv::Vec3b>(i);

        for (int j = 2; j < src.cols - 2; j++) {
            int sumB = 0, sumG = 0, sumR = 0;

            for (int k = -2; k <= 2; k++) {
                sumB += srcRow[j + k][0] * w[k + 2];
                sumG += srcRow[j + k][1] * w[k + 2];
                sumR += srcRow[j + k][2] * w[k + 2];
            }

            tempRow[j][0] = sumB / 10;
            tempRow[j][1] = sumG / 10;
            tempRow[j][2] = sumR / 10;
        }
    }

    // vertical pass - blur top to bottom
    for (int i = 2; i < src.rows - 2; i++) {
        cv::Vec3b *dstRow = dst.ptr<cv::Vec3b>(i);

        for (int j = 0; j < src.cols; j++) {
            int sumB = 0, sumG = 0, sumR = 0;

            for (int k = -2; k <= 2; k++) {
                cv::Vec3b *tempRow = temp.ptr<cv::Vec3b>(i + k);
                sumB += tempRow[j][0] * w[k + 2];
                sumG += tempRow[j][1] * w[k + 2];
                sumR += tempRow[j][2] * w[k + 2];
            }

            dstRow[j][0] = sumB / 10;
            dstRow[j][1] = sumG / 10;
            dstRow[j][2] = sumR / 10;
        }
    }

    return 0;
}

// Sobel X filter - detects vertical edges
// uses separable filters: [-1 0 1] horizontal, [1 2 1] vertical
int sobelX3x3(cv::Mat &src, cv::Mat &dst) {
    cv::Mat temp;
    temp.create(src.size(), CV_16SC3);
    dst.create(src.size(), CV_16SC3);

    // horizontal pass [-1 0 1]
    for (int i = 0; i < src.rows; i++) {
        cv::Vec3b *srcRow = src.ptr<cv::Vec3b>(i);
        cv::Vec3s *tempRow = temp.ptr<cv::Vec3s>(i);

        for (int j = 1; j < src.cols - 1; j++) {
            for (int c = 0; c < 3; c++) {
                tempRow[j][c] = -1 * srcRow[j - 1][c] + 0 * srcRow[j][c] + 1 * srcRow[j + 1][c];
            }
        }
    }

    // vertical pass [1 2 1]
    for (int i = 1; i < src.rows - 1; i++) {
        cv::Vec3s *dstRow = dst.ptr<cv::Vec3s>(i);

        for (int j = 0; j < src.cols; j++) {
            cv::Vec3s *topRow = temp.ptr<cv::Vec3s>(i - 1);
            cv::Vec3s *midRow = temp.ptr<cv::Vec3s>(i);
            cv::Vec3s *botRow = temp.ptr<cv::Vec3s>(i + 1);

            for (int c = 0; c < 3; c++) {
                dstRow[j][c] = topRow[j][c] + 2 * midRow[j][c] + botRow[j][c];
            }
        }
    }

    return 0;
}

// Sobel Y filter - detects horizontal edges
// uses separable filters: [1 2 1] horizontal, [1 0 -1] vertical
int sobelY3x3(cv::Mat &src, cv::Mat &dst) {
    cv::Mat temp;
    temp.create(src.size(), CV_16SC3);
    dst.create(src.size(), CV_16SC3);

    // horizontal pass [1 2 1]
    for (int i = 0; i < src.rows; i++) {
        cv::Vec3b *srcRow = src.ptr<cv::Vec3b>(i);
        cv::Vec3s *tempRow = temp.ptr<cv::Vec3s>(i);

        for (int j = 1; j < src.cols - 1; j++) {
            for (int c = 0; c < 3; c++) {
                tempRow[j][c] = srcRow[j - 1][c] + 2 * srcRow[j][c] + srcRow[j + 1][c];
            }
        }
    }

    // vertical pass [1 0 -1] (positive up)
    for (int i = 1; i < src.rows - 1; i++) {
        cv::Vec3s *dstRow = dst.ptr<cv::Vec3s>(i);

        for (int j = 0; j < src.cols; j++) {
            cv::Vec3s *topRow = temp.ptr<cv::Vec3s>(i - 1);
            cv::Vec3s *midRow = temp.ptr<cv::Vec3s>(i);
            cv::Vec3s *botRow = temp.ptr<cv::Vec3s>(i + 1);

            for (int c = 0; c < 3; c++) {
                dstRow[j][c] = topRow[j][c] + 0 * midRow[j][c] - botRow[j][c];
            }
        }
    }

    return 0;
}

// Gradient magnitude - combines sobel x and y
// uses sqrt(sx*sx + sy*sy) for each channel
int magnitude(cv::Mat &sx, cv::Mat &sy, cv::Mat &dst) {
    dst.create(sx.size(), CV_8UC3);

    for (int i = 0; i < sx.rows; i++) {
        cv::Vec3s *sxRow = sx.ptr<cv::Vec3s>(i);
        cv::Vec3s *syRow = sy.ptr<cv::Vec3s>(i);
        cv::Vec3b *dstRow = dst.ptr<cv::Vec3b>(i);

        for (int j = 0; j < sx.cols; j++) {
            for (int c = 0; c < 3; c++) {
                int val = (int)sqrt(sxRow[j][c] * sxRow[j][c] + syRow[j][c] * syRow[j][c]);
                // cap at 255
                if (val > 255) val = 255;
                dstRow[j][c] = val;
            }
        }
    }

    return 0;
}

// Blurs the image then reduces the number of color levels
// makes it look like a cartoon or poster
int blurQuantize(cv::Mat &src, cv::Mat &dst, int levels) {
    // blur first to smooth things out
    blur5x5_2(src, dst);

    int b = 255 / levels;

    for (int i = 0; i < dst.rows; i++) {
        cv::Vec3b *row = dst.ptr<cv::Vec3b>(i);

        for (int j = 0; j < dst.cols; j++) {
            for (int c = 0; c < 3; c++) {
                int val = row[j][c] / b;
                row[j][c] = val * b;
            }
        }
    }

    return 0;
}

// Splits image into 3 depth zones based on depth values
// close = full color, medium = sepia tone, far = greyscale
int depthLayers(cv::Mat &src, cv::Mat &depth, cv::Mat &dst) {
    dst = src.clone();

    for (int i = 0; i < src.rows; i++) {
        uchar *depthRow = depth.ptr<uchar>(i);
        cv::Vec3b *srcRow = src.ptr<cv::Vec3b>(i);
        cv::Vec3b *dstRow = dst.ptr<cv::Vec3b>(i);

        for (int j = 0; j < src.cols; j++) {
            int d = depthRow[j];

            if (d > 170) {
                // close objects - keep full color
                dstRow[j] = srcRow[j];

            } else if (d > 85) {
                // medium distance - apply sepia
                uchar b = srcRow[j][0];
                uchar g = srcRow[j][1];
                uchar r = srcRow[j][2];

                int newB = (int)(0.272 * r + 0.534 * g + 0.131 * b);
                int newG = (int)(0.349 * r + 0.686 * g + 0.168 * b);
                int newR = (int)(0.393 * r + 0.769 * g + 0.189 * b);

                if (newB > 255) newB = 255;
                if (newG > 255) newG = 255;
                if (newR > 255) newR = 255;

                dstRow[j][0] = newB;
                dstRow[j][1] = newG;
                dstRow[j][2] = newR;

            } else {
                // far objects - greyscale
                uchar grey = (srcRow[j][0] + srcRow[j][1] + srcRow[j][2]) / 3;
                dstRow[j][0] = grey;
                dstRow[j][1] = grey;
                dstRow[j][2] = grey;
            }
        }
    }

    return 0;
}

// Makes the image look like a hand-drawn pencil sketch
// combines blurred greyscale with edge detection
int pencilSketch(cv::Mat &src, cv::Mat &dst) {
    // step 1: make greyscale version
    cv::Mat grey;
    cv::cvtColor(src, grey, cv::COLOR_BGR2GRAY);
    cv::cvtColor(grey, dst, cv::COLOR_GRAY2BGR);

    // step 2: blur the greyscale to smooth it out
    cv::Mat blurred;
    blur5x5_2(dst, blurred);
    blur5x5_2(blurred, blurred);  // blur twice for stronger smoothing

    // step 3: get edges using sobel
    cv::Mat sobelX, sobelY, edges;
    sobelX3x3(src, sobelX);
    sobelY3x3(src, sobelY);
    magnitude(sobelX, sobelY, edges);

    // step 4: invert the edges so lines are dark on white background
    // like a real pencil drawing - dark lines on white paper
    dst.create(src.size(), CV_8UC3);

    for (int i = 0; i < src.rows; i++) {
        cv::Vec3b *blurRow = blurred.ptr<cv::Vec3b>(i);
        cv::Vec3b *edgeRow = edges.ptr<cv::Vec3b>(i);
        cv::Vec3b *dstRow = dst.ptr<cv::Vec3b>(i);

        for (int j = 0; j < src.cols; j++) {
            for (int c = 0; c < 3; c++) {
                // start with white paper (255)
                // subtract edges to create dark pencil lines
                // blend with blurred grey for shading
                int edge = 255 - edgeRow[j][c];
                int shade = blurRow[j][c];
                int val = (edge * shade) / 255;

                dstRow[j][c] = val;
            }
        }
    }

    return 0;
}

// Homelander laser eyes beams
// direction based on angle between both eyes
int laserEyes(cv::Mat &src, cv::Mat &dst) {
    dst = src.clone();

    static cv::CascadeClassifier faceCascade;
    static cv::CascadeClassifier eyeCascade;
    static bool loaded = false;
    static int frameCount = 0;
    frameCount++;

    if (!loaded) {
        faceCascade.load("../data/haarcascade_frontalface_alt2.xml");
        eyeCascade.load("../data/haarcascade_eye.xml");
        loaded = true;
    }

    cv::Mat grey;
    cv::cvtColor(src, grey, cv::COLOR_BGR2GRAY);

    std::vector<cv::Rect> faces;
    faceCascade.detectMultiScale(grey, faces, 1.1, 3, 0, cv::Size(80, 80));

    if (faces.size() == 0) return 0;

    cv::Rect face = faces[0];
    int faceMidX = face.x + face.width / 2;

    // look for eyes in top half of face
    cv::Rect eyeArea(face.x, face.y, face.width, face.height / 2);
    if (eyeArea.x < 0) eyeArea.x = 0;
    if (eyeArea.y < 0) eyeArea.y = 0;
    if (eyeArea.x + eyeArea.width > grey.cols)
        eyeArea.width = grey.cols - eyeArea.x;
    if (eyeArea.y + eyeArea.height > grey.rows)
        eyeArea.height = grey.rows - eyeArea.y;

    cv::Mat faceROI = grey(eyeArea);
    std::vector<cv::Rect> eyes;
    eyeCascade.detectMultiScale(faceROI, eyes, 1.1, 3, 0, cv::Size(20, 20));

    // sort into left and right eye
    cv::Point leftEye(-1, -1);
    cv::Point rightEye(-1, -1);

    for (int e = 0; e < eyes.size(); e++) {
        int ex = eyeArea.x + eyes[e].x + eyes[e].width / 2;
        int ey = eyeArea.y + eyes[e].y + eyes[e].height / 2;

        if (ex < faceMidX) {
            leftEye = cv::Point(ex, ey);
        } else {
            rightEye = cv::Point(ex, ey);
        }
    }

    // only shoot if both eyes found
    if (leftEye.x < 0 || rightEye.x < 0) return 0;

    // figure out beam direction from face position in frame
    // if face is on left side of screen, beams go left
    // if face is on right side, beams go right
    // if face is centered, beams go forward (right)
    float screenMidX = dst.cols / 2.0;
    float screenMidY = dst.rows / 2.0;

    // how far the face center is from screen center
    float faceCenterX = face.x + face.width / 2.0;
    float faceCenterY = face.y + face.height / 2.0;

    // calculate direction vector pointing away from screen center
    float dirX = faceCenterX - screenMidX;
    float dirY = faceCenterY - screenMidY;

    // normalize the direction
    float length = sqrt(dirX * dirX + dirY * dirY);
    if (length < 1) length = 1;
    dirX = dirX / length;
    dirY = dirY / length;

    float beamLength = 800;
    float pulse = sin(frameCount * 0.3) * 0.2 + 1.0;

    // glow layer
    cv::Mat glow = cv::Mat::zeros(src.size(), CV_8UC3);

    cv::Point bothEyes[2] = {leftEye, rightEye};

    for (int e = 0; e < 2; e++) {
        int ex = bothEyes[e].x;
        int ey = bothEyes[e].y;

        // beam end point follows face direction
        int endX = ex + (int)(dirX * beamLength);
        int endY = ey + (int)(dirY * beamLength);

        // thick red glow
        cv::line(glow, cv::Point(ex, ey), cv::Point(endX, endY),
                 cv::Scalar(0, 0, (int)(120 * pulse)), (int)(18 * pulse));

        // eye glow
        cv::circle(glow, cv::Point(ex, ey), (int)(15 * pulse),
                   cv::Scalar(50, 50, 255), -1);
    }

    // blur for soft glow
    cv::GaussianBlur(glow, glow, cv::Size(21, 21), 8);

    // add glow onto image
    for (int i = 0; i < dst.rows; i++) {
        cv::Vec3b *dstRow = dst.ptr<cv::Vec3b>(i);
        cv::Vec3b *glowRow = glow.ptr<cv::Vec3b>(i);

        for (int j = 0; j < dst.cols; j++) {
            for (int c = 0; c < 3; c++) {
                int val = dstRow[j][c] + glowRow[j][c];
                if (val > 255) val = 255;
                dstRow[j][c] = val;
            }
        }
    }

    // draw sharp beams on top
    for (int e = 0; e < 2; e++) {
        int ex = bothEyes[e].x;
        int ey = bothEyes[e].y;

        int endX = ex + (int)(dirX * beamLength);
        int endY = ey + (int)(dirY * beamLength);

        // red beam
        cv::line(dst, cv::Point(ex, ey), cv::Point(endX, endY),
                 cv::Scalar(0, 0, 255), 3);

        // white core
        cv::line(dst, cv::Point(ex, ey), cv::Point(endX, endY),
                 cv::Scalar(200, 200, 255), 1);

        // red glowing eye
        cv::circle(dst, cv::Point(ex, ey), (int)(10 * pulse),
                   cv::Scalar(0, 0, 255), -1);

        // white center
        cv::circle(dst, cv::Point(ex, ey), (int)(5 * pulse),
                   cv::Scalar(255, 255, 255), -1);
    }

    return 0;
}


// Spider-sense - curly glowing rays from behind the head
// only shows when face is fully visible on screen
int spiderSense(cv::Mat &src, std::vector<cv::Rect> &faces, cv::Mat &dst) {
    dst = src.clone();
    static int frame = 0;
    frame++;

    if (faces.size() == 0) return 0;

    cv::Rect face = faces[0];

    // make sure face isnt cut off at edges
    if (face.x < 20) return 0;
    if (face.y < 20) return 0;
    if (face.x + face.width > src.cols - 20) return 0;
    if (face.y + face.height > src.rows - 20) return 0;
    if (face.width < 100) return 0;

    // center point above the head
    int cx = face.x + face.width / 2;
    int cy = face.y - face.height / 6;

    // rays start past the hair not from forehead
    int gap = face.width / 2 + 13;

    // layer for the glow effect
    cv::Mat glow = cv::Mat::zeros(src.size(), CV_8UC3);

    int rays = 8;
    float len = 200;

    // draw each ray
    for (int n = 0; n < rays; n++) {
        // spread across top half only
        float a = 3.14159 + 0.3 + (3.14159 - 0.6) * n / (rays - 1);

        // make each ray pulse
        float p = sin(frame * 0.08 + n * 0.9) * 0.25 + 1.0;
        int rLen = (int)(len * p);

        // starting point with gap
        int sx = cx + (int)(cos(a) * gap);
        int sy = cy + (int)(sin(a) * gap);

        // draw curly line with segments
        int prevX = sx;
        int prevY = sy;

        for (int s = 1; s <= 15; s++) {
            float t = (float)s / 15;
            float dist = gap + t * rLen;

            // wavy curve that gets bigger at the end
            float wave = sin(t * 6.0 + frame * 0.15 + n * 1.2) * (8 + t * 15);
            int px = cx + (int)(cos(a) * dist + (-sin(a) * wave));
            int py = cy + (int)(sin(a) * dist + (cos(a) * wave));

            // gets dimmer toward tip
            float fade = 1.0 - t * 0.6;
            int bright = (int)(220 * fade);

            // rgb split for chromatic look
            cv::line(glow, cv::Point(prevX + 4, prevY), cv::Point(px + 4, py),
                     cv::Scalar(0, 0, bright), 6);
            cv::line(glow, cv::Point(prevX, prevY), cv::Point(px, py),
                     cv::Scalar(0, bright, 0), 6);
            cv::line(glow, cv::Point(prevX - 4, prevY), cv::Point(px - 4, py),
                     cv::Scalar(bright, 0, 0), 6);
            cv::line(glow, cv::Point(prevX, prevY), cv::Point(px, py),
                     cv::Scalar(bright / 2, bright / 2, bright / 2), 3);

            prevX = px;
            prevY = py;
        }
    }

    // arc behind the head
    cv::ellipse(glow, cv::Point(cx, cy), cv::Size(gap, gap),
                0, 180, 360, cv::Scalar(120, 120, 180), 4);
    cv::ellipse(glow, cv::Point(cx + 3, cy), cv::Size(gap, gap),
                0, 180, 360, cv::Scalar(0, 0, 120), 3);
    cv::ellipse(glow, cv::Point(cx - 3, cy), cv::Size(gap, gap),
                0, 180, 360, cv::Scalar(120, 0, 0), 3);

    // blur to make it glow
    cv::GaussianBlur(glow, glow, cv::Size(25, 25), 10);

    // add glow on top of image
    for (int i = 0; i < dst.rows; i++) {
        cv::Vec3b *d = dst.ptr<cv::Vec3b>(i);
        cv::Vec3b *g = glow.ptr<cv::Vec3b>(i);
        for (int j = 0; j < dst.cols; j++) {
            for (int c = 0; c < 3; c++) {
                int v = d[j][c] + g[j][c];
                if (v > 255) v = 255;
                d[j][c] = v;
            }
        }
    }

    // draw sharp rays on top of glow
    for (int n = 0; n < rays; n++) {
        float a = 3.14159 + 0.3 + (3.14159 - 0.6) * n / (rays - 1);
        float p = sin(frame * 0.08 + n * 0.9) * 0.25 + 1.0;
        int rLen = (int)(len * p);

        int prevX = cx + (int)(cos(a) * gap);
        int prevY = cy + (int)(sin(a) * gap);

        for (int s = 1; s <= 15; s++) {
            float t = (float)s / 15;
            float dist = gap + t * rLen;
            float wave = sin(t * 6.0 + frame * 0.15 + n * 1.2) * (8 + t * 15);
            int px = cx + (int)(cos(a) * dist + (-sin(a) * wave));
            int py = cy + (int)(sin(a) * dist + (cos(a) * wave));
            float fade = 1.0 - t * 0.6;

            // rgb lines
            cv::line(dst, cv::Point(prevX + 4, prevY), cv::Point(px + 4, py),
                     cv::Scalar(50, 50, (int)(255 * fade)), 3);
            cv::line(dst, cv::Point(prevX, prevY), cv::Point(px, py),
                     cv::Scalar(50, (int)(255 * fade), 50), 3);
            cv::line(dst, cv::Point(prevX - 4, prevY), cv::Point(px - 4, py),
                     cv::Scalar((int)(255 * fade), 50, 50), 3);
            // white center
            cv::line(dst, cv::Point(prevX, prevY), cv::Point(px, py),
                     cv::Scalar(255, 255, 255), 1);

            prevX = px;
            prevY = py;
        }
    }

    // put face back on top so rays go behind me
    cv::Rect area = face;
    area.x -= area.width / 4;
    area.y -= area.height / 4;
    area.width += area.width / 2;
    area.height += area.height / 2;

    if (area.x < 0) area.x = 0;
    if (area.y < 0) area.y = 0;
    if (area.x + area.width > src.cols) area.width = src.cols - area.x;
    if (area.y + area.height > src.rows) area.height = src.rows - area.y;

    src(area).copyTo(dst(area));

    return 0;
}
// Mirror effect - copies left half to right half flipped
int mirrorFace(cv::Mat &src, cv::Mat &dst) {
    dst = src.clone();

    int mid = src.cols / 2;

    for (int i = 0; i < src.rows; i++) {
        cv::Vec3b *srcRow = src.ptr<cv::Vec3b>(i);
        cv::Vec3b *dstRow = dst.ptr<cv::Vec3b>(i);

        for (int j = 0; j < mid; j++) {
            dstRow[src.cols - 1 - j] = srcRow[j];
        }
    }

    return 0;
}