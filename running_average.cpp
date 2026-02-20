#include <opencv2/opencv.hpp>

using namespace cv;

int main() {
    VideoCapture cap(0);
    Mat frame, gray, background, bgFloat, diff, result;
    
    cap >> frame;
    
    // Convertir primer frame a escala de grises con FOR
    gray = Mat(frame.rows, frame.cols, CV_8UC1);
    for (int i = 0; i < frame.rows; i++) {
        for (int j = 0; j < frame.cols; j++) {
            Vec3b pixel = frame.at<Vec3b>(i, j);
            gray.at<uchar>(i, j) = (pixel[0] + pixel[1] + pixel[2]) / 3;
        }
    }
    
    // Convertir a float para running average
    bgFloat = Mat(gray.rows, gray.cols, CV_32FC1);
    for (int i = 0; i < gray.rows; i++) {
        for (int j = 0; j < gray.cols; j++) {
            bgFloat.at<float>(i, j) = gray.at<uchar>(i, j);
        }
    }
    
    while (true) {
        cap >> frame;
        
        // Convertir a escala de grises con FOR
        gray = Mat(frame.rows, frame.cols, CV_8UC1);
        for (int i = 0; i < frame.rows; i++) {
            for (int j = 0; j < frame.cols; j++) {
                Vec3b pixel = frame.at<Vec3b>(i, j);
                gray.at<uchar>(i, j) = (pixel[0] + pixel[1] + pixel[2]) / 3;
            }
        }
        
        // Running Average con FOR: bgFloat = 0.05 * gray + 0.95 * bgFloat
        float alpha = 0.05;
        for (int i = 0; i < gray.rows; i++) {
            for (int j = 0; j < gray.cols; j++) {
                float currentPixel = gray.at<uchar>(i, j);
                float oldBackground = bgFloat.at<float>(i, j);
                bgFloat.at<float>(i, j) = alpha * currentPixel + (1 - alpha) * oldBackground;
            }
        }
        
        // Convertir bgFloat a 8-bit con FOR
        background = Mat(bgFloat.rows, bgFloat.cols, CV_8UC1);
        for (int i = 0; i < bgFloat.rows; i++) {
            for (int j = 0; j < bgFloat.cols; j++) {
                background.at<uchar>(i, j) = (uchar)bgFloat.at<float>(i, j);
            }
        }
        
        // Diferencia absoluta con FOR
        diff = Mat(gray.rows, gray.cols, CV_8UC1);
        for (int i = 0; i < gray.rows; i++) {
            for (int j = 0; j < gray.cols; j++) {
                int diferencia = abs(gray.at<uchar>(i, j) - background.at<uchar>(i, j));
                diff.at<uchar>(i, j) = diferencia;
            }
        }
        
        // Threshold con FOR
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
        
        if (waitKey(30) == 27) break;
    }
    
    return 0;
}