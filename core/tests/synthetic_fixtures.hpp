#pragma once

#include "latent_matcher/types.hpp"

#include <cmath>
#include <cstddef>
#include <vector>

namespace latent_matcher::test_fixtures {

struct RigidTransform {
    double rotation_radians{0.0};
    Point2D translation;
};

inline Point2D transform_point(const Point2D& point, const RigidTransform& transform) {
    const double cosine = std::cos(transform.rotation_radians);
    const double sine = std::sin(transform.rotation_radians);
    return {
        cosine * point.x - sine * point.y + transform.translation.x,
        sine * point.x + cosine * point.y + transform.translation.y,
    };
}

inline Minutia transform_minutia(const Minutia& minutia, const RigidTransform& transform) {
    Minutia transformed = minutia;
    transformed.position = transform_point(minutia.position, transform);
    transformed.orientation_radians += transform.rotation_radians;
    return transformed;
}

inline std::vector<Minutia> base_minutiae() {
    return {
        {{40.0, 30.0}, 0.10, 0.95},
        {{120.0, 42.0}, 1.20, 0.90},
        {{80.0, 110.0}, 2.40, 0.85},
        {{165.0, 130.0}, 2.95, 0.80},
        {{205.0, 65.0}, 0.45, 0.88},
    };
}

inline std::vector<Minutia> transformed_minutiae(
    const std::vector<Minutia>& source,
    const RigidTransform& transform) {
    std::vector<Minutia> result;
    result.reserve(source.size());
    for (const auto& minutia : source) {
        result.push_back(transform_minutia(minutia, transform));
    }
    return result;
}

inline std::vector<Minutia> with_missing_and_false_points(
    const std::vector<Minutia>& transformed) {
    std::vector<Minutia> result;
    result.reserve(transformed.size());
    for (std::size_t index = 0; index < transformed.size(); ++index) {
        if (index != 2) {
            result.push_back(transformed[index]);
        }
    }
    result.push_back({{12.0, 260.0}, 0.75, 0.45});
    return result;
}

}  // namespace latent_matcher::test_fixtures
