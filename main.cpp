#include <opencv2/opencv.hpp>
#include <atomic>
#include <filesystem>
#include <iostream>
#include <mutex>
#include <thread>

namespace fs = std::filesystem;

static cv::Mat grayWorldWhiteBalance(const cv::Mat &bgr) {
    CV_Assert(bgr.type() == CV_8UC3);

    cv::Scalar avg = cv::mean(bgr);
    double avgB = avg[0];
    double avgG = avg[1];
    double avgR = avg[2];
    double avgGray = (avgB + avgG + avgR) / 3.0;

    double scaleB = (avgB > 0.0) ? (avgGray / avgB) : 1.0;
    double scaleG = (avgG > 0.0) ? (avgGray / avgG) : 1.0;
    double scaleR = (avgR > 0.0) ? (avgGray / avgR) : 1.0;

    cv::Mat balanced;
    bgr.convertTo(balanced, CV_32F);

    std::vector<cv::Mat> channels;
    cv::split(balanced, channels);
    channels[0] *= static_cast<float>(scaleB);
    channels[1] *= static_cast<float>(scaleG);
    channels[2] *= static_cast<float>(scaleR);
    cv::merge(channels, balanced);

    cv::Mat clipped;
    cv::min(balanced, 255.0, balanced);
    cv::max(balanced, 0.0, balanced);
    balanced.convertTo(clipped, CV_8UC3);

    return clipped;
}

static cv::Mat autoBrightness(const cv::Mat &bgr) {
    CV_Assert(bgr.type() == CV_8UC3);

    cv::Mat gray;
    cv::cvtColor(bgr, gray, cv::COLOR_BGR2GRAY);
    cv::Scalar meanGray = cv::mean(gray);

    const double target = 128.0; // target mid-gray
    double alpha = (meanGray[0] > 1.0) ? (target / meanGray[0]) : 1.0;

    // Avoid extreme scaling
    alpha = std::max(0.25, std::min(alpha, 4.0));

    cv::Mat adjusted;
    bgr.convertTo(adjusted, CV_32F, alpha, 0.0);

    cv::min(adjusted, 255.0, adjusted);
    cv::max(adjusted, 0.0, adjusted);

    cv::Mat out;
    adjusted.convertTo(out, CV_8UC3);
    return out;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        std::cerr << "Usage: autophoto <image_path> [image_path ...]\n";
        return 1;
    }

    std::vector<fs::path> inputs;
    inputs.reserve(static_cast<size_t>(argc - 1));
    for (int i = 1; i < argc; ++i) {
        inputs.emplace_back(argv[i]);
    }

    unsigned int hw = std::thread::hardware_concurrency();
    if (hw == 0) {
        hw = 4;
    }
    unsigned int maxThreads = static_cast<unsigned int>(hw * 3 / 4);
    if (maxThreads == 0) {
        maxThreads = 1;
    }
    if (maxThreads > inputs.size()) {
        maxThreads = static_cast<unsigned int>(inputs.size());
    }

    std::atomic<size_t> index{0};
    std::atomic<int> failures{0};
    std::mutex ioMutex;

    auto worker = [&]() {
        while (true) {
            size_t i = index.fetch_add(1);
            if (i >= inputs.size()) {
                break;
            }

            fs::path inputPath = inputs[i];
            if (!fs::exists(inputPath)) {
                std::lock_guard<std::mutex> lock(ioMutex);
                std::cerr << "File not found: " << inputPath << "\n";
                ++failures;
                continue;
            }

            cv::Mat image = cv::imread(inputPath.string(), cv::IMREAD_COLOR);
            if (image.empty()) {
                std::lock_guard<std::mutex> lock(ioMutex);
                std::cerr << "Failed to read image: " << inputPath << "\n";
                ++failures;
                continue;
            }

            cv::Mat balanced = grayWorldWhiteBalance(image);
            cv::Mat corrected = autoBrightness(balanced);

            fs::path outputPath = inputPath.parent_path();
            std::string stem = inputPath.stem().string();
            std::string ext = inputPath.extension().string();
            if (ext.empty()) {
                outputPath /= (stem + "_a");
            } else {
                outputPath /= (stem + "_a" + ext);
            }

            if (!cv::imwrite(outputPath.string(), corrected)) {
                std::lock_guard<std::mutex> lock(ioMutex);
                std::cerr << "Failed to write image: " << outputPath << "\n";
                ++failures;
                continue;
            }

            {
                std::lock_guard<std::mutex> lock(ioMutex);
                std::cout << "Wrote: " << outputPath << "\n";
            }
        }
    };

    std::vector<std::thread> threads;
    threads.reserve(maxThreads);
    for (unsigned int t = 0; t < maxThreads; ++t) {
        threads.emplace_back(worker);
    }
    for (auto &t : threads) {
        t.join();
    }

    return (failures.load() == 0) ? 0 : 1;
}
