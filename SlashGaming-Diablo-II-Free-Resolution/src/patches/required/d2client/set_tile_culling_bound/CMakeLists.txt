target_sources(${PROJECT_NAME}
    PRIVATE
        "patch.cpp"
        "patch.hpp"

        "patch_1_07.cpp"
        "patch_1_07.hpp"
        "tile_cull_1_07.asm"
        "patch_1_07_shim.h"

        "patch_1_11.cpp"
        "patch_1_11.hpp"
        "tile_cull_1_11.asm"
        "patch_1_11_shim.h"

        "replacement.cpp"
        "replacement.hpp"
)
