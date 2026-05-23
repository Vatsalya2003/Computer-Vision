Vatsalya Dabhi
NUID: 002566877
CS 5330 - Project 1

Time Travel Days: 0

All files are submitted on Gradescope.
GitHub: https://github.com/Vatsalya2003/Computer-Vision/tree/project1

How to build and run:
  cd src
  make clean
  make vid
  cp ../data/model_fp16.onnx ../bin/
  ../bin/vid

Keys:
  q - quit
  s - save screenshot
  c - back to color
  g - opencv greyscale
  h - custom greyscale (blue channel)
  j - sepia tone
  b - slow blur
  n - fast blur
  x - sobel x
  y - sobel y
  m - gradient magnitude
  l - blur + quantize
  f - face detection
  d - depth estimation
  1 - depth layers
  2 - pencil sketch
  3 - spider-sense
  4 - laser eyes
  5 - mirror face

Screenshots save to data/screenshots/ with filter name.

Notes:
- used onnx runtime 1.17.1 because newer version had issues with the model file
- need haarcascade_eye.xml in data folder for laser eyes
- face needs to be fully visible for spider-sense to work
- laser eyes only shows when both eyes are open and detected

LLM usage: I used Claude to help me understand opencv functions,
fix build errors, and learn how filters work and helping filter code and logic for cretive filters.
