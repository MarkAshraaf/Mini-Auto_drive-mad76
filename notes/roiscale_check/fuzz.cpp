// fuzz: detection in random / edge / tiny ROIs with the G4 settings, to find the abort (2026-12-09)
#include <opencv2/opencv.hpp>
#include <opencv2/aruco.hpp>
#include <fstream>
#include <random>
#include <cstdio>
int main(int argc, char** argv) {
  const int W = 1456, STEP = 1472, K = 1076;
  std::ifstream f(std::string(argv[1]) + "/frames.u8", std::ios::binary); std::vector<uint8_t> buf((size_t)1456 * 1088);
  auto dict = cv::aruco::generateCustomDictionary(8, 3);
  auto car = cv::makePtr<cv::aruco::Dictionary>(dict->bytesList.rowRange(0, 4).clone(), dict->markerSize, 1);
  auto p = cv::aruco::DetectorParameters::create();
  p->markerBorderBits = 1; p->cornerRefinementMethod = cv::aruco::CORNER_REFINE_CONTOUR;
  p->cornerRefinementMaxIterations = 30; p->cornerRefinementMinAccuracy = 0.01f; p->polygonalApproxAccuracyRate = 0.05f;
  p->perspectiveRemoveIgnoredMarginPerCell = 0.3;
  auto q = cv::makePtr<cv::aruco::DetectorParameters>(*p);
  q->adaptiveThreshWinSizeMin = 3; q->adaptiveThreshWinSizeMax = 15; q->adaptiveThreshWinSizeStep = 4; q->errorCorrectionRate = 1.0;
  std::mt19937 rng(1); long n = 0;
  for (int fr = 0; fr < 558; fr += 3) {
    f.seekg((size_t)fr * buf.size()); f.read((char*)buf.data(), buf.size());
    cv::Mat img = cv::Mat(K, STEP, CV_8UC1, buf.data())(cv::Rect(0, 0, W, K)).clone();
    for (int k = 0; k < 300; ++k) {
      int w = 1 + rng() % 400, h = 1 + rng() % 400, x = (int)(rng() % (W + 200)) - 100, y = (int)(rng() % (K + 200)) - 100;
      cv::Rect r = cv::Rect(x, y, w, h) & cv::Rect(0, 0, W, K); if (r.area() <= 0) continue;
      cv::Mat s; cv::resize(img(r), s, cv::Size(), 2.0, 2.0, cv::INTER_LINEAR);
      std::vector<int> ids; std::vector<std::vector<cv::Point2f>> c, rej;
      try { cv::aruco::detectMarkers(s, car, c, ids, q, rej); ++n; }
      catch (const cv::Exception& e) { std::printf("EXCEPTION frame %d roi %d,%d %dx%d: %s\n", fr, r.x, r.y, r.width, r.height, e.what()); return 1; }
    }
  }
  std::printf("no exception in %ld detections\n", n);
}
