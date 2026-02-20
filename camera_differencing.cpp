#include <opencv2/opencv.hpp>

using namespace cv;

int main() {
    VideoCapture cap(0);
    Mat frame, gray, background, diff, result;
    bool captured = false;
    
    while (true) {
        cap >> frame;
        
        /
        gray = Mat(frame.rows, frame.cols, CV_8UC1);
        for (int i = 0; i < frame.rows; i++) {
            for (int j = 0; j < frame.cols; j++) {
                Vec3b pixel = frame.at<Vec3b>(i, j);
               
                gray.at<uchar>(i, j) = (pixel[0] + pixel[1] + pixel[2]) / 3;
            }
        }
        
        if (captured) {
            
            diff = Mat(gray.rows, gray.cols, CV_8UC1);
            for (int i = 0; i < gray.rows; i++) {
                for (int j = 0; j < gray.cols; j++) {
                    int diferencia = abs(gray.at<uchar>(i, j) - background.at<uchar>(i, j));
                    diff.at<uchar>(i, j) = diferencia;
                }
            }
            
            
            result = Mat(diff.rows, diff.cols, CV_8UC1);
            for (int i = 0; i < diff.rows; i++) {
                for (int j = 0; j < diff.cols; j++) {
                    if (diff.at<uchar>(i, j) > 30) {
                        result.at<uchar>(i, j) = 255;  
                    } else {
                        result.at<uchar>(i, j) = 0;    
                    }
                }
            }
            
            imshow("Deteccion", result);
        }
        
        imshow("Camara", frame);
        
        int key = waitKey(30);
        if (key == 27) break;
        if (key == 'b') {
            background = gray.clone();
            captured = true;
        }
    }
    
    return 0;
}