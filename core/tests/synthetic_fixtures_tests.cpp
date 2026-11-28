#include "synthetic_fixtures.hpp"

#include <cassert>
#include <cmath>

namespace {

constexpr double kTolerance = 1e-9;

void expect_close(double actual, double expected) {
    assert(std::abs(actual - expected) <= kTolerance);
}

void expect_same_point(const latent_matcher::Point2D& actual,
                       const latent_matcher::Point2D& expected) {
    expect_close(actual.x, expected.x);
    expect_close(actual.y, expected.y);
}

void applies_known_rotation_and_translation() {
    const auto source = latent_matcher::test_fixtures::base_minutiae();
    const latent_matcher::test_fixtures::RigidTransform transform{
        0.5, {25.0, -18.0}};
    const auto transformed = latent_matcher::test_fixtures::transformed_minutiae(
        source, transform);

    // Independent known answer for a 90-degree rotation and translation.
    const auto right_angle = latent_matcher::test_fixtures::transformed_minutiae(
        source, {std::acos(-1.0) / 2.0, {25.0, -18.0}});
    expect_same_point(right_angle.front().position, {-5.0, 22.0});
    expect_close(transformed.front().orientation_radians,
                 source.front().orientation_radians + transform.rotation_radians);
}

void creates_missing_and_false_point_fixture() {
    const auto source = latent_matcher::test_fixtures::base_minutiae();
    const auto transformed = latent_matcher::test_fixtures::transformed_minutiae(
        source, {0.5, {25.0, -18.0}});
    const auto noisy = latent_matcher::test_fixtures::with_missing_and_false_points(
        transformed);

    assert(source.size() == 5);
    assert(noisy.size() == 5);
    assert(noisy[0].position.x == transformed[0].position.x);
    assert(noisy[1].position.y == transformed[1].position.y);
    assert(noisy[2].position.x == transformed[3].position.x);
    assert(noisy.back().quality == 0.45);
}

}  // namespace

int main() {
    applies_known_rotation_and_translation();
    creates_missing_and_false_point_fixture();
    return 0;
}
