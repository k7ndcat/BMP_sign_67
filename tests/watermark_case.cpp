#include "arguments.h"
#include "fixture_specs.h"
#include <filesystem>
#include <iostream>

int main(int argc, char* argv[]) {
    if (argc != 3) return 1;
    try {
        const auto position = parsePosition(argv[2]);
        const auto name = std::filesystem::path(argv[1]).filename().string();
        const Fixture* selected = nullptr;
        for (const auto& fixture : fixtures)
            if (name == fixture.name) selected = &fixture;
        if (!selected) throw std::runtime_error("Unknown fixture");
        checkFixture(argv[1], *selected);

        // TODO after ImageBMP and watermark implementation are merged:
        // 1. ImageBMP::load(argv[1]); copy the original pixels.
        // 2. Call the team's watermark function with the selected Position.
        // 3. Check dimensions, the 10% area policy, and the expected corner.
        // 4. Check unchanged pixels outside the region and save/load the result.
        // Replace return 77 with assertions and return 0 only when they pass.
        std::cout << "SKIP: " << selected->name << " / " << positionName(position)
                  << ": fixture is ready; ImageBMP/watermark integration is pending.\n";
        return 77;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
