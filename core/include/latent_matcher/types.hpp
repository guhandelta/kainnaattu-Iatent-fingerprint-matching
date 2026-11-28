#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

namespace latent_matcher {

struct Point2D {
    double x{0.0};
    double y{0.0};
};

struct Minutia {
    Point2D position;
    double orientation_radians{0.0};
    double quality{0.0};
};

struct ImageMetadata {
    std::string image_id;
    std::uint32_t width{0};
    std::uint32_t height{0};
    double resolution_ppi{0.0};
};

struct Impression {
    ImageMetadata image;
    std::vector<Minutia> minutiae;
    std::optional<std::string> source_group_id;
};

struct SearchOptions {
    std::size_t max_candidates{50};
    double minimum_minutia_quality{0.0};
    bool allow_multiple_impressions{false};
};

struct CandidateEvidence {
    std::string candidate_id;
    double score{0.0};
    std::size_t matched_minutiae{0};
};

struct SearchResult {
    std::vector<CandidateEvidence> candidates;
    bool sufficient_detail{false};
};

inline void validate(const ImageMetadata& image) {
    if (image.image_id.empty()) {
        throw std::invalid_argument("image_id must not be empty");
    }
    if (image.width == 0 || image.height == 0) {
        throw std::invalid_argument("image dimensions must be non-zero");
    }
    if (image.resolution_ppi <= 0.0) {
        throw std::invalid_argument("resolution_ppi must be positive");
    }
}

inline void validate(const Minutia& minutia) {
    if (minutia.quality < 0.0 || minutia.quality > 1.0) {
        throw std::invalid_argument("minutia quality must be in [0, 1]");
    }
}

inline void validate(const Impression& impression) {
    validate(impression.image);
    for (const auto& minutia : impression.minutiae) {
        validate(minutia);
    }
}

}  // namespace latent_matcher
