/**
  * @brief C++ class RoiTracker for ArUco car marker detection in regions of interest
  *
  * Instead of searching the whole image in every frame, each tracked car is
  * searched only in a small box (ROI) around its predicted position.
  * New or lost cars are found by searching one tile of the image per frame
  * (round robin), so the whole image is covered every tileGrid^2 frames.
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
        float roiSizeFactor = 4.0f; // ROI half size in multiples of the marker side length
        float roiMinHalfSize = 40.0f; // minimum ROI half size [px]
        int tileGrid = 2; // the image is split into tileGrid x tileGrid tiles
        int maxMissed = 10; // a track is deleted after this many frames without detection
        int confirmFrames = 2; // a new track is published after this many detections
    };

    RoiTracker(const cv::Ptr<cv::aruco::Dictionary>& dictionary,
               const cv::Ptr<cv::aruco::DetectorParameters>& detectorParams,
               const int carMaxId, const Params& params)
        : dictionary(dictionary), detectorParams(detectorParams), carMaxId(carMaxId), params(params)
    {
    }

    ~RoiTracker() = default;

    /**
     * @brief Detect car markers in the ROIs of the tracked cars and in one tile
     * @param img image
     * @param ids [out] ids of the confirmed cars detected in this frame
     * @param corners [out] marker corners in image coordinates
     */
    void detect(const cv::Mat& img, std::vector<int>& ids, std::vector<std::vector<cv::Point2f>>& corners)
    {
        ids.clear();
        corners.clear();
        rois.clear();
        candIds.clear();
        candCorners.clear();
        const cv::Rect imgRect(0, 0, img.cols, img.rows);

        // search ROIs around the predicted positions of the tracked cars
        for (const auto& [id, track] : tracks) {
            const cv::Point2f pred = predict(track);
            const float half = roiHalfSize(track);
            const cv::Rect roi = cv::Rect(cv::Point(cvRound(pred.x - half), cvRound(pred.y - half)),
                                          cv::Point(cvRound(pred.x + half), cvRound(pred.y + half))) & imgRect;
            if (roi.area() > 0) {
                rois.push_back(roi);
                detectIn(img, roi);
            }
        }

        // search one tile per frame (round robin) for new or lost cars
        const int tileCount = params.tileGrid * params.tileGrid;
        const int tileIdx = static_cast<int>(frameCtr++ % static_cast<uint64_t>(tileCount));
        const int tileW = (img.cols + params.tileGrid - 1) / params.tileGrid;
        const int tileH = (img.rows + params.tileGrid - 1) / params.tileGrid;
        const int overlap = cvRound(2.0f * markerSizeMax());
        tile = cv::Rect((tileIdx % params.tileGrid) * tileW - overlap, (tileIdx / params.tileGrid) * tileH - overlap,
                        tileW + 2 * overlap, tileH + 2 * overlap) & imgRect;
        detectIn(img, tile);

        // assign candidates to tracks: for each tracked car the candidate closest to its prediction
        std::vector<bool> used(candIds.size(), false);
        for (auto it = tracks.begin(); it != tracks.end(); ) {
            Track& track = it->second;
            const cv::Point2f pred = predict(track);
            const float gate = roiHalfSize(track);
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
                track.vel = (pos - track.pos) / static_cast<float>(track.missed + 1);
                track.pos = pos;
                track.size = sideLength(candCorners[best]);
                track.missed = 0;
                ++track.seen;
                if (track.seen >= params.confirmFrames) {
                    ids.push_back(it->first);
                    corners.push_back(candCorners[best]);
                }
            }
            else {
                ++track.missed;
            }
            // all candidates with this id are consumed (duplicates of the same marker)
            for (std::size_t i = 0; i < candIds.size(); ++i) {
                if (candIds[i] == it->first) {
                    used[i] = true;
                }
            }
            if (track.missed > params.maxMissed) {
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
                tracks[candIds[i]] = Track { pos, cv::Point2f(0.0f, 0.0f), size, 0, 1 };
                if (params.confirmFrames <= 1) {
                    ids.push_back(candIds[i]);
                    corners.push_back(candCorners[i]);
                }
            }
        }
    }

    /**
     * @brief Draw the ROIs (green) and the current tile (blue) for display
     */
    void draw(cv::Mat& img) const
    {
        for (const cv::Rect& roi : rois) {
            cv::rectangle(img, roi, cv::Scalar(0, 255, 0), 2);
        }
        cv::rectangle(img, tile, cv::Scalar(255, 0, 0), 2);
    }

private:
    struct Track
    {
        cv::Point2f pos; // marker center in image [px]
        cv::Point2f vel; // velocity [px/frame]
        float size; // marker side length [px]
        int missed; // number of frames without detection
        int seen; // number of frames with detection
    };

    cv::Ptr<cv::aruco::Dictionary> dictionary;
    cv::Ptr<cv::aruco::DetectorParameters> detectorParams;
    const int carMaxId;
    const Params params;
    std::map<int, Track> tracks;
    uint64_t frameCtr = 0ULL;
    std::vector<cv::Rect> rois;
    cv::Rect tile;

    // store vectors globally to avoid reallocations
    std::vector<int> candIds;
    std::vector<std::vector<cv::Point2f>> candCorners;
    std::vector<int> roiIds;
    std::vector<std::vector<cv::Point2f>> roiCorners;
    std::vector<std::vector<cv::Point2f>> roiRejected;

    void detectIn(const cv::Mat& img, const cv::Rect& roi)
    {
        roiIds.clear();
        roiCorners.clear();
        roiRejected.clear();
        cv::aruco::detectMarkers(img(roi), dictionary, roiCorners, roiIds, detectorParams, roiRejected);
        const cv::Point2f offset(static_cast<float>(roi.x), static_cast<float>(roi.y));
        for (std::size_t i = 0; i < roiIds.size(); ++i) {
            if (roiIds[i] <= carMaxId) {
                for (cv::Point2f& corner : roiCorners[i]) {
                    corner += offset;
                }
                candIds.push_back(roiIds[i]);
                candCorners.push_back(roiCorners[i]);
            }
        }
    }

    cv::Point2f predict(const Track& track) const
    {
        return track.pos + track.vel * static_cast<float>(track.missed + 1);
    }

    float roiHalfSize(const Track& track) const
    {
        return std::max(params.roiMinHalfSize, params.roiSizeFactor * track.size)
            + static_cast<float>(cv::norm(track.vel)) * static_cast<float>(track.missed + 1);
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
