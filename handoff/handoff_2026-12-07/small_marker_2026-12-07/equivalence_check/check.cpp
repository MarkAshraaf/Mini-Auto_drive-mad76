// Compare old and new RoiTracker on recorded raw frames (2026-12-07)
#include "RoiTracker.hpp"
#include <fstream>
#include <chrono>
#include <cstdio>
#include <string>
int main(int argc, char** argv) {
  std::string dir = argv[1]; float scale = argc > 2 ? std::stof(argv[2]) : 1.0f; bool thr = argc > 3 && std::string(argv[3]) == "1";
  const int W = 1456, STEP = 1472, K = 1076, N = 558;
  std::ifstream f(dir + "/frames.u8", std::ios::binary); std::vector<uint8_t> buf((size_t)1456 * 1088);
  std::ifstream st(dir + "/stamps.csv"); std::string line; std::getline(st, line);
  auto dict = cv::aruco::generateCustomDictionary(8, 3);
  auto p = cv::aruco::DetectorParameters::create();
  p->markerBorderBits = 1; p->cornerRefinementMethod = cv::aruco::CORNER_REFINE_CONTOUR;
  p->cornerRefinementMaxIterations = 30; p->cornerRefinementMinAccuracy = 0.01f; p->polygonalApproxAccuracyRate = 0.05f;
  p->perspectiveRemoveIgnoredMarginPerCell = 0.3;
  mbmad::RoiTracker::Params rp; rp.roiSizeFactor = 3.0f; rp.vMax = 0.68f; rp.roiMaxHalfSize = 300.0f; rp.maxLostTime = 0.5f;
  rp.expectedCars = 4; rp.tileEveryN = 10; rp.markerLength = 0.021f; rp.frameTime = 0.025f;
#ifdef NEWCODE
  rp.roiScale = scale; rp.roiSmallThresh = thr;
#ifdef CARDICT
  rp.roiCarDict = argc > 4 && std::string(argv[4]) == "1";
#endif
#endif
  mbmad::RoiTracker tr(dict, p, 3, rp);
  std::vector<int> ids; std::vector<std::vector<cv::Point2f>> corners; double tsum = 0;
  for (int i = 0; i < N; ++i) {
    f.read((char*)buf.data(), buf.size()); std::getline(st, line);
    double t = std::stod(line.substr(line.find(",") + 1));
    cv::Mat img = cv::Mat(K, STEP, CV_8UC1, buf.data())(cv::Rect(0, 0, W, K)).clone();
    auto a = std::chrono::steady_clock::now();
    tr.detect(img, t, ids, corners);
    tsum += std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - a).count();
    std::printf("%d", i);
    for (size_t k = 0; k < ids.size(); ++k) std::printf(" id%d %.4f %.4f", ids[k], (corners[k][0].x+corners[k][2].x)/2, (corners[k][0].y+corners[k][2].y)/2);
    std::printf("\n");
  }
  std::fprintf(stderr, "avg detect time %.2f ms\n", tsum / N);
}
