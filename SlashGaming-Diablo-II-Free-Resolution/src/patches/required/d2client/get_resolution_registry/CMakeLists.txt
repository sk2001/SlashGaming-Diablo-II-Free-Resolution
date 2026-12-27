target_sources(${PROJECT_NAME}
    PRIVATE
        "patch.cpp"
        "patch.hpp"

        "patch_1_09d.cpp"
        "patch_1_09d.hpp"
        "get_reg_1_09d.asm"

        "patch_1_13c.cpp"
        "patch_1_13c.hpp"
        "get_reg_1_13c.asm"

        "patch_lod_1_14c.cpp"
        "patch_lod_1_14c.hpp"
        "get_reg_lod_1_14c.asm"

        "replacement.cpp"
        "replacement.hpp"
)
