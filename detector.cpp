#include <opencv2/opencv.hpp>
#include <iostream>
#include <vector>

using namespace cv;
using namespace std;

// Function to identify the shape based on the number of vertices
string getShape(int vertices) {
    if (vertices == 3) return "Triangle";
    if (vertices == 4) return "Rectangle/Square";
    if (vertices == 5) return "Pentagon";
    if (vertices == 6) return "Hexagon";
    if (vertices > 7) return "Circle/Oval";
    return "Unknown";
}

int main(int argc, char** argv) {
    // If an image path is provided as an argument, use it; otherwise, default to 'test.png'
    string imagePath = (argc > 1) ? argv[1] : "test.png";

    // Load the image
    Mat frame = imread(imagePath);
    if (frame.empty()) {
        cerr << "Error: Could not load image at " << imagePath << endl;
        cout << "Usage: ./Detector [path_to_image]" << endl;
        return -1;
    }

    Mat hsv, gray, blurred, canny;

    // 1. Preprocessing for Shape Detection
    GaussianBlur(frame, blurred, Size(3, 3), 0); // Smaller kernel for sharper edges
    cvtColor(blurred, gray, COLOR_BGR2GRAY);
    Canny(gray, canny, 30, 100); // Lower thresholds for light colors like yellow

    // 2. Find Contours
    vector<vector<Point>> contours;
    findContours(canny, contours, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);

    cout << "--- Detection Results ---" << endl;
    int count = 0;
    for (const auto& contour : contours) {
        double area = contourArea(contour);
        if (area < 100) { // Keep even small shapes for debugging
            continue;
        }

        // Approximate the shape
        vector<Point> approx;
        approxPolyDP(contour, approx, 0.02 * arcLength(contour, true), true);

        // 3. Identify Color (Sampler at the center of the contour)
        Moments m = moments(contour);
        if (m.m00 == 0) continue;
        Point center(m.m10 / m.m00, m.m01 / m.m00);

        // Get HSV value of the center pixel
        cvtColor(frame, hsv, COLOR_BGR2HSV);
        Vec3b hsv_pixel = hsv.at<Vec3b>(center.y, center.x);
        int h = hsv_pixel[0]; // Hue
        int s = hsv_pixel[1]; // Saturation
        int v = hsv_pixel[2]; // Value

        string color = "Unknown";
        if (s < 40) color = "White/Gray";
        else if (v < 40) color = "Black";
        else if (h < 15 || h > 165) color = "Red";
        else if (h < 40) color = "Yellow";
        else if (h < 85) color = "Green";
        else if (h < 135) color = "Blue";
        else if (h < 160) color = "Purple/Magenta";

        string shapeName = getShape(approx.size());
        string label = color + " " + shapeName;
        
        // Print all significant objects
        cout << "Object found: Color=" << color << " (H:" << h << ", S:" << s << ", V:" << v 
             << "), Shape=" << shapeName << " (" << approx.size() << " vertices), Area=" << area << endl;

        if (area > 500) { // Only draw if big enough
            count++;
            drawContours(frame, vector<vector<Point>>{approx}, -1, Scalar(0, 255, 0), 2);
            putText(frame, label, Point(center.x - 50, center.y), FONT_HERSHEY_SIMPLEX, 0.5, Scalar(0, 0, 0), 2);
        }
    }

    // Save and Display results
    imwrite("result.png", frame);
    cout << "-------------------------" << endl;
    cout << "Result saved to result.png" << endl;

    // Only show window if GUI is available
    if (getenv("DISPLAY")) {
        imshow("Shape and Color Detector", frame);
        cout << "Press any key to exit..." << endl;
        waitKey(0);
    } else {
        cout << "Headless mode: Skipping window display." << endl;
    }

    destroyAllWindows();
    return 0;
}
