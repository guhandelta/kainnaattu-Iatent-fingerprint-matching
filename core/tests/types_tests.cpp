#include "latent_matcher/types.hpp"

#include <cassert>
#include <functional>

namespace {

void expects_invalid_argument(const std::function<void()>& action) {
    bool thrown = false;
    try {
        action();
    } catch (const std::invalid_argument&) {
        thrown = true;
    }
    assert(thrown);
}

void validates_a_well_formed_impression() {
    latent_matcher::Impression impression;
    impression.image = {"synthetic-001", 512, 512, 500.0};
    impression.minutiae.push_back({{100.0, 120.0}, 1.25, 0.9});
    latent_matcher::validate(impression);
}

void rejects_invalid_contract_values() {
    latent_matcher::ImageMetadata image{"", 512, 512, 500.0};
    expects_invalid_argument([&] { latent_matcher::validate(image); });

    latent_matcher::Minutia minutia{{10.0, 20.0}, 0.0, 1.2};
    expects_invalid_argument([&] { latent_matcher::validate(minutia); });
}

}  // namespace

int main() {
    validates_a_well_formed_impression();
    rejects_invalid_contract_values();
    return 0;
}
