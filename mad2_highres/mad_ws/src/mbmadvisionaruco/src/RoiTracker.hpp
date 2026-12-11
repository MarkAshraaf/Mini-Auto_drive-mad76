/**
  * @brief C++ class RoiTracker for ArUco car marker detection in regions of interest
  *
  * Instead of searching the whole image in every frame, each tracked car is
  * searched only in a small box (ROI) around its predicted position.
  * New or lost cars are found by searching one tile of the image per frame
  * (round robin), so the whole image is covered every tileGrid^2 searches.
  *
  * Prediction and ROI size are based on the camera timestamps: if frames are
  * lost, the ROI grows by the distance a car can drive at maximum speed in
  * the elapsed time, so the car is found again in the first frame after a pause.
  * If all expected cars are tracked, the tile search runs only every
  * tileEveryN-th frame to save processing time.
  *
  * This file is part of MAD.
  * MAD is free software: you can redistribute it and/or modify it under the terms
  * of the GNU General Public License as published by the Free Software Foundation,
  * either version 3 of the License, or (at your option) any later version.
  * MAD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY
  * without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
  * See the GNU General Public License for more details.
  * You should have received a copy of the GNU General Public License along with MAD.
  * If not, see <https://www.gnu.org/licenses/>.
  */

#include <opencv2/opencv.hpp>
#include <opencv2/aruco.hpp>
#include <algorithm>
#include <cmath>
#include <map>
#include <vector>


namespace mbmad {

class RoiTracker
{
public:
    struct Params
    {
        float roiSizeFactor = 4.0f; // ROI half size in multiples of the marker side length (one frame of motion)
        float roiMinHalfSize = 40.0f; // minimum ROI half size [px]
        float roiMaxHalfSize = 300.0f; // maximum ROI half size [px], beyond that the tile search takes over
        float vMax = 0.68f; // maximum car speed [m/s] for ROI growth after lost frames
        float markerLength = 0.021f; // car marker side length [m], converts vMax to px/s
        float frameTime = 0.025f; // nominal frame time [s]
        float maxLostTime = 0.5f; // a track is deleted after this time without detection [s]
        int tileGrid = 2; // the image is split into tileGrid x tileGrid tiles
        int expectedCars = 0; // number of cars on the track, 0 = unknown (tile search in every frame)
        int tileEveryN = 10; // tile search every N-th frame while all expected cars are tracked
        int confirmFrames = 2; // a new track is published after this many detections
        float roiScale = 1.0f; // car ROIs are enlarged by this factor before detection (1 = off, 2 = small markers)
        bool roiSmallThresh = false; // car ROIs use small adaptive threshold windows 3/15/4 (false = off)
        bool roiCarDict = false; // car ROIs use a dictionary of the car markers only with 1-bit error correction (false = off)
        // "read through the paper square" (2026-12-11): if a tracked car is not found in its ROI, the white paper
        // square of the sticker (found reliably) is shrunk to the marker size and the bits are read there;
        // accepted only as the expected car (position, size, angle, bits). false = off (behaviour before)
        bool roiPaperRead = false;
        float paperRatio = 0.624f; // marker side / paper square side (measured on track G, 21 mm markers)
        int paperMaxBits = 1; // max wrong inner bits vs the expected car code
        float paperGate = 10.0f; // max distance of the paper square centre from the predicted position [px]
        int paperMaxRun = 3; // max consecutive frames of a car found only via the paper square
    };

    RoiTracker(const cv::Ptr<cv::aruco::Dictionary>& dictionary,
               const cv::Ptr<cv::aruco::DetectorParameters>& detectorParams,
               const int carMaxId, const Params& params)
        : dictionary(dictionary), roiDictionary(dictionary), detectorParams(detectorParams), roiDetectorParams(detectorParams),
          carMaxId(carMaxId), params(params)
    {
        // own parameter copy for the car ROIs, so tiles and frame markers keep the original parameters
        if (params.roiSmallThresh || params.roiCarDict) {
            roiDetectorParams = cv::makePtr<cv::aruco::DetectorParameters>(*detectorParams);
        }
        if (params.roiSmallThresh) {
            roiDetectorParams->adaptiveThreshWinSizeMin = 3;
            roiDetectorParams->adaptiveThreshWinSizeMax = 15;
            roiDetectorParams->adaptiveThreshWinSizeStep = 4;
        }
        if (params.roiCarDict) {
            // the full dictionary (cars + frame markers) has Hamming distance 2 -> no error correction possible;
            // the car markers 0..carMaxId alone have distance >= 3 -> 1 wrong bit can be corrected safely
            roiDictionary = cv::makePtr<cv::aruco::Dictionary>(dictionary->bytesList.rowRange(0, carMaxId + 1).clone(),
                                                               dictionary->markerSize, 1);
            roiDetectorParams->errorCorrectionRate = 1.0; // corrected bits = maxCorrectionBits x rate = 1
        }
        if (params.roiPaperRead) {
            for (int k = 0; k <= carMaxId; ++k) {
                carBits.push_back(cv::aruco::Dictionary::getBitsFromByteList(dictionary->bytesList.row(k), dictionary->markerSize));
            }
        }
    }

    ~RoiTracker() = default;

    /**
     * @brief Detect car markers in the ROIs of the tracked cars and in one tile
     * @param img image
     * @param t camera timestamp of the image [s]
     * @param ids [out] ids of the confirmed cars detected in this frame
     * @param corners [out] marker corners in image coordinates
     */
    void detect(const cv::Mat& img, const double t, std::vector<int>& ids, std::vector<std::vector<cv::Point2f>>& corners)
    {
        ids.clear();
        corners.clear();
        rois.clear();
        candIds.clear();
        candCorners.clear();
        candPaper.clear();
        const cv::Rect imgRect(0, 0, img.cols, img.rows);
        tileGridRect = imgRect;

        // search ROIs around the predicted positions of the tracked cars
        for (const auto& [id, track] : tracks) {
            const cv::Point2f pred = predict(track, t);
            const float half = roiHalfSize(track, t);
            const cv::Rect roi = cv::Rect(cv::Point(cvRound(pred.x - half), cvRound(pred.y - half)),
                                          cv::Point(cvRound(pred.x + half), cvRound(pred.y + half))) & imgRect;
            if (roi.area() > 0) {
                rois.push_back(roi);
                const std::size_t n0 = candIds.size();
                detectIn(img, roi, params.roiScale, roiDictionary, roiDetectorParams);
                if (params.roiPaperRead && track.angleValid && track.seen >= params.confirmFrames
                    && track.paperRun < params.paperMaxRun
                    && std::find(candIds.begin() + static_cast<std::ptrdiff_t>(n0), candIds.end(), id) == candIds.end()) {
                    paperRead(img, roi, id, track, pred);
                }
            }
        }

        // search one tile (round robin) for new or lost cars: in every frame, or only every
        // tileEveryN-th frame while all expected cars are tracked
        ++frameCtr;
        tileSearched = !allCarsTracked(t) || (frameCtr % static_cast<uint64_t>(std::max(params.tileEveryN, 1)) == 0U);
        if (tileSearched) {
            const int tileCount = params.tileGrid * params.tileGrid;
            tileIdx = static_cast<int>(tileCtr++ % static_cast<uint64_t>(tileCount));
            tile = tileRect(imgRect, tileIdx);
            detectIn(img, tile, 1.0f, dictionary, detectorParams);
        }

        // assign candidates to tracks: for each tracked car the candidate closest to its prediction
        std::vector<bool> used(candIds.size(), false);
        for (auto it = tracks.begin(); it != tracks.end(); ) {
            Track& track = it->second;
            const cv::Point2f pred = predict(track, t);
            const float gate = roiHalfSize(track, t);
            int best = -1;
            float bestDist = gate;
            for (std::size_t i = 0; i < candIds.size(); ++i) {
                if (candIds[i] == it->first) {
                    const float dist = static_cast<float>(cv::norm(center(candCorners[i]) - pred));
                    if (dist < bestDist) {
                        best = static_cast<int>(i);
                        bestDist = dist;
                    }
                }
            }
            if (best >= 0) {
                const cv::Point2f pos = center(candCorners[best]);
                const double dt = t - track.lastSeen;
                track.vel = (dt > 1e-4) ? (pos - track.pos) / static_cast<float>(dt) : cv::Point2f(0.0f, 0.0f);
                track.pos = pos;
                if (candPaper[best]) {
                    ++track.paperRun; // size and angle are only taken from normal readings
                } else {
                    track.size = sideLength(candCorners[best]);
                    track.angle = angleOf(candCorners[best]);
                    track.angleValid = true;
                    track.paperRun = 0;
                }
                track.lastSeen = t;
                ++track.seen;
                if (track.seen >= params.confirmFrames) {
                    ids.push_back(it->first);
                    corners.push_back(candCorners[best]);
                }
            }
            // all candidates with this id are consumed (duplicates of the same marker)
            for (std::size_t i = 0; i < candIds.size(); ++i) {
                if (candIds[i] == it->first) {
                    used[i] = true;
                }
            }
            if (t - track.lastSeen > static_cast<double>(params.maxLostTime)) {
                it = tracks.erase(it);
            }
            else {
                ++it;
            }
        }

        // new tracks from unassigned candidates, unless they lie on an existing track
        // (a marker of a tracked car read with a wrong id)
        for (std::size_t i = 0; i < candIds.size(); ++i) {
            if (used[i] || tracks.count(candIds[i]) > 0) {
                continue;
            }
            const cv::Point2f pos = center(candCorners[i]);
            const float size = sideLength(candCorners[i]);
            bool onTrack = false;
            for (const auto& [id, track] : tracks) {
                if (cv::norm(track.pos - pos) < 1.5f * std::max(size, track.size)) {
                    onTrack = true;
                }
            }
            if (!onTrack) {
                tracks[candIds[i]] = Track { pos, cv::Point2f(0.0f, 0.0f), size, t, 1, angleOf(candCorners[i]), true, 0 };
                if (params.confirmFrames <= 1) {
                    ids.push_back(candIds[i]);
                    corners.push_back(candCorners[i]);
                }
            }
        }
    }

    /**
     * @brief Draw the tile grid, the searched tile and the ROIs for display
     */
    void draw(cv::Mat& img) const
    {
        // colors visible in color and in grayscale images
        const bool gray = img.channels() == 1;
        const cv::Scalar colorRoi = gray ? cv::Scalar(255) : cv::Scalar(0, 255, 0);
        const cv::Scalar colorTile = gray ? cv::Scalar(200) : cv::Scalar(255, 0, 0);
        const cv::Scalar colorGrid = gray ? cv::Scalar(110) : cv::Scalar(128, 128, 128);
        const int tileCount = params.tileGrid * params.tileGrid;
        for (int idx = 0; idx < tileCount; ++idx) {
            cv::rectangle(img, tileRect(tileGridRect, idx), colorGrid, 1);
        }
        if (tileSearched) {
            cv::rectangle(img, tile, colorTile, 3);
            cv::putText(img, "tile " + std::to_string(tileIdx), tile.tl() + cv::Point(10, 30),
                        cv::FONT_HERSHEY_SIMPLEX, 0.8, colorTile, 2);
        }
        for (const cv::Rect& roi : rois) {
            cv::rectangle(img, roi, colorRoi, 3);
        }
    }

private:
    struct Track
    {
        cv::Point2f pos; // marker center in image [px]
        cv::Point2f vel; // velocity [px/s]
        float size; // marker side length [px]
        double lastSeen; // camera time of the last detection [s]
        int seen; // number of frames with detection
        float angle = 0.0f; // marker angle of the last normal reading [deg] (paper read only)
        bool angleValid = false;
        int paperRun = 0; // consecutive frames found only via the paper square
    };

    cv::Ptr<cv::aruco::Dictionary> dictionary;
    cv::Ptr<cv::aruco::Dictionary> roiDictionary; // = dictionary unless roiCarDict
    cv::Ptr<cv::aruco::DetectorParameters> detectorParams;
    cv::Ptr<cv::aruco::DetectorParameters> roiDetectorParams; // = detectorParams unless roiSmallThresh
    const int carMaxId;
    const Params params;
    std::map<int, Track> tracks;
    uint64_t frameCtr = 0ULL;
    uint64_t tileCtr = 0ULL;
    std::vector<cv::Rect> rois;
    cv::Rect tile;
    cv::Rect tileGridRect;
    int tileIdx = 0;
    bool tileSearched = false;

    // store vectors globally to avoid reallocations
    std::vector<int> candIds;
    std::vector<std::vector<cv::Point2f>> candCorners;
    std::vector<bool> candPaper; // candidate found via the paper square
    std::vector<cv::Mat> carBits; // inner bits of the car markers 0..carMaxId (paper read)
    cv::Mat paperWarp;
    cv::Mat paperBin;
    std::vector<int> roiIds;
    std::vector<std::vector<cv::Point2f>> roiCorners;
    std::vector<std::vector<cv::Point2f>> roiRejected;
    cv::Mat roiScaled;

    void detectIn(const cv::Mat& img, const cv::Rect& roi, const float scale, const cv::Ptr<cv::aruco::Dictionary>& dict,
                  const cv::Ptr<cv::aruco::DetectorParameters>& detParams)
    {
        roiIds.clear();
        roiCorners.clear();
        roiRejected.clear();
        const bool scaled = scale > 1.0f;
        if (scaled) {
            // enlarge the ROI so that the small marker cells get more pixels
            cv::resize(img(roi), roiScaled, cv::Size(), scale, scale, cv::INTER_LINEAR);
            cv::aruco::detectMarkers(roiScaled, dict, roiCorners, roiIds, detParams, roiRejected);
        } else {
            cv::aruco::detectMarkers(img(roi), dict, roiCorners, roiIds, detParams, roiRejected);
        }
        const cv::Point2f offset(static_cast<float>(roi.x), static_cast<float>(roi.y));
        // cv::resize pixel centres: x_src = (x_dst + 0.5) / scale - 0.5
        const float shift = scaled ? 0.5f / scale - 0.5f : 0.0f;
        for (std::size_t i = 0; i < roiIds.size(); ++i) {
            if (roiIds[i] <= carMaxId) {
                for (cv::Point2f& corner : roiCorners[i]) {
                    if (scaled) {
                        corner = corner / scale + cv::Point2f(shift, shift);
                    }
                    corner += offset;
                }
                candIds.push_back(roiIds[i]);
                candCorners.push_back(roiCorners[i]);
                candPaper.push_back(false);
            }
        }
    }

    /**
     * @brief "Read through the paper square": the car was not found in its ROI. The white paper square of the
     *        sticker is in the rejected candidates of the last detectIn(). Shrink it to the marker size, read the
     *        3x3 bits and accept it only as the expected car (position gate, size, angle, bits closer to this car
     *        than to any other car, over all 4 rotations). Adds at most one candidate.
     */
    void paperRead(const cv::Mat& img, const cv::Rect& roi, const int id, const Track& track, const cv::Point2f& pred)
    {
        const bool scaled = params.roiScale > 1.0f;
        const float scale = scaled ? params.roiScale : 1.0f;
        const cv::Mat src = scaled ? roiScaled : img(roi);
        const cv::Point2f offset(static_cast<float>(roi.x), static_cast<float>(roi.y));
        const float shift = scaled ? 0.5f / scale - 0.5f : 0.0f;
        const int n = 4; // pixels per cell in the warped marker
        const int ms = dictionary->markerSize + 2; // cells incl. border
        const int w = ms * n;
        const int m = static_cast<int>(0.3f * static_cast<float>(n)); // ignored margin per cell
        const std::vector<cv::Point2f> dst = { {0.0f, 0.0f}, {static_cast<float>(w - 1), 0.0f},
                                               {static_cast<float>(w - 1), static_cast<float>(w - 1)},
                                               {0.0f, static_cast<float>(w - 1)} };
        const int nCars = static_cast<int>(carBits.size());
        int bestDist = params.paperMaxBits + 1;
        std::vector<cv::Point2f> bestCorners;
        for (const std::vector<cv::Point2f>& q : roiRejected) {
            if (q.size() != 4U) {
                continue;
            }
            const cv::Point2f cen = center(q);
            const cv::Point2f cenImg = cen / scale + cv::Point2f(shift, shift) + offset;
            if (cv::norm(cenImg - pred) > static_cast<double>(params.paperGate)) {
                continue;
            }
            const float side = sideLength(q) / scale;
            if (side < 1.35f * track.size || side > 1.95f * track.size) {
                continue;
            }
            std::vector<cv::Point2f> mk(4);
            for (int j = 0; j < 4; ++j) {
                mk[j] = cen + (q[j] - cen) * params.paperRatio;
            }
            std::vector<int> dmin(nCars, 99);
            std::vector<cv::Point2f> cbest;
            for (int r = 0; r < 4; ++r) {
                std::vector<cv::Point2f> cc(4);
                for (int j = 0; j < 4; ++j) {
                    cc[j] = mk[(j + r) % 4];
                }
                const cv::Mat M = cv::getPerspectiveTransform(cc, dst);
                cv::warpPerspective(src, paperWarp, M, cv::Size(w, w), cv::INTER_NEAREST);
                cv::threshold(paperWarp, paperBin, 0, 255, cv::THRESH_BINARY | cv::THRESH_OTSU);
                cv::Mat bits(ms, ms, CV_8UC1);
                for (int y = 0; y < ms; ++y) {
                    for (int x = 0; x < ms; ++x) {
                        const cv::Rect cell(x * n + m, y * n + m, n - 2 * m, n - 2 * m);
                        bits.at<uchar>(y, x) = cv::mean(paperBin(cell))[0] > 127.0 ? 1 : 0;
                    }
                }
                const int borderWhite = cv::countNonZero(bits) - cv::countNonZero(bits(cv::Rect(1, 1, ms - 2, ms - 2)));
                if (borderWhite > 3) {
                    continue; // the border must be black
                }
                const cv::Mat inner = bits(cv::Rect(1, 1, ms - 2, ms - 2));
                for (int k = 0; k < nCars; ++k) {
                    const int d = cv::countNonZero(inner != carBits[k]);
                    if (d < dmin[k]) {
                        dmin[k] = d;
                    }
                    if (k == id && d == dmin[k]) {
                        cbest = cc;
                    }
                }
            }
            if (cbest.empty() || id >= nCars || dmin[id] >= bestDist) {
                continue;
            }
            bool closest = true;
            for (int k = 0; k < nCars; ++k) {
                if (k != id && dmin[k] <= dmin[id]) {
                    closest = false;
                }
            }
            if (!closest) {
                continue;
            }
            const float da = std::fabs(std::remainder(angleOf(cbest) - track.angle, 360.0f));
            if (da > 30.0f) {
                continue;
            }
            bestDist = dmin[id];
            bestCorners = cbest;
        }
        if (!bestCorners.empty()) {
            for (cv::Point2f& corner : bestCorners) {
                corner = corner / scale + cv::Point2f(shift, shift) + offset;
            }
            candIds.push_back(id);
            candCorners.push_back(bestCorners);
            candPaper.push_back(true);
        }
    }

    static float angleOf(const std::vector<cv::Point2f>& c)
    {
        const cv::Point2f d = c[1] - c[0];
        return static_cast<float>(std::atan2(d.y, d.x) * 180.0 / CV_PI);
    }

    bool allCarsTracked(const double t) const
    {
        if (params.expectedCars <= 0) {
            return false;
        }
        int cnt = 0;
        for (const auto& [id, track] : tracks) {
            // tracked = confirmed and seen within the last two frame times
            if (track.seen >= params.confirmFrames && t - track.lastSeen < 2.0 * static_cast<double>(params.frameTime)) {
                ++cnt;
            }
        }
        return cnt >= params.expectedCars;
    }

    cv::Rect tileRect(const cv::Rect& area, const int idx) const
    {
        const int tileW = (area.width + params.tileGrid - 1) / params.tileGrid;
        const int tileH = (area.height + params.tileGrid - 1) / params.tileGrid;
        const int overlap = cvRound(2.0f * markerSizeMax());
        return cv::Rect(area.x + (idx % params.tileGrid) * tileW - overlap, area.y + (idx / params.tileGrid) * tileH - overlap,
                        tileW + 2 * overlap, tileH + 2 * overlap) & area;
    }

    cv::Point2f predict(const Track& track, const double t) const
    {
        return track.pos + track.vel * static_cast<float>(t - track.lastSeen);
    }

    float roiHalfSize(const Track& track, const double t) const
    {
        // base size covers the prediction error of one frame; for every additional
        // elapsed frame time (lost frames) the car may have driven up to vMax
        const float base = std::max(params.roiMinHalfSize, params.roiSizeFactor * track.size);
        const float pxPerMeter = track.size / params.markerLength;
        const float extraTime = std::max(0.0f, static_cast<float>(t - track.lastSeen) - params.frameTime);
        return std::min(params.roiMaxHalfSize, base + params.vMax * pxPerMeter * extraTime);
    }

    float markerSizeMax() const
    {
        float size = params.roiMinHalfSize;
        for (const auto& [id, track] : tracks) {
            size = std::max(size, track.size);
        }
        return size;
    }

    static cv::Point2f center(const std::vector<cv::Point2f>& c)
    {
        return (c[0] + c[1] + c[2] + c[3]) * 0.25f;
    }

    static float sideLength(const std::vector<cv::Point2f>& c)
    {
        return 0.25f * static_cast<float>(cv::norm(c[1] - c[0]) + cv::norm(c[2] - c[1])
                                          + cv::norm(c[3] - c[2]) + cv::norm(c[0] - c[3]));
    }
};

}
