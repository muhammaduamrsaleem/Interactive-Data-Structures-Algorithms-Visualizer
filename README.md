# Interactive-Data-Structures-Algorithms-Visualizer

The DSA Visualizer is a C++ application that implements the Data Structures
and Algorithms taught in our course, using the same programming concepts,
syntax, and techniques covered in lectures and labs. The Win32 API with
Direct2D/DirectWrite is used to provide a graphical interface.

## Build (Windows, MinGW)
g++ visualizer.cpp -o visualizer.exe -mwindows -ld2d1 -ldwrite -lgdi32
