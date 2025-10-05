#include <opencv2/opencv.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/photo.hpp>
#include <iostream>

int main(int argc, char **argv)
{
    if (argc < 3)
    {
        std::cout << "Usage: main.exe <input_image> <output_image>\n";
        return -1;
    }

    std::string input_path = argv[1];
    std::string output_path = argv[2];

    // Read image
    cv::Mat img = cv::imread(input_path);
    if (img.empty())
    {
        std::cerr << "Could not read image!\n";
        return -1;
    }

    cv::Mat img_sharp, img_denoise;

    // Sharpen image
    cv::Mat blurred;
    cv::GaussianBlur(img, blurred, cv::Size(0, 0), 1.0);
    cv::addWeighted(img, 1.2, blurred, -0.2, 0, img_sharp);

    // Denoise
    cv::fastNlMeansDenoisingColored(img_sharp, img_denoise, 3, 3, 7, 21);

    // Save output
    cv::imwrite(output_path, img_denoise);

    std::cout << "Enhanced image saved to: " << output_path << "\n";
    return 0;
}
